// Author(s): Jeroen Keiren, Wieger Wesselink
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file mcrl2/lts/lts_builder.h
/// \brief add your file description here.

#ifndef MCRL2_LTS_BUILDER_H
#define MCRL2_LTS_BUILDER_H

#include "mcrl2/lps/explorer.h"
#include "mcrl2/lts/detail/lts_convert.h"
#include "mcrl2/lts/lts_io.h"
#include "mcrl2/utilities/concepts.h"

#include <concepts>
#include <mutex>
#include <utility>
#include <vector>

namespace mcrl2::lts {

/// \brief Removes the last element from state s
inline
lps::state remove_time_stamp(const lps::state& s)
{
  return lps::state(s.begin(), s.size() - 1);
}

namespace detail
{

/// \brief Buffers of transitions, one per thread, that are written in batches.
/// \details When several threads add transitions to one LTS, taking a lock for every transition makes them wait for
///          each other. Instead, each thread collects its transitions in its own buffer, and writes the buffer under
///          a single lock when it is full. Terms in a buffer must be kept in atermpp containers, because the buffers
///          are constructed by the main thread and are written by one thread at a time.
template<typename Buffer>
  requires utilities::HasSize<Buffer> && utilities::IsClearable<Buffer>
class transition_buffers
{
public:
  /// \brief Constructor. There are no buffers if there is a single thread.
  explicit transition_buffers(std::size_t number_of_threads)
    : m_buffers(number_of_threads > 1 ? number_of_threads + 1 : 0)
  {}

  /// \brief Returns true if transitions are buffered, i.e., if there is more than one thread.
  bool enabled() const
  {
    return !m_buffers.empty();
  }

  /// \brief Adds a transition to the buffer of a thread by calling add(buffer). If the buffer is full, it is passed
  ///        to write, and emptied.
  /// \param thread_index The index of the thread, from 1 to n. A thread index is only used by one thread.
  template<std::invocable<Buffer&> Add, std::invocable<const Buffer&> Write>
  void add(std::size_t thread_index, Add add, Write write)
  {
    assert(thread_index < m_buffers.size());
    Buffer& buffer = m_buffers[thread_index].buffer;
    add(buffer);
    if (buffer.size() >= batch_size)
    {
      flush(buffer, write);
    }
  }

  /// \brief Passes all buffers to write, and empties them.
  /// \pre No thread adds transitions anymore.
  template<std::invocable<const Buffer&> Write>
  void flush_all(Write write)
  {
    for (aligned_buffer& b: m_buffers)
    {
      flush(b.buffer, write);
    }
  }

private:
  /// \brief A buffer on its own cache line.
  struct alignas(128) aligned_buffer
  {
    Buffer buffer;
  };

  /// \brief The number of transitions after which a thread writes its buffer.
  static constexpr std::size_t batch_size = 1024;

  std::vector<aligned_buffer> m_buffers; // Indexed by thread index.
  std::mutex m_write_mutex; // Guards write.

  template<std::invocable<const Buffer&> Write>
  void flush(Buffer& buffer, Write write)
  {
    {
      std::scoped_lock lock(m_write_mutex);
      write(buffer);
    }
    buffer.clear();
  }
};

} // namespace detail

struct lts_builder
{
  using indexed_set_for_states_type = atermpp::indexed_set<lps::state, mcrl2::utilities::detail::GlobalThreadSafe>;
  // All LTS classes use integers to represent actions in transitions. A mapping from actions to integers
  // is needed to avoid duplicates.
  utilities::unordered_map_large<lps::multi_action, std::size_t> m_actions;

  /// \brief Constructor.
  /// \param number_of_threads The number of threads that add transitions concurrently. The builder must be
  ///        constructed by the main thread.
  explicit lts_builder(std::size_t number_of_threads = 1)
    : m_transition_buffers(number_of_threads)
  {
    lps::multi_action tau(process::action_list(), data::undefined_real());
    m_actions.emplace(std::make_pair(tau, m_actions.size()));
  }

  std::size_t add_action(const lps::multi_action& a)
  {
    auto i = m_actions.find(a);
    if (i == m_actions.end())
    {
      i = m_actions.emplace(std::make_pair(a, m_actions.size())).first;
    }
    return i->second;
  }

  /// \brief Adds a transition to the LTS.
  /// \details With several threads, the transitions of each thread are buffered, and written in batches.
  /// \param thread_index The index of the calling thread: 0 if there is a single thread, and 1 to n if there are n > 1
  ///        threads. If the builder is constructed for n > 1 threads, different threads may call this function
  ///        concurrently, but a thread index is only used by one thread.
  void add_transition(std::size_t from, const lps::multi_action& a, std::size_t to, std::size_t thread_index = 0)
  {
    if (!m_transition_buffers.enabled())
    {
      write_transition(from, a, to);
      return;
    }

    m_transition_buffers.add(
      thread_index,
      [&](transition_buffer& buffer)
      {
        buffer.states.emplace_back(from, to);
        buffer.actions.push_back(a);
      },
      [this](const transition_buffer& buffer) { write_transitions(buffer); });
  }

  /// \brief Adds the actions and states to the LTS, after writing the transitions that are still buffered.
  /// \pre No thread adds transitions anymore.
  void finalize(const indexed_set_for_states_type& state_map, bool timed)
  {
    m_transition_buffers.flush_all([this](const transition_buffer& buffer) { write_transitions(buffer); });
    finalize_lts(state_map, timed);
  }

  // Save the LTS to a file
  virtual void save(const std::string& filename) = 0;

  virtual ~lts_builder() = default;

protected:
  /// \brief Writes a transition to the LTS. This function is never called concurrently.
  virtual void write_transition(std::size_t from, const lps::multi_action& a, std::size_t to) = 0;

  /// \brief Adds the actions and states to the LTS. All transitions have been written.
  virtual void finalize_lts(const indexed_set_for_states_type& state_map, bool timed) = 0;

private:
  /// \brief The transitions that one thread has added, but that have not been written yet.
  struct transition_buffer
  {
    std::vector<std::pair<std::size_t, std::size_t>> states; // The source and target of each transition.
    atermpp::vector<lps::multi_action> actions;

    std::size_t size() const
    {
      return states.size();
    }

    void clear()
    {
      states.clear();
      actions.clear();
    }
  };

  detail::transition_buffers<transition_buffer> m_transition_buffers;

  void write_transitions(const transition_buffer& buffer)
  {
    for (std::size_t i = 0; i < buffer.states.size(); ++i)
    {
      write_transition(buffer.states[i].first, buffer.actions[i], buffer.states[i].second);
    }
  }
};

// Discards all transitions. It does not buffer them, so it can be used by several threads at the same time.
class lts_none_builder: public lts_builder
{
  public:
    void save(const std::string& /* filename */) override
    {}

  protected:
    void write_transition(std::size_t /* from */, const lps::multi_action& /* a */, std::size_t /* to */) override
    {}

    void finalize_lts(const indexed_set_for_states_type& /* state_map */, bool /* timed */) override
    {}
};

class lts_aut_builder: public lts_builder
{
  protected:
    lts_aut_t m_lts;

  public:
    explicit lts_aut_builder(std::size_t number_of_threads = 1)
      : lts_builder(number_of_threads)
    {}

    const lts_aut_t& lts() const
    {
      return m_lts;
    }

    lts_aut_t& lts()
    {
      return m_lts;
    }

  protected:
    void write_transition(std::size_t from, const lps::multi_action& a, std::size_t to) override
    {
      std::size_t label = add_action(a);
      m_lts.add_transition(transition(from, label, to));
    }

    // Add actions and states to the LTS
    void finalize_lts(const indexed_set_for_states_type& state_map, bool /* timed */) override
    {
      // add actions
      m_lts.set_num_action_labels(m_actions.size());
      for (const auto& p: m_actions)
      {
        m_lts.set_action_label(p.second, action_label_string(lps::pp(p.first)));
      }

      m_lts.set_num_states(state_map.size());

      if (state_map.size() > 0)
      {
        m_lts.set_initial_state(0);
      }
    }

  public:
    void save(const std::string& filename) override
    {
      m_lts.save(filename);
    }
};

// Write transitions immediately to disk, and add the AUT header later.
class lts_aut_disk_builder: public lts_builder
{
  protected:
    std::ofstream out;
    std::size_t m_transition_count = 0;

  public:
    explicit lts_aut_disk_builder(const std::string& filename, std::size_t number_of_threads = 1)
      : lts_builder(number_of_threads)
    {
      mCRL2log(log::log_level_t::verbose) << "writing state space in AUT format to '" << filename << "'." << std::endl;
      out.open(filename.c_str());
      if (!out.is_open())
      {
        throw mcrl2::runtime_error("cannot open '" + filename + "' for writing");
      }
      out << "des                                                \n"; // write a dummy header that will be overwritten
    }

  protected:
    void write_transition(std::size_t from, const lps::multi_action& a, std::size_t to) override
    {
      m_transition_count++;
      out << "(" << from << ",\"" << lps::pp(a) << "\"," << to << ")\n";
    }

    // Add actions and states to the LTS
    void finalize_lts(const indexed_set_for_states_type& state_map, bool /* timed */) override
    {
      assert(!out.fail());
      out.flush();
      out.seekp(0);
      if (out.fail())
      {
        throw mcrl2::runtime_error("seeking is not supported by the output stream");
      }
      out << "des (0," << m_transition_count << "," << state_map.size() << ")";
      out.close();
    }

  public:
    void save(const std::string& /* filename */) override
    { }
};

class lts_lts_builder: public lts_builder
{
  protected:
    lts_lts_t m_lts;
    bool m_discard_state_labels = false;

  public:
    lts_lts_builder(
      const data::data_specification& dataspec,
      const process::action_label_list& action_labels,
      const data::variable_list& process_parameters,
      bool discard_state_labels = false,
      std::size_t number_of_threads = 1
    )
     : lts_builder(number_of_threads),
       m_discard_state_labels(discard_state_labels)
    {
      m_lts.set_data(dataspec);
      m_lts.set_process_parameters(process_parameters);
      m_lts.set_action_label_declarations(action_labels);
    }

  protected:
    void write_transition(std::size_t from, const lps::multi_action& a, std::size_t to) override
    {
      std::size_t label = add_action(a);
      m_lts.add_transition(transition(from, label, to));
    }

    // Add actions and states to the LTS
    void finalize_lts(const indexed_set_for_states_type& state_map, bool timed) override
    {
      // add actions
      m_lts.set_num_action_labels(m_actions.size());
      for (const auto& p: m_actions)
      {
        m_lts.set_action_label(p.second, action_label_lts(lps::multi_action(p.first.actions(), p.first.time())));
      }

      // add state labels
      if (!m_discard_state_labels)
      {
        std::size_t n = state_map.size();
        std::vector<state_label_lts> state_labels(n);
        for (std::size_t i = 0; i < n; i++)
        {
          if (timed)
          {
            state_labels[i] = state_label_lts(remove_time_stamp(state_map[i]));
          }
          else
          {
            state_labels[i] = state_label_lts(state_map[i]);
          }
        }
        m_lts.state_labels() = std::move(state_labels);
      }

      m_lts.set_num_states(state_map.size(), true);
      m_lts.set_initial_state(0);
    }

  public:
    void save(const std::string& filename) override
    {
      m_lts.save(filename);
    }
};

class lts_lts_disk_builder: public lts_builder
{
  protected:
    std::fstream fstream;
    std::unique_ptr<atermpp::binary_aterm_ostream> stream;
    bool m_discard_state_labels = false;

  public:
    lts_lts_disk_builder(
      const std::string& filename,
      const data::data_specification& dataspec,
      const process::action_label_list& action_labels,
      const data::variable_list& process_parameters,
      bool discard_state_labels = false,
      std::size_t number_of_threads = 1
    )
     : lts_builder(number_of_threads),
       m_discard_state_labels(discard_state_labels)
    {
      bool to_stdout = filename.empty() || filename == "-";
      if (!to_stdout)
      {
        fstream.open(filename, std::ofstream::out | std::ofstream::binary);
        if (fstream.fail())
        {
          throw mcrl2::runtime_error("Fail to open file " + filename + " for writing.");
        }

        mCRL2log(log::log_level_t::verbose) << "writing state space in LTS format to '" << filename << "'." << std::endl;
      }
      stream = std::make_unique<atermpp::binary_aterm_ostream>(to_stdout ? std::cout : fstream);

      mcrl2::lts::write_lts_header(*stream, dataspec, process_parameters, action_labels);
    }

  protected:
    void write_transition(std::size_t from, const lps::multi_action& a, std::size_t to) override
    {
      mcrl2::lts::write_transition(*stream, from, a, to);
    }

    // Add actions and states to the LTS
    void finalize_lts(const indexed_set_for_states_type& state_map, bool timed) override
    {
      if (!m_discard_state_labels)
      {
        // Write the state labels in the order of their indices.
        for (std::size_t i = 0; i < state_map.size(); i++)
        {
          if (is_aterm_balanced_tree(state_map[i]))  // in a parallel context not all positions may be filled.
          {
            if (timed)
            {
              write_state_label(*stream, state_label_lts(remove_time_stamp(state_map[i])));
            }
            else
            {
              write_state_label(*stream, state_label_lts(state_map[i]));
            }
          }
        }
      }

      // Write the initial state.
      write_initial_state(*stream, 0);
    }

  public:
    void save(const std::string&) override {}
};

class lts_dot_builder: public lts_lts_builder
{
  public:
    using super = lts_lts_builder;
    lts_dot_builder(const data::data_specification& dataspec,
      const process::action_label_list& action_labels,
      const data::variable_list& process_parameters,
      std::size_t number_of_threads = 1)
      : super(dataspec, action_labels, process_parameters, false, number_of_threads)
    { }

    void save(const std::string& filename) override
    {
      lts_dot_t dot;
      detail::lts_convert(m_lts, dot);
      dot.save(filename);
    }
};

class lts_fsm_builder: public lts_lts_builder
{
  public:
    using super = lts_lts_builder;
    lts_fsm_builder(const data::data_specification& dataspec,
      const process::action_label_list& action_labels,
      const data::variable_list& process_parameters,
      std::size_t number_of_threads = 1)
      : super(dataspec, action_labels, process_parameters, false, number_of_threads)
    { }

    void save(const std::string& filename) override
    {
      lts_fsm_t fsm;
      detail::lts_convert(m_lts, fsm);
      fsm.save(filename);
    }
};

inline
std::unique_ptr<lts_builder> create_lts_builder(const lps::specification& lpsspec, const lps::explorer_options& options, lts_type output_format, const std::string& output_filename = "")
{
  switch (output_format)
  {
    case lts_type::lts_aut:
    {
      if (options.save_at_end)
      {
        return std::make_unique<lts_aut_builder>(options.number_of_threads);
      }
      else
      {
        return std::make_unique<lts_aut_disk_builder>(output_filename, options.number_of_threads);
      }
    }
    case lts_type::lts_dot:
      return std::make_unique<lts_dot_builder>(lpsspec.data(),
        lpsspec.action_labels(),
        lpsspec.process().process_parameters(),
        options.number_of_threads);
    case lts_type::lts_fsm:
      return std::make_unique<lts_fsm_builder>(lpsspec.data(),
        lpsspec.action_labels(),
        lpsspec.process().process_parameters(),
        options.number_of_threads);
    case lts_type::lts_lts:
    {
      if (options.save_at_end)
      {
        return std::make_unique<lts_lts_builder>(lpsspec.data(),
          lpsspec.action_labels(),
          lpsspec.process().process_parameters(),
          options.discard_lts_state_labels,
          options.number_of_threads);
      }
      else
      {
        return std::make_unique<lts_lts_disk_builder>(output_filename,
          lpsspec.data(),
          lpsspec.action_labels(),
          lpsspec.process().process_parameters(),
          options.discard_lts_state_labels,
          options.number_of_threads);
      }
    }
    default: return std::make_unique<lts_none_builder>();
  }
}

} // namespace mcrl2::lts



#endif // MCRL2_LTS_BUILDER_H

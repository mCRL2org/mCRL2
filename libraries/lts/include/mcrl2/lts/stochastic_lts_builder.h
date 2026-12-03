// Author(s): Jeroen Keiren, Wieger Wesselink
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file mcrl2/lts/stochastic_lts_builder.h
/// \brief add your file description here.

#ifndef MCRL2_LTS_STOCHASTIC_LTS_BUILDER_H
#define MCRL2_LTS_STOCHASTIC_LTS_BUILDER_H

#include "mcrl2/lts/lts_builder.h"

namespace mcrl2::lts {

struct stochastic_lts_builder
{
  using indexed_set_for_states_type = atermpp::indexed_set<lps::state, mcrl2::utilities::detail::GlobalThreadSafe>;
  // All LTS classes use integers to represent actions in transitions. A mapping from actions to integers
  // is needed to avoid duplicates.
  utilities::unordered_map_large<lps::multi_action, std::size_t> m_actions;

  /// \brief Constructor.
  /// \param number_of_threads The number of threads that add transitions concurrently. The builder must be
  ///        constructed by the main thread.
  explicit stochastic_lts_builder(std::size_t number_of_threads = 1)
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

  // Set the initial (stochastic) state of the LTS
  virtual void set_initial_state(const std::list<std::size_t>& targets, const std::vector<data::data_expression>& probabilities) = 0;

  /// \brief Adds a transition to the LTS.
  /// \details With several threads, the transitions of each thread are buffered, and written in batches.
  /// \param thread_index The index of the calling thread: 0 if there is a single thread, and 1 to n if there are n > 1
  ///        threads. If the builder is constructed for n > 1 threads, different threads may call this function
  ///        concurrently, but a thread index is only used by one thread.
  void add_transition(std::size_t from,
    const lps::multi_action& a,
    const std::list<std::size_t>& targets,
    const std::vector<data::data_expression>& probabilities,
    std::size_t thread_index = 0)
  {
    if (!m_transition_buffers.enabled())
    {
      write_transition(from, a, targets, probabilities);
      return;
    }

    m_transition_buffers.add(
      thread_index,
      [&](transition_buffer& buffer)
      {
        buffer.sources.push_back(from);
        buffer.actions.push_back(a);
        buffer.targets.push_back(targets);
        buffer.probabilities.push_back(data::data_expression_list(probabilities.begin(), probabilities.end()));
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

  virtual ~stochastic_lts_builder() = default;

protected:
  /// \brief Writes a transition to the LTS. This function is never called concurrently.
  virtual void write_transition(std::size_t from,
    const lps::multi_action& a,
    const std::list<std::size_t>& targets,
    const std::vector<data::data_expression>& probabilities)
    = 0;

  /// \brief Adds the actions and states to the LTS. All transitions have been written.
  virtual void finalize_lts(const indexed_set_for_states_type& state_map, bool timed) = 0;

private:
  /// \brief The transitions that one thread has added, but that have not been written yet. The probabilities of a
  ///        transition are stored as a single term, so that the atermpp::vector protects them.
  struct transition_buffer
  {
    std::vector<std::size_t> sources;
    atermpp::vector<lps::multi_action> actions;
    std::vector<std::list<std::size_t>> targets;
    atermpp::vector<data::data_expression_list> probabilities;

    std::size_t size() const
    {
      return sources.size();
    }

    void clear()
    {
      sources.clear();
      actions.clear();
      targets.clear();
      probabilities.clear();
    }
  };

  detail::transition_buffers<transition_buffer> m_transition_buffers;

  void write_transitions(const transition_buffer& buffer)
  {
    for (std::size_t i = 0; i < buffer.sources.size(); ++i)
    {
      const data::data_expression_list& probabilities = buffer.probabilities[i];
      write_transition(buffer.sources[i],
        buffer.actions[i],
        buffer.targets[i],
        std::vector<data::data_expression>(probabilities.begin(), probabilities.end()));
    }
  }
};

// Discards all transitions. It does not buffer them, so it can be used by several threads at the same time.
class stochastic_lts_none_builder: public stochastic_lts_builder
{
  public:
    void set_initial_state(const std::list<std::size_t>& /* to */, const std::vector<data::data_expression>& /* probabilities */) override
    {}

    void save(const std::string& /* filename */) override
    {}

  protected:
    void write_transition(std::size_t /* from */,
      const lps::multi_action& /* a */,
      const std::list<std::size_t>& /* targets */,
      const std::vector<data::data_expression>& /* probabilities */) override
    {}

    void finalize_lts(const indexed_set_for_states_type& /* state_map */, bool /* timed */) override
    {}
};

class stochastic_lts_aut_builder: public stochastic_lts_builder
{
  protected:
    struct stochastic_state
    {
      std::list<std::size_t> targets;
      std::vector<data::data_expression> probabilities;

      stochastic_state() = default;

      stochastic_state(std::list<std::size_t>  targets_, std::vector<data::data_expression>  probabilities_)
        : targets(std::move(targets_)), probabilities(std::move(probabilities_))
      {}

      void save_to_aut(std::ostream& out) const
      {
        auto j = targets.begin();
        out << *j++;
        if (targets.size() > 1)
        {
          for (auto i = probabilities.begin(); j != targets.end(); ++i, ++j)
          {
            out << " " << lps::print_probability(*i) << " " << *j;
          }
        }
      }
    };

    struct transition
    {
      std::size_t from;
      std::size_t label;
      std::size_t to;

      transition(std::size_t from_, std::size_t label_, std::size_t to_)
        : from(from_), label(label_), to(to_)
      {}

      bool operator<(const transition& other) const
      {
        return std::tie(from, label, to) < std::tie(other.from, other.label, other.to);
      }
    };

    std::vector<stochastic_state> m_stochastic_states;
    std::vector<transition> m_transitions;
    std::size_t m_number_of_states = 0;

  public:
    explicit stochastic_lts_aut_builder(std::size_t number_of_threads = 1)
      : stochastic_lts_builder(number_of_threads)
    {}

    // Set the initial (stochastic) state of the LTS
    void set_initial_state(const std::list<std::size_t>& targets, const std::vector<data::data_expression>& probabilities) override
    {
      m_stochastic_states.emplace_back(targets, probabilities);
    }

  protected:
    // Add a transition to the LTS
    void write_transition(std::size_t from,
      const lps::multi_action& a,
      const std::list<std::size_t>& targets,
      const std::vector<data::data_expression>& probabilities) override
    {
      std::size_t to = m_stochastic_states.size();
      std::size_t label = add_action(a);
      m_stochastic_states.emplace_back(targets, probabilities);
      m_transitions.emplace_back(from, label, to);
    }

    // Add actions and states to the LTS
    void finalize_lts(const indexed_set_for_states_type& state_map, bool /* timed */) override
    {
      m_number_of_states = state_map.size();
    }

  public:

    void save(std::ostream& out) const
    {
      std::vector<lps::multi_action> actions{ m_actions.size() };
      for (const auto& p: m_actions)
      {
        actions[p.second] = p.first;
      }

      out << "des (";
      m_stochastic_states[0].save_to_aut(out);
      out << "," << m_transitions.size() << "," << m_number_of_states << ")" << "\n";

      for (const transition& t: m_transitions)
      {
        out << "(" << t.from << ",\"" << lps::pp(actions[t.label]) << "\",";
        m_stochastic_states[t.to].save_to_aut(out);
        out << ")" << "\n";
      }
    }

    // Save the LTS to a file
    void save(const std::string& filename) override
    {
      if (filename.empty())
      {
        save(std::cout);
      }
      else
      {
        std::ofstream out(filename.c_str());
        if (!out.is_open())
        {
          throw mcrl2::runtime_error("cannot create .aut file '" + filename + ".");
        }
        save(out);
        out.close();
      }
    }
};

class stochastic_lts_lts_builder: public stochastic_lts_builder
{
  protected:
    probabilistic_lts_lts_t m_lts;
    bool m_discard_state_labels = false;
    probabilistic_state<std::size_t, lps::probabilistic_data_expression> m_initial_state;

  public:
    stochastic_lts_lts_builder(
      const data::data_specification& dataspec,
      const process::action_label_list& action_labels,
      const data::variable_list& process_parameters,
      bool discard_state_labels = false,
      std::size_t number_of_threads = 1
    )
      : stochastic_lts_builder(number_of_threads),
        m_discard_state_labels(discard_state_labels)
    {
      m_lts.set_data(dataspec);
      m_lts.set_process_parameters(process_parameters);
      m_lts.set_action_label_declarations(action_labels);
    }

    static probabilistic_state<std::size_t, lps::probabilistic_data_expression> 
             make_probabilistic_state(const std::list<std::size_t>& targets, const std::vector<data::data_expression>& probabilities)
    {
      probabilistic_state<std::size_t, lps::probabilistic_data_expression> result;
      assert(targets.size()>0);
      if (targets.size()==1)
      {
        result.set(targets.front());
      }
      else 
      {
        std::list<std::size_t>::const_iterator ti = targets.begin();
        std::vector<data::data_expression>::const_iterator pi = probabilities.begin();
        for (; ti != targets.end(); ++pi, ++ti)
        {
          result.add(*ti, lps::probabilistic_data_expression(*pi));
        }
      }
      return result;
    }

    // Set the initial (stochastic) state of the LTS
    void set_initial_state(const std::list<std::size_t>& targets, const std::vector<data::data_expression>& probabilities) override
    {
      m_initial_state = make_probabilistic_state(targets, probabilities);
    }

  protected:
    // Add a transition to the LTS
    void write_transition(std::size_t from,
      const lps::multi_action& a,
      const std::list<std::size_t>& targets,
      const std::vector<data::data_expression>& probabilities) override
    {
      auto s1 = make_probabilistic_state(targets, probabilities);
      std::size_t label = add_action(a);
      std::size_t to = m_lts.add_probabilistic_state(s1);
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
      m_lts.set_initial_probabilistic_state(m_initial_state); // This can't be done at the start :-(
    }

  public:
    // Save the LTS to a file
    void save(const std::string& filename) override
    {
      m_lts.save(filename);
    }
};

class stochastic_lts_fsm_builder: public stochastic_lts_lts_builder
{
  public:
    using super = stochastic_lts_lts_builder;
    stochastic_lts_fsm_builder(const data::data_specification& dataspec,
      const process::action_label_list& action_labels,
      const data::variable_list& process_parameters,
      std::size_t number_of_threads = 1)
      : super(dataspec, action_labels, process_parameters, false, number_of_threads)
    { }

    void save(const std::string& filename) override
    {
      probabilistic_lts_fsm_t fsm;
      detail::lts_convert(m_lts, fsm);
      fsm.save(filename);
    }
};

inline
std::unique_ptr<stochastic_lts_builder> create_stochastic_lts_builder(const lps::stochastic_specification& lpsspec, const lps::explorer_options& options, lts_type output_format)
{
  switch (output_format)
  {
    case lts_type::lts_aut: return std::make_unique<stochastic_lts_aut_builder>(options.number_of_threads);
    case lts_type::lts_lts:
      return std::make_unique<stochastic_lts_lts_builder>(lpsspec.data(),
        lpsspec.action_labels(),
        lpsspec.process().process_parameters(),
        options.discard_lts_state_labels,
        options.number_of_threads);
    case lts_type::lts_fsm:
      return std::make_unique<stochastic_lts_fsm_builder>(lpsspec.data(),
        lpsspec.action_labels(),
        lpsspec.process().process_parameters(),
        options.number_of_threads);
    default: return std::make_unique<stochastic_lts_none_builder>();
  }
}

} // namespace mcrl2::lts



#endif // MCRL2_LTS_STOCHASTIC_LTS_BUILDER_H

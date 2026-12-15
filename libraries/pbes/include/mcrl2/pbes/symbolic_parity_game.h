// Author(s): Maurice Laveaux and Wieger Wesselink
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//

#ifndef MCRL2_PBES_SYMBOLIC_PARITY_GAME_H
#define MCRL2_PBES_SYMBOLIC_PARITY_GAME_H

#ifdef MCRL2_ENABLE_SYLVAN

#include "mcrl2/pbes/pbes_equation_index.h"
#include "mcrl2/pbes/srf_pbes.h"
#include "mcrl2/pbes/symbolic_strategy.h"
#include "mcrl2/symbolic/alternative_relprod.h"
#include "mcrl2/symbolic/data_index.h"
#include "mcrl2/symbolic/parallel_groups.h"
#include "mcrl2/symbolic/print.h"
#include "mcrl2/utilities/logger.h"
#include "mcrl2/utilities/stopwatch.h"
#include "mcrl2/utilities/text_utility.h"

#include "sylvan_ldd.hpp"



namespace mcrl2::pbes_system {

using sylvan::ldds::ldd;

namespace detail
{

inline
std::string print_pbes_info(const srf_pbes& pbesspec)
{
  std::ostringstream out;
  pbes_equation_index equation_index(pbesspec);
  for (const auto& equation: pbesspec.equations())
  {
    const auto& name = equation.variable().name();
    out << name << " rank = " << equation_index.rank(name) << " decoration = " << (equation.is_conjunctive() ? "conjunctive" : "disjunctive") << std::endl;
  }
  return out.str();
}

// print the subgraph U of V
template <typename SummandGroup>
std::string print_graph(
  const ldd& U,
  const ldd& V,
  const std::vector<SummandGroup>& R,
  const std::vector<symbolic::data_expression_index>& data_index,
  const ldd& V0, // disjunctive nodes
  const std::map<std::size_t, ldd>& rank_map // maps rank to the corresponding set of nodes
)
{
  using namespace sylvan::ldds;
  using utilities::detail::contains;

  auto rank = [&](const ldd& u)
  {
    for (const auto& [r, U]: rank_map)
    {
      if (includes(U, u))
      {
        return r;
      }
    }
    throw mcrl2::runtime_error("print_graph: could not find a rank");
  };

  auto index = [](const std::vector<ldd>& v, const ldd& x)
  {
    auto i = std::find(v.begin(), v.end(), x);
    if (i == v.end())
    {
      throw mcrl2::runtime_error("print_graph: index error");
    }
    return i - v.begin();
  };

  auto values = [](const ldd& X)
  {
    std::vector<ldd> result;
    auto X_elements = ldd_solutions(X);
    for (const auto& x: X_elements)
    {
      result.push_back(cube(x));
    }
    return std::make_pair(result, X_elements);
  };

  auto succ = [&](const ldd& U)
  {
    ldd result = empty_set();
    for (std::size_t i = 0; i < R.size(); i++)
    {
      result = union_(result, alternative_relprod(U, R[i]));
    }
    return result;
  };

  auto [U_values, U_solutions] = values(U);
  auto [V_values, V_solutions] = values(V);

  std::vector<std::string> text(U_values.size());

  for (std::size_t i = 0; i < U_values.size(); i++)
  {
    ldd u = U_values[i];
    std::size_t u_index = index(V_values, u);

    ldd W = succ(u);
    auto [W_values, W_solutions] = values(W);
    std::vector<std::uint32_t> u_successors;
    for (const ldd& w: W_values)
    {
      if (contains(U_values, w))
      {
        u_successors.push_back(index(V_values, w));
      }
    }
    text[i] = std::to_string(u_index) + " " + symbolic::print_state(data_index, U_solutions[i]) + ", decoration = " + (includes(V0, u) ? "disjunctive" : "conjunctive") + ", rank = " + std::to_string(rank(u)) + ", successors = " + core::detail::print_list(u_successors);
  }
  return utilities::string_join(text, "\n");
}

/// print the indices of U (must be a subset of V)
inline std::string print_nodes(const ldd& U, const ldd& V)
{
  using namespace sylvan::ldds;
  assert(includes(V, U));

  auto index = [](const std::vector<ldd>& v, const ldd& x)
  {
    auto i = std::find(v.begin(), v.end(), x);
    if (i == v.end())
    {
      throw mcrl2::runtime_error("print_nodes: index error");
    }
    return i - v.begin();
  };

  auto values = [](const ldd& X)
  {
    std::vector<ldd> result;
    auto X_elements = ldd_solutions(X);
    for (const auto& x: X_elements)
    {
      result.push_back(cube(x));
    }
    return std::make_pair(result, X_elements);
  };

  auto [V_values, V_solutions] = values(V);
  auto [U_values, W0_solutions] = values(U);

  std::vector<std::size_t> u;
  for (const ldd& x: U_values)
  {
    u.push_back(index(V_values, x));
  }
  return core::detail::print_set(u);
}

// print the indices of U (subset of V)
inline std::string print_strategy(const ldd& S, const ldd& V)
{
  using namespace sylvan::ldds;

  auto index = [](const std::vector<ldd>& v, const ldd& x)
  {
    auto i = std::find(v.begin(), v.end(), x);
    if (i == v.end())
    {
      throw mcrl2::runtime_error("print_strategy: index error");
    }
    return i - v.begin();
  };

  auto values = [](const ldd& X)
  {
    std::vector<ldd> result;
    auto X_elements = ldd_solutions(X);
    for (const auto& x: X_elements)
    {
      result.push_back(cube(x));
    }
    return std::make_pair(result, X_elements);
  };

  auto interleaved_values = [](const ldd& X)
  {
    std::vector<std::pair<ldd, ldd>> R;
    std::vector<std::uint32_t> from;
    std::vector<std::uint32_t> to;

    auto X_elements = ldd_solutions(X);
    for (const auto& x: X_elements)
    {
      // Take the interleaved strategy and compute two cubes.
      auto it = x.begin();
      from.clear();
      to.clear();

      while (it != x.end())
      {
        from.push_back(*it);
        ++it;
        to.push_back(*it);
        ++it;
      }

      R.emplace_back(cube(from), cube(to));
    }
    return std::make_tuple(R, X_elements);
  };

  auto [V_values, V_solutions] = values(V);
  auto [R_values, R_solutions] = interleaved_values(S);

  std::vector<std::pair<std::size_t, std::size_t>> u;
  for (const auto& [from, to]: R_values)
  {
    u.emplace_back(index(V_values, from), index(V_values, to));
  }
  return core::detail::print_map(u);
}


/// \brief Returns { x in X | x[level] = value }.
inline ldd fix_element(const ldd& X, std::size_t level, std::uint32_t value)
{
  if (level == 0)
  {
    return sylvan::ldds::fix_first_element(X, value);
  }

  // Match the levels before `level` with anything, `level` with value, and keep the levels after it.
  std::vector<std::uint32_t> meta(level, 0);
  meta.push_back(1);
  meta.push_back(static_cast<std::uint32_t>(-1));
  return sylvan::ldds::match(X, sylvan::ldds::cube(std::vector<std::uint32_t>{value}), sylvan::ldds::cube(meta));
}

/// \brief maps proposition variable ldd values to (rank, is_disjunctive)
/// \param propvar_level The level at which the propositional variable is stored.
inline std::map<std::size_t, std::pair<std::size_t, bool>> compute_equation_info(const pbes_system::srf_pbes& pbes,
    const std::vector<symbolic::data_expression_index>& data_index,
    std::size_t propvar_level)
{
  pbes_system::pbes_equation_index equation_index(pbes);

  // map propositional variable names to the corresponding ldd value
  std::map<core::identifier_string, std::uint32_t> propvar_index;
  for (const data::data_expression& X: data_index[propvar_level])
  {
    const auto& X_ = atermpp::down_cast<data::function_symbol>(X);
    std::uint32_t i = propvar_index.size();
    propvar_index[X_.name()] = i;
  }

  // maps ldd values to (rank, is_disjunctive)
  std::map<std::size_t, std::pair<std::size_t, bool>> equation_info;
  for (const auto& equation: pbes.equations())
  {
    const core::identifier_string& name = equation.variable().name();
    std::size_t rank = equation_index.rank(name);
    bool is_disjunctive = !equation.is_conjunctive();
    auto i = propvar_index.find(name);
    if (i != propvar_index.end())
    {
      std::uint32_t ldd_value = i->second;
      equation_info[ldd_value] = { rank, is_disjunctive };
    }
  }

  return equation_info;
}

} // namespace detail

/// \brief This class represents a symbolic (incomplete) parity game with sinks.
///        Many functions have a parameter V that restricts operations to that set of vertices.
class symbolic_parity_game
{
  protected:
    std::array<ldd,2> m_V; // m_V[0] is the set of even nodes, m_V[1] is the set of odd nodes
    const std::vector<symbolic::summand_group> m_summand_groups;
    std::map<std::size_t, ldd> m_rank_map;
    bool m_no_relprod = false;
    bool m_chaining = false;
    bool m_compute_strategy = false;
    strategy_representation m_strategy_representation = strategy_representation::relation;
    bool m_parallel_groups = lace_workers() > 1; // apply the relations of the summand groups in parallel (not with chaining)

    const std::vector<symbolic::data_expression_index>& m_data_index; // for debugging only
    ldd m_all_nodes; // for debugging only

  public:

    /// \brief Determine a symbolic parity game from the given pbes, transition groups and index.
    /// \param propvar_level the level at which the propositional variable is stored.
    /// \param V the set of reachable vertices.
    symbolic_parity_game(const srf_pbes& pbes,
      const std::vector<symbolic::summand_group> summand_groups,
      const std::vector<symbolic::data_expression_index>& data_index,
      std::size_t propvar_level,
      const ldd& V,
      bool no_relprod,
      bool chaining,
      bool strategy,
      strategy_representation representation)
      : m_summand_groups(summand_groups),
        m_no_relprod(no_relprod),
        m_chaining(chaining),
        m_compute_strategy(strategy),
        m_strategy_representation(representation),
        m_data_index(data_index),
        m_all_nodes(V)
    {
      using namespace sylvan::ldds;
      using utilities::detail::contains;

      // Determine priority and owner from the given pbes.
      auto equation_info = detail::compute_equation_info(pbes, data_index, propvar_level);

      m_V[0] = empty_set();
      m_V[1] = empty_set();

      // determine the rank and owner of all states.
      for (const auto& [value, p]: equation_info)
      {
        auto rank = p.first;
        auto is_disjunctive = p.second;
        ldd X = detail::fix_element(V, propvar_level, value);

        auto j = m_rank_map.find(rank);
        if (j == m_rank_map.end())
        {
          m_rank_map[rank] = X;
        }
        else
        {
          j->second = union_(j->second, X);
        }

        if (is_disjunctive)
        {
          m_V[0] = union_(m_V[0], X);
        }
        else
        {
          m_V[1] = union_(m_V[1], X);
        }
      }
    }

    /// \brief Determine a symbolic parity game from the given pbes, transition groups and index.
    /// \param V the set of reachable vertices.
    symbolic_parity_game(const std::vector<symbolic::summand_group>& summand_groups,
      const std::vector<symbolic::data_expression_index>& data_index,
      const ldd& V,
      const ldd& Veven,
      const std::vector<ldd>& prio,
      bool no_relprod,
      bool chaining,
      bool strategy,
      strategy_representation representation)
      : m_summand_groups(summand_groups),
        m_no_relprod(no_relprod),
        m_chaining(chaining),
        m_compute_strategy(strategy),
        m_strategy_representation(representation),
        m_data_index(data_index),
        m_all_nodes(V)
    {
      m_V[0] = Veven;
      m_V[1] = minus(V, Veven);

      std::size_t i = 0;
      for (const auto& p : prio)
      {
        m_rank_map[i] = p;
        ++i;
      }
    }

    /// \returns Prints basic parity game information such as number of vertices per priority and per owners.
    void print_information()
    {
      mCRL2log(log::log_level_t::verbose) << "--- parity game information ---" << std::endl;
      for (const auto&[rank, Vrank] : m_rank_map)
      {
        mCRL2log(log::log_level_t::verbose) << "priority " << rank << ": there are " << satcount(Vrank) << " vertices\n";
      }

      mCRL2log(log::log_level_t::verbose) << "there are " << satcount(m_V[0]) << " even vertices and " << satcount(m_V[1]) << " odd vertices\n";
    }

    /// \returns A string representing the given vertex set in human readable form.
    std::string print_nodes(const ldd& V) const
    {
      return detail::print_nodes(V, m_all_nodes);
    }

    /// \returns A string representing the given strategy in human readable form..
    std::string print_strategy(const ldd& V) const
    {
      return detail::print_strategy(V, m_all_nodes);
    }

    /// \returns A string representing the given strategy in human readable form.
    std::string print_strategy(const symbolic_strategy& S) const
    {
      if (S.representation() == strategy_representation::relation)
      {
        return print_strategy(S.relation());
      }
      std::vector<std::string> layers;
      for (const symbolic_strategy::layer& l: S.layers())
      {
        layers.push_back(print_nodes(l.first) + " -> " + print_nodes(l.second));
      }
      return "[" + utilities::string_join(layers, ", ") + "]";
    }

    /// \returns "  name = S\n" in human readable form, or the empty string if no strategy is computed.
    std::string print_strategy(const std::string& name, const std::optional<symbolic_strategy>& S) const
    {
      return S ? "  " + name + " = " + print_strategy(*S) + "\n" : "";
    }

    /// \returns An empty strategy if compute_strategy holds, and std::nullopt otherwise.
    std::optional<symbolic_strategy> empty_strategy(bool compute_strategy) const
    {
      return compute_strategy ? std::optional<symbolic_strategy>(symbolic_strategy(m_strategy_representation))
                              : std::nullopt;
    }

    bool compute_strategy() const
    {
      return m_compute_strategy;
    }

    strategy_representation representation() const
    {
      return m_strategy_representation;
    }

    /// \returns A string representing the graph restricted to V.
    std::string print_graph(const ldd& V) const
    {
      return detail::print_graph(V, m_all_nodes, m_summand_groups, m_data_index, m_V[0], m_rank_map);
    }

    /// \brief Compute the attractor set for U assuming that sinks(V) = emptyset. Optionally computes a strategy if enabled, empty otherwise.
    /// \param alpha the current player
    /// \param V is the set of states
    /// \param Vplayer a partitioning of the nodes into the sets of even nodes V[0] and odd V[1].
    /// \param I is a set of incomplete vertices.
    /// \param T A set of states such that iteration stops when one of them occurs in the attractor.
    std::pair<ldd, std::optional<symbolic_strategy>> safe_attractor(const ldd& U,
      std::size_t alpha,
      const ldd& V,
      const std::array<const ldd, 2>& Vplayer,
      const ldd& I = sylvan::ldds::empty_set(),
      const ldd& T = sylvan::ldds::empty_set()) const
    {
      return safe_attractor_impl(U, alpha, V, Vplayer, I, T, m_compute_strategy);
    }

    /// \brief The attractor set of safe_attractor, without computing a strategy.
    ldd safe_attractor_set(const ldd& U,
      std::size_t alpha,
      const ldd& V,
      const std::array<const ldd, 2>& Vplayer,
      const ldd& I = sylvan::ldds::empty_set()) const
    {
      return safe_attractor_impl(U, alpha, V, Vplayer, I, sylvan::ldds::empty_set(), false).first;
    }

  private:
    std::pair<ldd, std::optional<symbolic_strategy>> safe_attractor_impl(const ldd& U,
      std::size_t alpha,
      const ldd& V,
      const std::array<const ldd, 2>& Vplayer,
      const ldd& I,
      const ldd& T,
      bool compute_strategy) const
    {
      stopwatch attractor_watch;
      mCRL2log(log::log_level_t::debug) << "safe_attractor: start attractor set computation\n";
      mCRL2log(log::log_level_t::trace) << "  player = " << alpha << "\n"
                           << "  U = " << print_nodes(U) << "\n"
                           << "  I = " << print_nodes(I) << "\n"
                           << "  T = " << print_nodes(T) << "\n";

      using namespace sylvan::ldds;

      std::size_t iter = 0;
      ldd Z = U;
      ldd todo = U;
      ldd Zoutside = minus(V, Z);
      std::optional<symbolic_strategy> strategy = empty_strategy(compute_strategy);

      while (todo != empty_set())
      {
        mCRL2log(log::log_level_t::trace) << "safe_attractor: start iteration " << iter << "\n";
        mCRL2log(log::log_level_t::trace) << "  Z = " << print_nodes(Z) << "\n"
                                          << "  todo = " << print_nodes(todo) << "\n"
                                          << "  Zoutside = " << print_nodes(Zoutside) << "\n"
                                          << print_strategy("strategy", strategy);

        // Terminate early when a vertex in T was found.
        if (intersect(T, Z) != empty_set() )
        {
          return std::make_pair(Z, strategy);
        }

        stopwatch iter_start;

        const auto& [pred, pred_strategy]
          = safe_control_predecessors_impl(alpha, todo, Zoutside, Zoutside, V, Vplayer, I, compute_strategy);
        mCRL2log(log::log_level_t::trace) << "safe_attractor: computed safe_control_predecessors\n"
                                          << "  pred = " << print_nodes(pred) << "\n"
                                          << print_strategy("pred_strategy", pred_strategy);

        todo = minus(pred, Z);
        add_strategy(strategy, pred_strategy);
        Z = union_(Z, todo);
        Zoutside = minus(Zoutside, todo);

        mCRL2log(log::log_level_t::debug) << "safe_attractor: attractor set iteration " << iter
                             << " (time = " << std::setprecision(2) << std::fixed << iter_start.seconds() << "s)"
                             << std::endl;

        ++iter;
      }
      
      mCRL2log(log::log_level_t::debug) << "safe_attractor: finished attractor set computation (time = " << std::setprecision(2)
                           << std::fixed << attractor_watch.seconds() << "s)" << std::endl;

      mCRL2log(log::log_level_t::trace) << "safe_attractor: start iteration " << iter << "\n";
      mCRL2log(log::log_level_t::trace) << "  Z = " << print_nodes(Z) << "\n"
                                        << "  todo = " << print_nodes(todo) << "\n"
                                        << "  Zoutside = " << print_nodes(Zoutside) << "\n"
                                        << print_strategy("strategy", strategy);
      return std::make_pair(Z, strategy);
    }

  public:
    /// \brief Compute the monotone attractor set for U assuming that sinks(V) = emptyset.
    /// \param alpha the current player.
    /// \param c priority.
    /// \param V the set of all vertices.
    /// \param Vplayer a partitioning of the nodes into the sets of even nodes V[0] and odd V[1].
    ldd safe_monotone_attractor(const ldd& U,
       std::size_t alpha,
       std::size_t c,
       const ldd& V,
       const std::array<const ldd, 2>& Vplayer,
       const ldd& I = sylvan::ldds::empty_set(),
       const ldd& T = sylvan::ldds::empty_set()) const
    {
      using namespace sylvan::ldds;

      stopwatch attractor_watch;
      mCRL2log(log::log_level_t::debug) << "safe_monotone_attractor: start monotone attractor set computation\n";

      using namespace sylvan::ldds;

      // Compute the set of states with at least priority c.
      ldd Vc = empty_set();
      for (const auto&[rank, Vrank] : m_rank_map)
      {
        if (rank >= c)
        {
          Vc = union_(Vc, Vrank);
        }
      }

      // Vertices of player alpha and priority c
      std::size_t iter = 0;
      ldd Z = empty_set();
      ldd todo = U; // union of U and X

      ldd Zoutside = V; // V minus Z
      while (todo != empty_set())
      {
        // Terminate early when a vertex in T was found.
        if (intersect(T, Z) != empty_set() )
        {
          return Z;
        }

        mCRL2log(log::log_level_t::trace) << "safe_monotone_attractor: todo = " << print_nodes(todo) << std::endl;
        mCRL2log(log::log_level_t::trace) << "safe_monotone_attractor: Zoutside = " << print_nodes(Zoutside) << std::endl;
        stopwatch iter_start;

        todo = intersect(Vc,
          minus(
            safe_control_predecessors_impl(alpha, union_(todo, U), V, minus(Zoutside, U), Vc, Vplayer, I, false).first,
            Z));
        Z = union_(Z, todo);
        Zoutside = minus(Zoutside, todo);

        mCRL2log(log::log_level_t::debug) << "safe_monotone_attractor: monotone attractor set iteration " << iter
                             << " (time = " << std::setprecision(2) << std::fixed << iter_start.seconds() << "s)"
                             << std::endl;

        ++iter;
      }

      mCRL2log(log::log_level_t::debug) << "safe_monotone_attractor: finished monotone attractor set computation (time = "
                           << std::setprecision(2) << std::fixed << attractor_watch.seconds() << "s)" << std::endl;
      return Z;
    }

    /// \returns (min, Vmin) where min is the minimum rank in V and Vmin is the set of vertices with the minimum rank in V
    std::pair<std::size_t, ldd> get_min_rank(const ldd& V) const
    {
      using namespace sylvan::ldds;

      for (const auto& i: m_rank_map)
      {
        ldd Vmin = intersect(V, i.second);
        if (Vmin != empty_set())
        {
          std::size_t min_rank = i.first;
          return { min_rank, Vmin };
        }
      }

      throw mcrl2::runtime_error("get_min_rank did not find any nodes");
    }

    /// \brief Computes the pair of even and odd vertices.
    std::array<const ldd, 2> players(const ldd& V) const
    {
      return { intersect(V, m_V[0]), intersect(V, m_V[1]) };
    }

    /// \brief Computes the vertices with even parity priority that are not sinks and the same for odd.
    std::array<const ldd, 2> parity(const ldd& V) const
    {
      std::array<ldd, 2> parity;
      for (const auto&[rank, Vrank] : ranks())
      {
        parity[rank % 2] = sylvan::ldds::union_(parity[rank % 2], Vrank);
      }

      ldd Vother = minus(V, sinks(V, V));
      return { intersect(Vother, parity[0]), intersect(Vother, parity[1]) };
    }

    /// \brief Computes all vertices above priority c.
    ldd prio_above(const ldd& V, std::size_t c) const
    {
      // Compute the set of states with at least priority c.
      ldd Vc = sylvan::ldds::empty_set();
      for (const auto&[rank, Vrank] : m_rank_map)
      {
        if (rank >= c)
        {
          Vc = union_(Vc, Vrank);
        }
      }

      return intersect(V, Vc);
    }

    /// \brief Removes all winning states (and updates winning partition).
    ldd compute_total_graph(const ldd& V,
      const ldd& I,
      const ldd& Vsinks,
      std::array<ldd, 2>& winning,
      std::array<std::optional<symbolic_strategy>, 2>& strategy) const
    {
      using namespace sylvan::ldds;
      std::array<const ldd, 2> Vplayer = players(V);

      // After removing the deadlock (winning) states the resulting set of states is a total graph.
      mCRL2log(log::log_level_t::debug) << "compute_total_graph: removing winning regions" << std::endl;
      if (Vsinks != empty_set())
      {
        mCRL2log(log::log_level_t::trace) << "compute_total_graph: adding sinks to winning sets.\n"
        << "  Vsinks = " << print_nodes(Vsinks) << std::endl;
        winning[0] = union_(winning[0], intersect(Vsinks, m_V[1]));
        winning[1] = union_(winning[1], intersect(Vsinks, m_V[0]));
        mCRL2log(log::log_level_t::trace) << "compute_total_graph: new winning sets are:\n"
                            << "  W[0] = " << print_nodes(winning[0]) << "\n"
                            << "  W[1] = " << print_nodes(winning[1]) << "\n";
      }
      else
      {
        mCRL2log(log::log_level_t::trace) << "compute_total_graph: there are no sinks.\n";
      }

      mCRL2log(log::log_level_t::trace)
        << "compute_total_graph: extending winning sets using attractor set computations. Initial winning sets are:\n"
        << "  W[0] = " << print_nodes(winning[0]) << "\n"
        << "  W[1] = " << print_nodes(winning[1]) << "\n"
        << print_strategy("S[0]", strategy[0]) << print_strategy("S[1]", strategy[1]);

      std::array<std::optional<symbolic_strategy>, 2> attr_strategy;
      mCRL2log(log::log_level_t::trace) << "compute_total_graph: compute safe attractor into W[0]\n";
      std::tie(winning[0], attr_strategy[0]) = safe_attractor(winning[0], 0, V, Vplayer, I);

      mCRL2log(log::log_level_t::trace) << "compute_total_graph: compute safe attractor into W[1]\n";
      std::tie(winning[1], attr_strategy[1]) = safe_attractor(winning[1], 1, V, Vplayer, I);

      mCRL2log(log::log_level_t::trace) << "compute_total_graph: extended winning sets to:\n"
                                        << "  W[0] = " << print_nodes(winning[0]) << "\n"
                                        << "  W[1] = " << print_nodes(winning[1]) << "\n"
                                        << "with attractor strategy:\n"
                                        << print_strategy("S[0]", attr_strategy[0])
                                        << print_strategy("S[1]", attr_strategy[1]);

      // Update strategy with attractor strategy. Note this is done in-place
      for (std::size_t alpha = 0; alpha < 2; ++alpha)
      {
        // The strategies of detect_fatal_attractors and of a partial solution can be missing.
        if (!strategy[alpha].has_value())
        {
          strategy[alpha] = empty_strategy(m_compute_strategy);
        }
        add_strategy(strategy[alpha], attr_strategy[alpha]);
      }

      mCRL2log(log::log_level_t::trace) << "compute_total_graph: combined strategies are:\n"
                                        << print_strategy("S[0]", strategy[0]) << print_strategy("S[1]", strategy[1]);

      // After removing the deadlock (winning) states the resulting set of states is a total graph.
      return minus(minus(V, winning[0]), winning[1]);
    }

    /// \brief Computes the set of vertices for which partial solving is safe w.r.t. alpha.
    ldd compute_safe_vertices(
        std::size_t alpha,
        const ldd& V,
        const ldd& I) const
    {
      using namespace sylvan::ldds;

      // Compute the safe sets from the resulting subgraph.
      std::array<const ldd, 2> Vplayer = players(V);
      ldd S = sinks(I, V);
      return minus(V, safe_attractor_set(union_(intersect(I, Vplayer[1 - alpha]), S), 1 - alpha, V, Vplayer));
    }

    /// \brief Returns the mapping from priorities (ranks) to vertex sets.
    const std::map<std::size_t, ldd>& ranks() const { return m_rank_map; }

    /// \returns The set { u in U | exists v in V: u -> v }
    ldd predecessors(const ldd& U, const ldd& V) const
    {
      using namespace sylvan::ldds;

      if (m_parallel_groups && !m_no_relprod)
      {
        return symbolic::relprev_groups_parallel(U, V, m_summand_groups);
      }

      ldd result;
      for (int i = static_cast<int>(m_summand_groups.size()) - 1; i >= 0; --i)
      {
        const symbolic::summand_group& group = m_summand_groups[i];

        stopwatch watch;
        result = union_(result, predecessors(U, V, group));
        mCRL2log(log::log_level_t::trace) << "predecessors: added predecessors for group " << i << " out of " << m_summand_groups.size()
                               << " (time = " << std::setprecision(2) << std::fixed << watch.seconds() << "s)\n";
      }

      return result;
    }

    /// \brief Compute the safe control attractor set for U w.r.t. vertices in V.
    ///        The set W is a set of vertices that restrict chaining.
    ldd safe_control_predecessors(std::size_t alpha,
      const ldd& U,
      const ldd& V,
      const ldd& W,
      const std::array<const ldd, 2>& Vplayer,
      const ldd& I = sylvan::ldds::empty_set()) const
    {
      ldd outside = minus(V, U);
      return safe_control_predecessors_impl(alpha, U, V, outside, W, Vplayer, I, false).first;
    }

    /// \brief Computes the set of vertices in U subseteq V that are sinks (no outgoing edges into V).
    ldd sinks(const ldd& U, const ldd& V) const
    {
      return minus(U, predecessors(U, V));
    }

    /// Returns a symbolic parity game where the strategy has been applied for vertices belonging to player alpha.
    /// The game computes no strategies.
    symbolic_parity_game apply_strategy(bool alpha, const ldd& strategy) const
    {
      std::vector<symbolic::summand_group> summand_groups;

      for (auto group : m_summand_groups)
      {
        std::vector<std::uint32_t> read_projection;
        for (const auto& idx : group.read_pos)
        {
          if (idx + 1 > read_projection.size())
          {
            read_projection.resize(idx + 1);
          }

          read_projection[idx] = 1;
        }

        mCRL2log(log::log_level_t::trace) << "L = " << print_relation(m_data_index, group.L, group.read, group.write) << std::endl;

        // Figure out if the group belongs to player alpha.
        bool is_odd = (sylvan::ldds::intersect(sylvan::ldds::project(group.L, sylvan::ldds::cube(read_projection)), sylvan::ldds::project(m_V[0], group.Ip)) == sylvan::ldds::empty_set());
        if (is_odd)
        {
          mCRL2log(log::log_level_t::trace) << "apply_strategy: summand group " << summand_groups.size() << " belongs to player odd" << std::endl;
        }
        else
        {
          mCRL2log(log::log_level_t::trace) << "apply_strategy: summand group " << summand_groups.size() << " belongs to player even"
                               << std::endl;
        }

        if (is_odd == alpha)
        {
          if (strategy != sylvan::ldds::empty_set())
          {
            // Compute the projection vector based on the read and write parameters of the summand group.
            std::vector<std::uint32_t> projection(sylvan::ldds::height(strategy), 0);

            for (const auto& read_idx : group.read)
            {
              projection[2*read_idx] = 1;
            }

            for (const auto& write_idx : group.write)
            {
              projection[2*write_idx+1] = 1;
            }

            ldd projected_strategy = sylvan::ldds::project(strategy, sylvan::ldds::cube(projection));

            group.L = sylvan::ldds::intersect(group.L, projected_strategy);
          }
          else
          {
            // Deal with the special case that the strategy is empty.
            group.L = sylvan::ldds::empty_set();
          }
        }
        mCRL2log(log::log_level_t::trace) << "L = " << print_relation(m_data_index, group.L, group.read, group.write) << std::endl;

        summand_groups.push_back(group);
      }

      // This conversion is kind of unnecessary.
      std::vector<ldd> prio;
      for (const auto& [p, vertices] : m_rank_map)
      {
        if (p + 1 > prio.size())
        {
          prio.resize(p + 1);
        }

        prio[p] = vertices;
      }

      // The result is only solved for its winning sets, so it computes no strategies.
      symbolic_parity_game result(summand_groups,
        m_data_index,
        m_all_nodes,
        m_V[0],
        prio,
        m_no_relprod,
        m_chaining,
        false,
        m_strategy_representation);
      return result;
    }

private:
    /// \returns The set { u in U | exists v in V: u -> v }, where -> is described by the given group.
    ldd predecessors(const ldd& U, const ldd& V, const symbolic::summand_group& group) const
    {
      return m_no_relprod ? symbolic::alternative_relprev(V, group, U) : relprev(V, group.L, group.Ir, U);
    }

    /// \returns A set of vertices P = { u in U | exists v in V: u ->* v } where ->* only visits intermediate vertices
    /// in W (but u may be outside W) (without chaining ->* = ->), and a strategy for player alpha on P \setminus U.
    ///
    /// \pre U,W subseteq V.
    /// \param compute_strategy Whether to compute the strategy.
    std::pair<ldd, std::optional<symbolic_strategy>> predecessors_chaining(const std::size_t alpha,
      const ldd& U,
      const ldd& V,
      const ldd& W,
      const std::array<const ldd, 2>& Vplayer,
      bool compute_strategy) const
    {
      using namespace sylvan::ldds;

      ldd P(empty_set());
      std::optional<symbolic_strategy> strategy = empty_strategy(compute_strategy);

      ldd todo = V;
      for (int i = static_cast<int>(m_summand_groups.size()) - 1; i >= 0; --i)
      {
        const symbolic::summand_group& group = m_summand_groups[i];

        stopwatch watch;
        ldd todo1 = predecessors(U, todo, group);
        mCRL2log(log::log_level_t::trace) << "predecessors_chaining: added predecessors for group " << i << " out of "
                             << m_summand_groups.size() << " (time = " << std::setprecision(2) << std::fixed
                             << watch.seconds() << "s)\n";

        P = union_(P, todo1);
        if (strategy.has_value())
        {
          strategy->add(minus(intersect(todo1, Vplayer[alpha]), todo), todo);
        }
        todo = union_(todo, intersect(todo1, W));
      }

      return {P, strategy};
    }

    /// \brief Compute the safe control attractor set for U where chaining is restricted to W and V are vertices
    /// considered as control predecessors (can be different from outside).
    ///        The set outside should be minus(V, U)
    /// \param compute_strategy Whether to compute a strategy. It is only valid if every candidate of alpha in V is in
    ///        W, since a candidate outside W can otherwise get a strategy for several groups.
    std::pair<ldd, std::optional<symbolic_strategy>> safe_control_predecessors_impl(std::size_t alpha,
      const ldd& U,
      const ldd& V,
      const ldd& outside,
      const ldd& W,
      const std::array<const ldd, 2>& Vplayer,
      const ldd& I,
      bool compute_strategy) const
    {
      using namespace sylvan::ldds;

      mCRL2log(log::log_level_t::trace) << "safe_control_predecessors_impl: computing safe control predecessors\n"
        << "  alpha = " << alpha << "\n"
        << "  U = " << print_nodes(U) << "\n"
        << "  outside = " << print_nodes(outside) << "\n"
        << "  W = " << print_nodes(W) << "\n"
        << "  I = " << print_nodes(I) << "\n";
        
      ldd P(empty_set());
      std::optional<symbolic_strategy> strategy = empty_strategy(compute_strategy);
      if(m_chaining)
      {
        std::tie(P, strategy)
          = predecessors_chaining(alpha, V, U, intersect(Vplayer[alpha], W), Vplayer, compute_strategy);
      }
      else
      {
        P = predecessors(V, U);
      }

      ldd Palpha = intersect(P, Vplayer[alpha]);
      ldd Pforced = minus(intersect(P, Vplayer[1-alpha]), I);

      // the predecessor computation without chaining does not compute a strategy
      // so we still need to calculate it.
      if (!m_chaining && strategy.has_value())
      {
        strategy->add(minus(Palpha, U), U);
      }

      mCRL2log(log::log_level_t::trace) << "safe_control_predecessors_impl: initialized to\n"
                                        << "  P = " << print_nodes(P) << "\n"
                                        << "  Palpha = " << print_nodes(Palpha) << "\n"
                                        << "  Pforced = " << print_nodes(Pforced) << "\n"
                                        << print_strategy("strategy", strategy);

      // Removing the predecessors group by group gives the same set as removing the predecessors
      // of all groups at once, since predecessors(U, V, group) = predecessors(U', V, group) ∩ U for U ⊆ U'.
      if (m_parallel_groups && !m_no_relprod)
      {
        Pforced = minus(Pforced, predecessors(Pforced, outside));
        return std::make_pair(union_(Palpha, Pforced), strategy);
      }

      for (std::size_t i = 0; i < m_summand_groups.size(); ++i)
      {
        const symbolic::summand_group& group = m_summand_groups[i];

        stopwatch watch;
        Pforced = minus(Pforced, predecessors(Pforced, outside, group));

        mCRL2log(log::log_level_t::trace) << "safe_control_predecessors_impl: removed 1 - alpha predecessors for group " << i << " out of " << m_summand_groups.size()
                               << " (time = " << std::setprecision(2) << std::fixed << watch.seconds() << "s)\n";
      }

      return std::make_pair(union_(Palpha, Pforced), strategy);
    }
};

} // namespace mcrl2::pbes_system



#endif // MCRL2_ENABLE_SYLVAN

#endif // MCRL2_PBES_SYMBOLIC_PBESSOLVE_H

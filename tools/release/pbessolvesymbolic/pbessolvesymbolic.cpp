// Author(s): Jeroen Keiren, Wieger Wesselink
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file pbessolvesymbolic.cpp

#include <array>
#include <cassert>
#include <cstddef>
#include <iomanip>
#include <string>
#include <sylvan_ldd.hpp>

#include "mcrl2/core/identifier_string.h"
#include "mcrl2/data/rewriter_tool.h"
#include "mcrl2/pbes/detail/pbes_io.h"
#include "mcrl2/pbes/detail/pbes_remove_counterexample_info.h"
#include "mcrl2/pbes/detail/pbessolve_algorithm.h"
#include "mcrl2/pbes/pbes.h"
#include "mcrl2/pbes/pbes_expression.h"
#include "mcrl2/pbes/pbesinst_structure_graph.h"
#include "mcrl2/pbes/pbesreach.h"
#include "mcrl2/pbes/pbesreach_partial.h"
#include "mcrl2/pbes/rewriters/data_rewriter.h"
#include "mcrl2/pbes/srf_pbes.h"
#include "mcrl2/pbes/structure_graph_io.h"
#include "mcrl2/pbes/symbolic_pbessolve.h"
#include "mcrl2/pbes/symbolic_strategy.h"
#include "mcrl2/pbes/unify_parameters.h"
#include "mcrl2/utilities/exception.h"
#include "mcrl2/utilities/execution_timer.h"
#include "mcrl2/utilities/file_utility.h"
#include "mcrl2/utilities/input_output_tool.h"
#include "mcrl2/utilities/logger.h"
#include "mcrl2/utilities/parallel_tool.h"
#include "mcrl2/utilities/power_of_two.h"

using namespace mcrl2;
using namespace mcrl2::pbes_system;

using data::tools::rewriter_tool;
using utilities::tools::input_output_tool;
using utilities::tools::parallel_tool;

/// \brief The arguments for the lace task.
struct arguments
{
  pbes_system::symbolic_reachability_options options;
  std::string input_filename;
  std::string output_filename;
  std::string evidence_filename;
  std::string structure_graph_filename;
  std::string lpsfile;
  std::string ltsfile;
  mcrl2::utilities::execution_timer& timer;
};

TASK_DECL_1(bool, pbessolvesymbolic_task, arguments*); // NOLINT(cppcoreguidelines-pro-type-cstyle-cast)
#define pbessolvesymbolic_task(a) RUN(pbessolvesymbolic_task, a) // NOLINT(cppcoreguidelines-macro-usage)

namespace mcrl2::pbes_system
{

namespace detail
{

/// \brief Computes the LDD cube for the vertex X, i.e. the state vector [name, param_0, ...] of X
///        stored in the variable order: level i holds index(state[variable_order[i]]).
/// \returns false if X is not a vertex of the symbolic game, because its name is not in propvar_map
///          or one of its parameter values is not in data_index; the contents of cube are then
///          unspecified.
///
/// If X is the target of an edge, this is expected as the exploration may have been partial, and it
/// says that the edge is not in the strategy; we shall prune it.
/// If X is the source it means the two instantiations have
/// gone out of step, so we have encountered a vertex that was not visited during symbolic exploration, and we must not
/// prune it.
inline bool vertex_cube(const propositional_variable_instantiation& X,
  const std::vector<symbolic::data_expression_index>& data_index,
  const std::unordered_map<core::identifier_string, data::data_expression>& propvar_map,
  const std::vector<std::size_t>& variable_order,
  std::vector<std::uint32_t>& cube)
{
  cube.clear();

  std::unordered_map<core::identifier_string, data::data_expression>::const_iterator propvar_it
    = propvar_map.find(X.name());
  if (propvar_it == propvar_map.end())
  {
    return false;
  }

  std::vector<data::data_expression> state;
  state.reserve(variable_order.size());
  state.push_back(propvar_it->second);
  state.insert(state.end(), X.parameters().begin(), X.parameters().end());
  if (state.size() != variable_order.size())
  {
    return false;
  }

  for (std::size_t level = 0; level < variable_order.size(); ++level)
  {
    std::size_t value_index = data_index[level].index(state[variable_order[level]]);
    if (value_index == symbolic::data_expression_index::npos)
    {
      return false;
    }
    cube.push_back(static_cast<std::uint32_t>(value_index));
  }
  return true;
}

} // namespace detail

class pbesinst_symbolic_counter_example_structure_graph_algorithm : public pbesinst_structure_graph_algorithm
{
public:
  pbesinst_symbolic_counter_example_structure_graph_algorithm(structure_graph& G,
    const pbessolve_options& options,
    const pbes& p,
    bool _alpha,
    const std::unordered_map<core::identifier_string, data::data_expression>& _propvar_map,
    const std::vector<symbolic::data_expression_index>& _data_index,
    const std::vector<std::size_t>& _variable_order,
    const sylvan::ldds::ldd& Valpha_,
    const symbolic_strategy& S,
    bool _determinize_strategy = true,
    std::optional<data::rewriter> rewriter = std::nullopt)
    : pbesinst_structure_graph_algorithm(options, p, G, rewriter),
      alpha(_alpha),
      strategy(S),
      Valpha(Valpha_),
      determinize_strategy(_determinize_strategy),
      data_index(_data_index),
      variable_order(_variable_order),
      propvar_map(_propvar_map),
      X_false(p.equations()[p.equations().size() - 2].variable().name()),
      X_true(p.equations()[p.equations().size() - 1].variable().name())
  {}

  std::function<pbes_expression(const propositional_variable_instantiation&)> phi_substitution(
    const std::size_t thread_index,
    const fixpoint_symbol& symbol,
    const propositional_variable_instantiation& X,
    const pbes_expression& phi) override
  {
    return compose_substitutions(X_false_X_true_substitution(X_false, X_true),
      compose_substitutions(rewrite_star_substitution(data_index, propvar_map, variable_order, strategy, Valpha, X, alpha),
        pbesinst_structure_graph_algorithm::phi_substitution(thread_index, symbol, X, phi)));
  }

  /// \brief Restricts the right-hand side of an equation for a vertex of the winning player to a
  ///        single strategy successor.
  ///
  /// The strategy computed by the symbolic solver is a Cartesian over-approximation, which for a
  /// game with a single priority is the full relation. Keeping one successor per vertex of the
  /// winning player keeps this second instantiation from re-exploring the entire game.
  ///
  /// Not done in rewrite_star_substitution: that substitution is applied while psi is still being
  /// constructed, where the choice can be consumed by an occurrence that is discarded again.
  void rewrite_psi(const std::size_t /* thread_index */,
    pbes_expression& result,
    const fixpoint_symbol& /* symbol */,
    const propositional_variable_instantiation& X,
    const pbes_expression& psi) override
  {
    result = psi;

    if (!determinize_strategy)
    {
      return;
    }

    // The counter example equations (those in L) are not part of the symbolic game and have no
    // strategy. They are knowingly absent from propvar_map, so skip them before the lookup below.
    if (mcrl2::pbes_system::detail::is_counter_example_name(X.name()))
    {
      return;
    }

    // Only the vertices of player alpha have a strategy; for the other player every successor has
    // to be kept. As in rewrite_star_substitution, an unresolvable cube means that X is unknown to
    // the symbolic exploration, which must never be grounds for pruning.
    std::vector<std::uint32_t> X_cube;
    if (!detail::vertex_cube(X, data_index, propvar_map, variable_order, X_cube) || !sylvan::ldds::member_cube(Valpha, X_cube))
    {
      return;
    }

    // Collect the successors that rewrite_star_substitution has kept, i.e. the closed occurrences
    // that are not counter example variables (those are in L and are always kept).
    propositional_variable_instantiation chosen;
    std::vector<std::uint32_t> chosen_cube;
    std::vector<std::uint32_t> Y_cube;
    std::size_t count = 0;

    for (const propositional_variable_instantiation& Y: find_propositional_variable_instantiations(psi))
    {
      if (!find_free_variables(Y).empty() || mcrl2::pbes_system::detail::is_counter_example_name(Y.name())
          || !detail::vertex_cube(Y, data_index, propvar_map, variable_order, Y_cube))
      {
        continue;
      }

      // Choose the candidate with the smallest cube. Note that the iteration order of the set above
      // is the order of the aterm addresses, which is not reproducible over different runs, whereas
      // the order on the cubes is.
      if (count == 0 || Y_cube < chosen_cube)
      {
        chosen = Y;
        chosen_cube = Y_cube;
      }
      ++count;
    }

    if (count < 2)
    {
      return;
    }

    mCRL2log(log::log_level_t::debug) << "determinize strategy for " << X << ": keeping " << chosen << " out of " << count
                         << " successors" << std::endl;

    pbes_system::simplify_rewriter simplify;
    pbes_expression reduced;
    simplify(reduced, psi, keep_one_successor_substitution(data_index, propvar_map, variable_order, chosen, alpha));

    // There should be at least one disjunct / conjunct that
    // survives to ensure that player alpha wins.
    assert(alpha == 0 ? !is_false(reduced) : !is_true(reduced));

    result = reduced;
  }

private:
  bool alpha;
  symbolic_strategy_lookup strategy;
  sylvan::ldds::ldd Valpha;
  bool determinize_strategy;
  const std::vector<symbolic::data_expression_index>& data_index;
  const std::vector<std::size_t>& variable_order;
  const std::unordered_map<core::identifier_string, data::data_expression>& propvar_map;
  const core::identifier_string& X_false;
  const core::identifier_string& X_true;

  struct X_false_X_true_substitution
  {
    const core::identifier_string& X_false;
    const core::identifier_string& X_true;

    X_false_X_true_substitution(const core::identifier_string& X_false, const core::identifier_string& X_true)
      : X_false(X_false),
        X_true(X_true)
    {}

    pbes_expression operator()(const propositional_variable_instantiation& x)
    {
      if (x.name() == X_false)
      {
        return false_();
      }
      else if (x.name() == X_true)
      {
        return true_();
      }
      else
      {
        return x;
      }
    }
  };

  /// Replaces every closed successor except the chosen one by the constant that is losing for
  /// player alpha, so that only a single strategy edge remains. See rewrite_psi above.
  struct keep_one_successor_substitution
  {
    const std::vector<symbolic::data_expression_index>& data_index;
    const std::unordered_map<core::identifier_string, data::data_expression>& propvar_map;
    const std::vector<std::size_t>& variable_order;
    const propositional_variable_instantiation& chosen;
    const bool alpha;

    mutable std::vector<std::uint32_t> cube;

    keep_one_successor_substitution(const std::vector<symbolic::data_expression_index>& data_index,
      const std::unordered_map<core::identifier_string, data::data_expression>& propvar_map,
      const std::vector<std::size_t>& variable_order,
      const propositional_variable_instantiation& chosen,
      bool alpha)
      : data_index(data_index),
        propvar_map(propvar_map),
        variable_order(variable_order),
        chosen(chosen),
        alpha(alpha)
    {}

    pbes_expression operator()(const propositional_variable_instantiation& Y) const
    {
      // Keep the chosen successor, the counter example variables (they are in L), the occurrences
      // that are not closed, and anything that is unknown to the symbolic exploration.
      if (Y == chosen || !find_free_variables(Y).empty()
          || mcrl2::pbes_system::detail::is_counter_example_name(Y.name())
          || !detail::vertex_cube(Y, data_index, propvar_map, variable_order, cube))
      {
        return Y;
      }

      return alpha == 0 ? false_() : true_();
    }
  };

  /// Removes PBES expressions that are irrelevant w.r.t the given strategy
  struct rewrite_star_substitution
  {
    mutable std::vector<std::uint32_t> Y_cube;

    const std::vector<symbolic::data_expression_index>& data_index;
    const std::unordered_map<core::identifier_string, data::data_expression>& propvar_map;
    const std::vector<std::size_t>& variable_order;
    const sylvan::ldds::ldd& Valpha;
    const propositional_variable_instantiation& X;
    const bool alpha;

    // Everything below depends only on X, so it is computed once in the constructor instead of
    // once per successor Y (phi_substitution, and hence this substitution, is constructed once
    // per equation, but operator() below is called once per successor in the right-hand side).
    std::vector<std::uint32_t> m_X_cube;
    bool m_X_is_counter_example; // X is a counter example equation, i.e. in L
    bool m_X_known; // X was resolved to a vertex of the symbolic game
    bool m_X_is_alpha;
    strategy_successors m_successors; // the successors of X allowed by the strategy, if X is of player alpha

    rewrite_star_substitution(const std::vector<symbolic::data_expression_index>& data_index,
      const std::unordered_map<core::identifier_string, data::data_expression>& propvar_map,
      const std::vector<std::size_t>& variable_order,
      const symbolic_strategy_lookup& strategy,
      const sylvan::ldds::ldd& Valpha,
      const propositional_variable_instantiation& X,
      bool alpha)
      : data_index(data_index),
        propvar_map(propvar_map),
        variable_order(variable_order),
        Valpha(Valpha),
        X(X),
        alpha(alpha)
    {
      // TODO: This depends on the encoding used in pbesreach.
      // The counter example equations (those in L) are not part of the symbolic game, so they are
      // knowingly absent from propvar_map. Recognising them here keeps a failure of vertex_cube a
      // reliable indication that the two instantiations have gone out of step.
      m_X_is_counter_example = mcrl2::pbes_system::detail::is_counter_example_name(X.name());
      m_X_known = !m_X_is_counter_example && detail::vertex_cube(X, data_index, propvar_map, variable_order, m_X_cube);
      m_X_is_alpha = m_X_known && sylvan::ldds::member_cube(Valpha, m_X_cube);
      if (m_X_is_alpha)
      {
        m_successors = strategy.successors(m_X_cube);
      }
    }

    pbes_expression operator()(const propositional_variable_instantiation& Y) const
    {
      // the rewrite_star substitution is only applicable to closed PVIs.
      if (!find_free_variables(Y).empty())
      {
        mCRL2log(log::log_level_t::trace) << "rewrite_star " << Y << " contains free variables, not applying substitution\n";
        return Y;
      }

      if (mcrl2::pbes_system::detail::is_counter_example_name(Y.name()))
      {
        // If Y in L return Y
        mCRL2log(log::log_level_t::debug) << "rewrite_star " << Y << " is counter example equation (in L)" << std::endl;
        return Y;
      }

      if (!m_X_known)
      {
        // X could not be resolved to a known vertex in the symbolic exploration. This is a second,
        // independent source of blow-up if it ever happens; preserve the pre-existing behaviour of
        // treating X as not belonging to alpha, i.e. do not prune. For counter example equations
        // this is expected and not worth reporting.
        if (!m_X_is_counter_example)
        {
          mCRL2log(log::log_level_t::debug) << "rewrite_star " << X << " could not be resolved to a known vertex, not pruning"
                               << std::endl;
        }
        return Y;
      }

      if (m_X_is_alpha)
      {
        // Determine whether (X, Y) is in the strategy.
        // If Y is not a vertex of the symbolic game,
        // which happens when the exploration was partial, then it certainly is not: the strategy is
        // winning within the explored part, so player alpha never needs an edge that leaves it.
        bool in_strategy = false;
        if (detail::vertex_cube(Y, data_index, propvar_map, variable_order, Y_cube))
        {
          in_strategy = m_successors.contains(Y_cube);
        }

        if (in_strategy)
        {
          // If Y in E0
          mCRL2log(log::log_level_t::debug) << "rewrite_star " << Y << " is reachable" << std::endl;
          return Y;
        }
        else
        {
          if (alpha == 0)
          {
            // If Y is not reachable, replace it by false
            mCRL2log(log::log_level_t::debug) << "rewrite_star " << Y << " is not reachable, becomes false" << std::endl;
            return false_();
          }
          else
          {
            // If Y is not reachable, replace it by true
            mCRL2log(log::log_level_t::debug) << "rewrite_star " << Y << " is not reachable, becomes true" << std::endl;
            return true_();
          }
        }
      }
      else
      {
        mCRL2log(log::log_level_t::debug) << "rewrite_star " << Y << " is reachable" << std::endl;
        return Y;
      }
    }
  };
};

} // namespace mcrl2::pbes_system

class pbessolvesymbolic_tool : public parallel_tool<rewriter_tool<input_output_tool>>
{
  using super = parallel_tool<rewriter_tool<input_output_tool>>;

protected:
  pbes_system::symbolic_reachability_options options;

  // Lace options
  std::size_t lace_dqsize = static_cast<std::size_t>(1024 * 1024 * 4); // set large default
  std::size_t lace_stacksize = 0; // use default

  // Sylvan options
  std::size_t memory_limit = 3;
  std::size_t initial_ratio = 16;
  std::size_t table_ratio = 1;

  // Counter example options.
  std::string lpsfile;
  std::string ltsfile;
  std::string evidence_file;

  // If non-empty, the strategy-guided structure graph is written here in binary.
  std::string structure_graph_file;

  void add_options(utilities::interface_description& desc) override
  {
    super::add_options(desc);
    desc.add_option("lace-dqsize",
      utilities::make_optional_argument("NUM", "4194304"),
      "set the length of Lace task queue (default 1024*1024*4)");
    desc.add_option("lace-stacksize",
      utilities::make_optional_argument("NUM", "0"),
      "set the size of Sylvan program stack in gigabytes (0=default stack size). "
      "This is the main stack for all calculations. If it is too small a bus error occurs. ");
    desc.add_option("memory-limit",
      utilities::make_optional_argument("NUM", "3"),
      "Sylvan memory limit in gigabytes (default 3)",
      'm');

    desc.add_option("cached", "use transition group caching to speed up state space exploration");
    desc.add_option("chaining",
      "reduce the amount of breadth-first iterations by applying the transition groups consecutively");
    desc.add_option("groups",
      utilities::make_optional_argument("GROUPS", "none"),
      "'none' (default) no summand groups\n"
      "'used' summands with the same variables are joined\n"
      "'simple' summands with the same read/write variables are joined\n"
      "a user defined list of summand groups separated by semicolons, e.g. '0; 1 3 4; 2 5'");
    desc.add_option("reorder",
      utilities::make_optional_argument("ORDER", "none"),
      "'none' (default) no variable reordering\n"
      "'random' variables are put in a random order\n"
      "'weighted' variables are put in an order defined by their connectivity weight\n"
      "'a user defined permutation e.g. '1 3 2 0 4'");
    desc.add_option("info", "print read/write information of the summands");
    desc.add_option("max-iterations",
      utilities::make_optional_argument("NUM", "0"),
      "limit number of breadth-first iterations to NUM");
    desc.add_option("print-exact",
      "prints the sizes of LDDs exactly when within the representable range, and in scientific notation otherwise");
    desc.add_option("print-nodesize",
      "print the number of LDD nodes in addition to the number of elements represented as 'elements[nodes]'");
    desc.add_option("saturation",
      "reduce the amount of breadth-first iterations by applying the transition groups until fixed point");
    desc.add_option("recursive-saturation",
      "explore with recursive saturation, which saturates the state space from the last parameter to the first and "
      "learns the transitions of the transition groups on the fly (requires --cached)");
    desc.add_option("solve-strategy",
      utilities::make_enum_argument<int>("NUM")
        .add_value_desc(0, "No on-the-fly solving is applied", true)
        .add_value_desc(1, "Detect solitair winning cycles.")
        .add_value_desc(2, "Detect solitair winning cycles with safe attractors.")
        .add_value_desc(3, "Detect forced winning cycles.")
        .add_value_desc(4, "Detect forced winning cycles with safe attractors.")
        .add_value_desc(5, "Detect fatal attractors.")
        .add_value_desc(6, "Detect fatal attractors with safe attractors.")
        .add_value_desc(7, "Solve subgames using a Zielonka solver."),
      "Use solve strategy NUM. All strategies except 0 periodically apply on-the-fly solving, which may lead to early "
      "termination.",
      's');
    desc.add_option("split-conditions",
      "split disjunctive conditions to obtain more summands with potentially less dependencies",
      'c');
    desc.add_option("total", "make the SRF PBES total", 't');
    desc.add_option("reset", "set constant values when introducing parameters");

    desc.add_option("file",
      utilities::make_file_argument("NAME"),
      "The file containing the LPS or LTS that was used to "
      "generate the PBES using lps2pbes -c. If this "
      "option is set, a counter example or witness for the "
      "encoded property will be generated. The "
      "extension of the file should be .lps in case of an LPS "
      "file, in all other cases it is assumed to "
      "be an LTS.",
      'f');
    desc.add_option("evidence-file",
      utilities::make_file_argument("NAME"),
      "The file to which the evidence is written. If not set, a "
      "default name will be chosen.");

    desc.add_hidden_option("structure-graph-out",
      utilities::make_file_argument("NAME"),
      "Write the strategy-guided structure graph to NAME in binary format. Forces the second instantiation "
      "even when the PBES has no counter example information.");

    desc.add_option("strategy-representation",
      utilities::make_enum_argument<strategy_representation>("REPR")
        .add_value_desc(strategy_representation::relation,
          "a relation of (vertex, successor) pairs, the union of the products of the layers; for testing")
        .add_value_desc(strategy_representation::layers,
          "a list of layers (S, T) with disjoint sets S: a vertex in S may move to a successor in T",
          true),
      "Represent the strategies that are computed for counter examples, evidence and --check-strategy as REPR. "
      "With layers, --check-strategy checks that the sets S are disjoint and converts the strategy into a "
      "relation.");
    desc.add_hidden_option("aggressive", "apply on-the-fly solving after every iteration to detect bugs");
    desc.add_hidden_option("check-strategy", "do a sanity check on the computed strategy", 'y');
    desc.add_hidden_option("no-remove-unused-rewrite-rules", "do not remove unused rewrite rules. ", 'u');
    desc.add_hidden_option("no-one-point-rule-rewrite", "do not apply the one point rule rewriter");
    desc.add_hidden_option("no-discard", "do not discard any parameters");
    desc.add_hidden_option("no-read", "do not discard only-read parameters");
    desc.add_hidden_option("no-write", "do not discard only-write parameters");
    desc.add_hidden_option("no-relprod", "use an inefficient alternative version of relprod (for debugging)");
    desc.add_hidden_option("reach", "explore with the REACH operation (in parallel) and on-the-fly learning (needs --cached)");
    desc.add_hidden_option("initial-ratio",
      utilities::make_optional_argument("NUM", "16"),
      "power-of-two ratio of initial and maximum table size (default 16)");
    desc.add_hidden_option("table-ratio",
      utilities::make_optional_argument("NUM", "16"),
      "power-of-two ratio of node table and cache table (default 1)");
    desc.add_hidden_option("srf",
      utilities::make_optional_argument("FILE", ""),
      "save the preprocessed PBES in SRF format");
    desc.add_hidden_option("dot",
      utilities::make_optional_argument("FILE", ""),
      "print the LDD of the parity game in dot format");
    desc.add_hidden_option("split-conditions-unsafe",
      utilities::make_optional_argument("NUM", "0"),
      "split conditions to obtain more summands (and equations) with potentially less dependencies\n"
      "0 (default) no splitting performed.\n"
      "1 only split disjunctive conditions, same as --split-conditions.\n"
      "2 also split conjunctive conditions into multiple equations which weakens guards and introduces more reachable "
      "BES equations. Note that splitting conditions can lead to expressions that cannot be rewritten if the equations "
      "are not sufficiently complete.\n"
      "3 alternative split for conjunctive conditions where even more states can become reachable.");
    desc.add_hidden_option("naive-counter-example-instantiation",
      "run the naive instantiation algorithm for pbes with counter example information");
    desc.add_hidden_option("no-determinize-strategy",
      "do not restrict the strategy to a single successor per vertex during the second "
      "instantiation. Keeping one successor is sound because every edge that the symbolic solver "
      "records stays within the winning region, so each of them is a winning move; "
      "this option explores considerably more vertices and is meant for debugging a failure of "
      "that invariant.");
  }

  void parse_options(const utilities::command_line_parser& parser) override
  {
    super::parse_options(parser);
    options.aggressive = parser.has_option("aggressive");
    options.cached = parser.has_option("cached");
    options.chaining = parser.has_option("chaining");
    options.check_strategy = parser.has_option("check-strategy");
    options.one_point_rule_rewrite = !parser.has_option("no-one-point-rule-rewrite");
    options.print_exact = parser.has_option("print-exact");
    options.print_nodesize = parser.has_option("print-nodesize");
    options.remove_unused_rewrite_rules = !parser.has_option("no-remove-unused-rewrite-rules");
    options.replace_constants_by_variables = false; // This option doesn't work in the current implementation
    options.saturation = parser.has_option("saturation");
    options.no_discard = parser.has_option("no-discard");
    options.no_discard_read = parser.has_option("no-read");
    options.no_discard_write = parser.has_option("no-write");
    options.no_relprod = parser.has_option("no-relprod");
    options.recursive_saturation = parser.has_option("recursive-saturation");
    if (options.recursive_saturation && !options.cached)
    {
      throw mcrl2::runtime_error("--recursive-saturation needs --cached");
    }
    options.reach = parser.has_option("reach");
    if (options.reach && !options.cached)
    {
      throw mcrl2::runtime_error("--reach needs --cached");
    }
    if (options.reach && options.recursive_saturation)
    {
      throw mcrl2::runtime_error("--reach cannot be combined with --recursive-saturation");
    }
    options.info = parser.has_option("info");
    options.summand_groups = parser.option_argument("groups");
    options.variable_order = parser.option_argument("reorder");
    options.make_total = parser.has_option("total");
    options.reset_parameters = parser.has_option("reset");
    options.naive_counter_example_instantiation = parser.has_option("naive-counter-example-instantiation");
    options.determinize_strategy = !parser.has_option("no-determinize-strategy");
    options.strategy_repr = parser.option_argument_as<strategy_representation>("strategy-representation");
    if (!options.make_total)
    {
      options.detect_deadlocks = true; // This is a required setting if the pbes is not total.
    }
    options.srf = parser.option_argument("srf");
    options.rewrite_strategy = rewrite_strategy();
    options.dot_file = parser.option_argument("dot");
    options.max_workers = number_of_threads();
    if (parser.has_option("lace-dqsize"))
    {
      lace_dqsize = parser.option_argument_as<int>("lace-dqsize");
    }
    if (parser.has_option("lace-stacksize"))
    {
      lace_stacksize = parser.option_argument_as<int>("lace-stacksize");
    }
    if (parser.has_option("memory-limit"))
    {
      memory_limit = parser.option_argument_as<std::size_t>("memory-limit");
    }
    if (parser.has_option("initial-ratio"))
    {
      initial_ratio = parser.option_argument_as<std::size_t>("initial-ratio");
      if (!utilities::is_power_of_two(initial_ratio))
      {
        throw mcrl2::runtime_error("The initial-ratio should be a power of two.");
      }
    }
    if (parser.has_option("table-ratio"))
    {
      table_ratio = parser.option_argument_as<std::size_t>("table-ratio");
      if (!utilities::is_power_of_two(table_ratio))
      {
        throw mcrl2::runtime_error("The table-ratio should be a power of two.");
      }
    }

    if (parser.has_option("split-conditions"))
    {
      options.split_conditions = 1;
    }

    if (parser.has_option("split-conditions-unsafe"))
    {
      options.split_conditions = parser.option_argument_as<std::size_t>("split-conditions-unsafe");
    }

    options.solve_strategy = parser.option_argument_as<int>("solve-strategy");
    if (options.solve_strategy > 7)
    {
      throw mcrl2::runtime_error("Invalid strategy " + std::to_string(options.solve_strategy));
    }

    if (parser.has_option("max-iterations"))
    {
      options.max_iterations = parser.option_argument_as<std::size_t>("max-iterations");
    }

    if (parser.has_option("file"))
    {
      std::string filename = parser.option_argument("file");
      if (mcrl2::utilities::file_extension(filename) == "lps")
      {
        lpsfile = filename;
      }
      else
      {
        ltsfile = filename;
      }
    }

    if (parser.has_option("evidence-file"))
    {
      if (!parser.has_option("file"))
      {
        throw mcrl2::runtime_error("Option --evidence-file cannot be used without option --file");
      }
      evidence_file = parser.option_argument("evidence-file");
    }

    if (parser.has_option("structure-graph-out"))
    {
      structure_graph_file = parser.option_argument("structure-graph-out");
    }

    if (options.check_strategy)
    {
      if (options.summand_groups.compare("none") != 0)
      {
        throw mcrl2::runtime_error("Cannot check strategy for merged summand groups");
      }
      options.compute_strategy = true;
    }
  }

public:
  pbessolvesymbolic_tool()
    : super("pbessolvesymbolic",
        "Wieger Wesselink",
        "Solves a PBES using symbolic data structures",
        "Solves PBES from INFILE. "
        "If INFILE is not present, stdin is used. "
        "The PBES is first instantiated into a parity game, "
        "which is then solved using Zielonka's algorithm. ")
  {}

  bool run() override
  {
    lace_set_stacksize(lace_stacksize * 1024 * 1024 * 1024);
    lace_start(number_of_threads(), lace_dqsize);
    sylvan::sylvan_set_limits(memory_limit * 1024 * 1024 * 1024,
      static_cast<int>(std::log2(table_ratio)),
      static_cast<int>(std::log2(initial_ratio)));
    sylvan::sylvan_init_package();
    sylvan::sylvan_init_ldd();
    sylvan::ldds::initialise();

    auto args = arguments{.options = options,
      .input_filename = input_filename(),
      .output_filename = output_filename(),
      .evidence_filename = evidence_file,
      .structure_graph_filename = structure_graph_file,
      .lpsfile = lpsfile,
      .ltsfile = ltsfile,
      .timer = timer()};
    bool result = pbessolvesymbolic_task(&args);

    sylvan::sylvan_quit();
    lace_stop();
    return result;
  }
};

/// The parity game of the vertices V that reach has seen.
template<typename PbesReachAlgorithm>
pbes_system::symbolic_parity_game
seen_game(PbesReachAlgorithm& reach, const sylvan::ldds::ldd& V, const symbolic_reachability_options& options)
{
  return pbes_system::symbolic_parity_game(reach.pbes(),
    reach.summand_groups(),
    reach.data_index(),
    reach.propvar_level(),
    V,
    options.no_relprod,
    options.chaining,
    options.compute_strategy,
    options.strategy_repr);
}

/// Solves the parity game G of the vertices V that reach has seen. When exploration was incomplete, only the explored
/// part is solved and the initial vertex may remain undecided.
/// \returns Whether player 0 wins the initial vertex, if decided, and the solution.
template<typename PbesReachAlgorithm>
std::pair<std::optional<bool>, symbolic_solution_t> solve_seen_game(PbesReachAlgorithm& reach,
  pbes_system::symbolic_parity_game& G,
  const sylvan::ldds::ldd& V,
  const symbolic_reachability_options& options,
  mcrl2::utilities::execution_timer& timer,
  const std::string& timer_label)
{
  using namespace sylvan::ldds;

  G.print_information();
  pbes_system::symbolic_pbessolve_algorithm solver(G, options.check_strategy);

  timer.start(timer_label);
  std::optional<bool> result;
  symbolic_solution_t solution(options.compute_strategy, options.strategy_repr);
  if (reach.I() == empty_set())
  {
    std::tie(result, solution) = solver.solve(reach.initial_state(), V, reach.deadlocks(), reach.partial_solution());
  }
  else
  {
    solution = solver.partial_solve(reach.initial_state(), V, reach.I(), reach.deadlocks(), reach.partial_solution());
    if (includes(solution.winning[0], reach.initial_state()))
    {
      result = true;
    }
    else if (includes(solution.winning[1], reach.initial_state()))
    {
      result = false;
    }
  }
  timer.finish(timer_label);
  return {result, solution};
}

inline void print_undecided()
{
  std::cout << "Exploration was limited to max-iterations, and the partially explored parity game does not "
               "contain enough information to compute the solution."
            << std::endl;
}

template<typename PbesReachAlgorithm, typename PbesInstAlgorithm>
void solve(pbes_system::pbes pbesspec,
  symbolic_reachability_options& options_,
  const std::string& input_filename,
  const std::string& evidence_filename,
  const std::string& structure_graph_filename,
  const std::string& lpsfile,
  const std::string& ltsfile,
  mcrl2::utilities::execution_timer& timer)
{
  using namespace sylvan::ldds;

  bool has_counter_example = mcrl2::pbes_system::detail::has_counter_example_information(pbesspec);

  // A structure graph requires the strategy and the second instantiation.
  const bool emit_structure_graph = !structure_graph_filename.empty();
  // Only evidence and a structure graph need the strategies and the second instantiation.
  const bool second_instantiation
    = (!lpsfile.empty() || !ltsfile.empty() || emit_structure_graph) && !options_.naive_counter_example_instantiation;
  if (second_instantiation && (options_.solve_strategy == 5 || options_.solve_strategy == 6))
  {
    // TODO: Cannot use the partial solvers.
    mCRL2log(mcrl2::log::log_level_t::warning)
      << "Warning: Cannot use partial solving using fatal attractor solving (solve strategies 5 and 6) when evidence "
         "or a structure graph is requested, using solving strategy 0 instead."
      << std::endl;
    options_.solve_strategy = 0;
  }

  if (has_counter_example)
  {
    if (lpsfile.empty() && ltsfile.empty())
    {
      mCRL2log(log::log_level_t::warning)
        << "Warning: the PBES has counter example information, but no witness will be generated due to lack of --file"
        << std::endl;
    }
  }
  else if (!lpsfile.empty() || !ltsfile.empty())
  {
    mCRL2log(log::log_level_t::warning) << "Warning: the PBES has no counter example information. Did you "
                              "use the"
                              " --counter-example option when generating the PBES?"
                           << std::endl;
  }

  // This has to be done consistently with the LPS for the counter examples.
  data::mutable_map_substitution<> sigma = pbes_system::detail::instantiate_global_variables(pbesspec);
  pbes_system::detail::replace_global_variables(pbesspec, sigma);
  pbes_system::srf_pbes srf_pbes;
  if (has_counter_example)
  {
    pbes_system::srf_pbes_with_ce pre_srf_pbes = preprocess<true>(pbesspec, options_);

    mCRL2log(log::log_level_t::trace) << "============== Pre-SRF PBES ==============" << std::endl;
    mCRL2log(log::log_level_t::trace) << pre_srf_pbes.to_pbes() << std::endl;

    srf_pbes = pre_srf2srfpbes(pre_srf_pbes);
    pbesspec = pre_srf_pbes.to_pbes();
  }
  else
  {
    srf_pbes = preprocess<false>(pbesspec, options_);

    mCRL2log(log::log_level_t::trace) << "============== SRF PBES ==============" << std::endl;
    mCRL2log(log::log_level_t::trace) << srf_pbes.to_pbes() << std::endl;

    pbesspec = srf_pbes.to_pbes();
  }

  if (options_.info)
  {
    PbesReachAlgorithm reach(srf_pbes, options_);
    std::cout << symbolic::print_read_write_patterns(reach.read_write_group_patterns());
  }
  else
  {
    // Without evidence or a structure graph, solve directly: counter example information does not change the solution.
    // With a file but without counter example information, the two pass instantiation is useless, but at least the file
    // will be written.
    if (!second_instantiation)
    {
      PbesReachAlgorithm reach(srf_pbes, options_);
      mCRL2log(log::log_level_t::debug) << pbes_system::detail::print_pbes_info(reach.pbes()) << std::endl;

      timer.start("instantiation");
      reach.run();
      timer.finish("instantiation");

      // V contains the explored vertices reach.V() and the unexplored vertices reach.I().
      ldd V = union_(reach.V(), reach.I());
      if (!options_.dot_file.empty())
      {
        print_dot(options_.dot_file, V);
      }

      if (reach.solution_found())
      {
        std::cout << (includes(reach.partial_solution().winning[0], (reach.initial_state())) ? "true" : "false")
                  << std::endl;
      }
      else
      {
        mCRL2log(log::log_level_t::debug) << pbes_system::detail::print_pbes_info(reach.pbes()) << std::endl;
        pbes_system::symbolic_parity_game G = seen_game(reach, V, options_);
        std::optional<bool> result = solve_seen_game(reach, G, V, options_, timer, "solving").first;
        if (result)
        {
          std::cout << (*result ? "true" : "false") << std::endl;
        }
        else
        {
          print_undecided();
        }
      }
    }
    else
    {
      // We are generating a counterexample, so the strategy must be computed, irregardless of
      // whether we check the strategy afterwards.
      options_.compute_strategy = true;

      PbesReachAlgorithm reach(srf_pbes, options_);

      timer.start("first-instantiation");
      reach.run();
      timer.finish("first-instantiation");

      // V contains the explored vertices reach.V() and the unexplored vertices reach.I().
      ldd V = union_(reach.V(), reach.I());

      if (!options_.dot_file.empty())
      {
        print_dot(options_.dot_file, V);
      }

      pbes_system::symbolic_parity_game G = seen_game(reach, V, options_);
      std::pair<std::optional<bool>, symbolic_solution_t> solved
        = solve_seen_game(reach, G, V, options_, timer, "first-solving");
      const symbolic_solution_t& solution = solved.second;

      if (!solved.first)
      {
        print_undecided();
      }
      else
      {
        const bool result = *solved.first;
        mCRL2log(log::log_level_t::verbose) << (result ? "true" : "false") << std::endl;

        // Based on the result remove the unnecessary equations related to counter example information.
        mCRL2log(log::log_level_t::verbose) << "Removing unnecessary counter example information for other player." << std::endl;
        pbes_system::pbes pbesspec_simplified
          = mcrl2::pbes_system::detail::remove_counterexample_info(pbesspec, !result, result);
        mCRL2log(log::log_level_t::trace) << pbesspec_simplified << std::endl;

        structure_graph SG;

        // Set some options for the second instantiation.
        pbessolve_options pbessolve_options;
        // All optimizations disabled for the second run. They are not needed due to the
        // availability of a winning strategy
        pbessolve_options.rewrite_strategy = options_.rewrite_strategy;
        pbessolve_options.remove_unused_rewrite_rules = options_.remove_unused_rewrite_rules;
        pbessolve_options.check_strategy = options_.check_strategy;
        pbessolve_options.number_of_threads
          = 1; // If we spawn multiple threads here, the threads of Sylvan and the explicit exploration will interfere

        // At this point compute_strategy=true, so the strategy of the winner must have been computed.
        const std::optional<symbolic_strategy>& computed = solution.strategy[result ? 0 : 1];
        if (!computed)
        {
          throw mcrl2::runtime_error("Expected the strategy of the winner to be computed, but it was not.");
        }
        const symbolic_strategy& winning_strategy = *computed;
        mCRL2log(log::log_level_t::verbose) << "Strategy of the winner: "
                                            << (options_.strategy_repr == strategy_representation::layers
                                                   ? std::to_string(winning_strategy.layers().size()) + " layers with "
                                                   : std::string("a relation with "))
                                            << winning_strategy.nodecount() << " LDD nodes" << std::endl;

        PbesInstAlgorithm second_instantiate(SG,
          pbessolve_options,
          pbesspec_simplified,
          !result,
          reach.propvar_map(),
          reach.data_index(),
          reach.variable_order(),
          G.players(V)[result ? 0 : 1],
          winning_strategy,
          options_.determinize_strategy,
          reach.rewriter());

        // Perform the second instantiation given the proof graph.
        timer.start("second-instantiation");
        second_instantiate.run();
        timer.finish("second-instantiation");

        mCRL2log(log::log_level_t::verbose) << "Number of vertices in the structure graph: " << SG.all_vertices().size()
                               << std::endl;
        [[maybe_unused]]
        bool final_result = pbes_system::detail::run_solve(pbesspec,
          sigma,
          SG,
          second_instantiate.equation_index(),
          pbessolve_options,
          input_filename,
          lpsfile,
          ltsfile,
          evidence_filename,
          timer);
        if (result != final_result)
        {
          throw mcrl2::runtime_error("The result of the first and second instantiations do not match, this is a bug in "
                                     "the tool! Please report it.");
        }

        if (emit_structure_graph)
        {
          timer.start("save-structure-graph");
          pbes_system::save_structure_graph(SG, structure_graph_filename);
          timer.finish("save-structure-graph");
          mCRL2log(log::log_level_t::verbose) << "Saved structure graph in " << structure_graph_filename << std::endl;
        }
      }
    }
  }
}

TASK_IMPL_1(bool, pbessolvesymbolic_task, arguments*, args) // NOLINT(cppcoreguidelines-pro-type-cstyle-cast)
{
  // Exceptions thrown here do not reliably unwind through the Lace task scheduler back to
  // execute()'s try/catch, so they must be caught locally to avoid an uncaught-exception abort.
  try
  {
    mCRL2log(log::log_level_t::verbose) << args->options << std::endl;

    pbes_system::pbes pbesspec = pbes_system::detail::load_pbes(args->input_filename);

    if (pbesspec.initial_state().empty())
    {
      throw mcrl2::runtime_error("PBESses without parameters are not supported");
    }
    else
    {
      if (args->options.solve_strategy == 0)
      {
        solve<pbesreach_algorithm, pbesinst_symbolic_counter_example_structure_graph_algorithm>(pbesspec,
          args->options,
          args->input_filename,
          args->evidence_filename,
          args->structure_graph_filename,
          args->lpsfile,
          args->ltsfile,
          args->timer);
      }
      else
      {
        solve<pbesreach_algorithm_partial, pbesinst_symbolic_counter_example_structure_graph_algorithm>(pbesspec,
          args->options,
          args->input_filename,
          args->evidence_filename,
          args->structure_graph_filename,
          args->lpsfile,
          args->ltsfile,
          args->timer);
      }
    }
  }
  catch (std::exception& e)
  {
    mCRL2log(log::log_level_t::error) << e.what() << std::endl;
    return false;
  }

  return true;
}

int main(int argc, char* argv[])
{
  return pbessolvesymbolic_tool().execute(argc, argv);
}

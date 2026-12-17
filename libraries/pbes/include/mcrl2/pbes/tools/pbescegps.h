// Author(s): Jore Booy
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file mcrl2/pbes/tools/pbescegps.h
/// \brief This file provides a tool that can simplify PBESs by
///        substituting PBES equations for variables in the rhs,
///        simplifying the result, and keeping it when it can
///        eliminate PBES variables.

#ifndef MCRL2_PBES_TOOLS_PBESCEGPS_H
#define MCRL2_PBES_TOOLS_PBESCEGPS_H

#include "mcrl2/atermpp/aterm.h"
#include "mcrl2/core/detail/print_utility.h"
#include "mcrl2/core/identifier_string.h"
#include "mcrl2/data/data_expression.h"
#include "mcrl2/data/rewrite_strategy.h"
#include "mcrl2/data/rewriter.h"
#include "mcrl2/data/selection.h"
#include "mcrl2/data/standard_utility.h"
#include "mcrl2/data/variable.h"
#include "mcrl2/pbes/algorithms.h"
#include "mcrl2/pbes/constelm.h"
#include "mcrl2/pbes/detail/count_free_variables.h"
#include "mcrl2/pbes/detail/find_free_variables.h"
#include "mcrl2/pbes/detail/guard_traverser.h"
#include "mcrl2/pbes/detail/instantiate_global_variables.h"
#include "mcrl2/pbes/detail/pbes_io.h"
#include "mcrl2/pbes/detail/pbescegps_refine_strategies.h"
#include "mcrl2/pbes/detail/pbescegps_utilities.h"
#include "mcrl2/pbes/detail/stategraph_local_algorithm.h"
#include "mcrl2/pbes/detail/stategraph_local_reset_variables.h"
#include "mcrl2/pbes/detail/stategraph_pbes.h"
#include "mcrl2/pbes/find.h"
#include "mcrl2/pbes/io.h"
#include "mcrl2/pbes/parelm.h"
#include "mcrl2/pbes/pbes_equation.h"
#include "mcrl2/pbes/pbes_expression.h"
#include "mcrl2/pbes/pbesinst_structure_graph.h"
#include "mcrl2/pbes/pbesinst_structure_graph2.h"
#include "mcrl2/pbes/propositional_variable.h"
#include "mcrl2/pbes/rewrite.h"
#include "mcrl2/pbes/rewriters/dataspec_prune_rewriter.h"
#include <algorithm>
#include <chrono>
#include <deque>
#include <iterator>
#include <ostream>
#ifdef MCRL2_ENABLE_SYLVAN
#include "mcrl2/pbes/detail/lazy_symbolic_refinement_graph.h"
#include "mcrl2/pbes/pbesreach.h"
#include "mcrl2/pbes/tools/pbessolvesymbolic_options.h"
#include "mcrl2/pbes/tools/pbesstategraph_options.h"
#endif
#include "mcrl2/pbes/pbessolve_options.h"
#include "mcrl2/pbes/rewriters/abstraction_rewriter.h"
#include "mcrl2/pbes/solve_structure_graph.h"
#include "mcrl2/pbes/srf_pbes.h"
#include "mcrl2/pbes/structure_graph_io.h"
#include "mcrl2/utilities/boost_process.h"
#include "mcrl2/utilities/exception.h"
#include "mcrl2/utilities/execution_timer.h"
#include "mcrl2/utilities/logger.h"
#include "mcrl2/utilities/stopwatch.h"
#include <atomic>
#include <boost/asio.hpp>
#include <boost/asio/buffer.hpp>
#include <boost/asio/read_until.hpp>
#include <boost/container/flat_map.hpp>
#include <boost/filesystem.hpp>
#include <chrono>
#include <cstddef>
#include <filesystem>
#include <functional>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <ranges>
#include <set>
#include <sstream>
#include <vector>

namespace mcrl2::pbes_system
{

// Unique temporary path for the child process to write the structure graph to.
inline std::string structure_graph_temp_path()
{
  static std::atomic<std::size_t> counter{0};
  const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
  return (std::filesystem::temp_directory_path()
          / ("pbescegps_" + std::to_string(stamp) + "_" + std::to_string(++counter) + ".sgraph"))
    .string();
}

// Controls whether solve() writes its YAML timing block to std::cerr. The CEGPS
// refinement loop reports single-line timings instead and switches the block off;
// direct callers such as pbesfindabs keep the default.
enum class solve_timing
{
  report,
  suppress
};

// Measurements of a single under- or over-approximation solve.
struct approximation_timing
{
  bool cached = false;
  double seconds = 0.0;
};

// Single-line timing messages of the CEGPS refinement loop. These are kept as free
// functions so that their exact text can be unit-tested.
inline std::string format_approximation_timing(const std::string& phase, double seconds, bool cached = false)
{
  std::ostringstream out;
  out << phase << " took " << std::fixed << std::setprecision(3) << seconds << "s";
  if (cached)
    out << " (cached)";
  return out.str();
}

inline std::string format_round_timing(std::size_t round, double seconds)
{
  std::ostringstream out;
  out << "round " << round << " took " << std::fixed << std::setprecision(3) << seconds << "s";
  return out.str();
}

// Shared rewriter; with pruning enabled only the equations reachable from the
// PBES are compiled. Global variables compensate for symbols that instantiating
// free variables may introduce.
inline data::rewriter construct_cegps_rewriter(const data::data_specification& data,
  data::rewrite_strategy strategy,
  const std::set<data::function_symbol>& function_symbols,
  const std::set<data::variable>& global_variables,
  bool remove_unused_rewrite_rules)
{
  if (!remove_unused_rewrite_rules)
  {
    return data::rewriter(data, strategy);
  }
  return data::rewriter(data,
    data::used_data_equation_selector(data, function_symbols, global_variables, false),
    strategy);
}

#ifdef MCRL2_ENABLE_SYLVAN
// Maps the tool options, including --solve-symbolic-args, onto the in-process symbolic
// reachability options.
inline symbolic_reachability_options lazy_symbolic_reachability_options(const pbescegps_options& options)
{
  const pbessolvesymbolic_settings settings
    = parse_solve_symbolic_args(options.solve_symbolic_args, options.rewrite_strategy);
  symbolic_reachability_options o = settings.reach;
  o.compute_strategy = true;
  if (o.solve_strategy == 5 || o.solve_strategy == 6)
  {
    // Fatal attractor partial solving does not provide the strategy refinement needs.
    mCRL2log(log::log_level_t::warning)
      << "Warning: Cannot use partial solving using fatal attractor solving (solve strategies 5 "
         "and 6) with --symbolic-structure-graph-lazy, using solving strategy 0 instead."
      << std::endl;
    o.solve_strategy = 0;
  }
  return o;
}

// The merged lazy rewriter data specification and the symbols it will rewrite.
struct lazy_symbolic_rewriter_setup
{
  data::data_specification data;
  std::set<data::function_symbol> function_symbols;
};

inline lazy_symbolic_rewriter_setup make_lazy_symbolic_rewriter_setup(const pbes& p,
  const pbescegps_options& options,
  const symbolic_reachability_options& reach_options)
{
  pbes symbolic_source = p;
  if (needs_ruling_relation(options))
  {
    algorithms::normalize(symbolic_source);
    symbolic_source = pbes2srf(symbolic_source, true).to_pbes();
    algorithms::normalize(symbolic_source);
  }
  srf_pbes srf = detail::make_srf_pbes(symbolic_source, reach_options);
  if (reach_options.split_conditions > 0)
  {
    srf = split_conditions(srf, reach_options.split_conditions);
  }

  // Include both the original and the transformed SRF symbols.
  std::set<data::function_symbol> function_symbols = find_function_symbols(p);
  const std::set<data::function_symbol> srf_symbols = find_function_symbols(srf.to_pbes());
  function_symbols.insert(srf_symbols.begin(), srf_symbols.end());

  return {.data = data::merge_data_specifications(srf.data(),
            construct_propositional_variable_data_specification(srf, "PropositionalVariable")),
    .function_symbols = std::move(function_symbols)};
}
#endif

struct pbescegps_iterator
{
private:
  utilities::indexed_set<data::data_expression> m_values;

  bp::child sym_process;

  // Cache for variable occurrence counts to avoid recomputing
  // Keyed by equation name instead of formula pointer for stability
  std::map<core::identifier_string, std::map<data::variable, std::size_t>> m_var_count_cache;

  // Shared data rewriter, created once from the data specification and reused throughout the tool
#ifdef MCRL2_ENABLE_SYLVAN
  std::optional<lazy_symbolic_rewriter_setup> m_lazy_rewriter_setup;
#endif
  std::optional<data::rewriter> m_datar;

  // Cache of approximation results, keyed by the ordered parameters remaining in
  // each equation after simplification (constelm/parelm) together with the
  // approximation type. Structure graph PVI arguments use this parameter order,
  // so equations with the same parameter set in a different order are distinct.
  using solution_cache_key = std::pair<std::map<core::identifier_string, std::vector<data::variable>>, bool>;
  std::map<solution_cache_key, std::pair<bool, structure_graph>> m_solution_cache;
#ifdef MCRL2_ENABLE_SYLVAN
  struct lazy_solution_cache_entry
  {
    solution_cache_key key;
    std::shared_ptr<detail::symbolic_approximation> solver;
  };
  std::optional<lazy_solution_cache_entry> m_lazy_under_cache;
  std::optional<lazy_solution_cache_entry> m_lazy_over_cache;
#endif

  // Ruling relation: m_ruling_relation.ruled_by[X][dₘ] = { dⱼ | dⱼ ≽ dₘ in equation X },
  // with the tree sizes (number of (transitively) ruled parameters) per equation cached in
  // m_ruling_relation.tree_size. Computed once from the PBES, reused across all iterations.
  // dⱼ ≽ dₘ means: dⱼ appears in the guard of a transition that changes dₘ.
  ruling_relation_type m_ruling_relation;


public:
  // Read-only access to the computed ruling relation (used by tests).
  const ruling_relation_type& ruling_relation() const
  {
    return m_ruling_relation;
  }

  // Initializes the shared machinery (data rewriter) so that the abstraction and
  // solving methods of this class can be used without running the full CEGPS
  // refinement loop (see run_cegps_algorithm).
  void initialize(const pbes& p, const pbescegps_options& options)
  {
    m_datar.emplace(construct_cegps_rewriter(p.data(),
      options.rewrite_strategy,
      find_function_symbols(p),
      p.global_variables(),
      options.remove_unused_rewrite_rules));
  }

  // Initializes with an existing data rewriter, so it need not be rebuilt.
  void initialize(const data::rewriter& rewriter)
  {
    m_datar.emplace(rewriter);
  }

  // Access to the data rewriter, e.g. to clone it for worker threads.
  data::rewriter& data_rewriter()
  {
    return *m_datar;
  }

  std::pair<bool, structure_graph> solve(const pbes& p,
    pbescegps_options options,
    solve_timing timing = solve_timing::report)
  {
    pbes p_copy(p);
    utilities::execution_timer timer;
    std::optional<mcrl2::log::scoped_reporting_level> reporting_level_scope;
    if (mcrl2::log::logger::get_reporting_level() > mcrl2::log::log_level_t::verbose)
    {
      reporting_level_scope.emplace(mcrl2::log::log_level_t::verbose);
    }
    structure_graph m_solved_graph;

    bool result = false;
    timer.start("solving approximation");
    if (options.solve_symbolic)
    {
      // Ask the symbolic solver for the structure graph used by refinement.
      const std::string structure_graph_path = structure_graph_temp_path();
      try
      {
        bp::ipstream output_sym_stream;
        bp::opstream input_sym_stream;
        const std::string command
          = "pbessolvesymbolic - " + options.solve_symbolic_args + " --structure-graph-out=" + structure_graph_path;
        mCRL2log(log::log_level_t::debug) << "Solving symbolic with command: " << command << std::endl;
        sym_process = bp::child(command, bp::std_in<input_sym_stream, bp::std_out> output_sym_stream);

        std::ostringstream buffer(std::ios::binary);
        atermpp::binary_aterm_ostream(buffer) << p_copy;

        const std::string& data = buffer.str();
        input_sym_stream.write(data.data(), data.size());

        input_sym_stream.flush();

        std::vector<std::string> outline;
        std::string line;
        while (std::getline(output_sym_stream, line))
        {
          mCRL2log(log::log_level_t::debug) << "[symbolic]: " << line << std::endl;
          outline.push_back(line);
        }
        sym_process.wait();

        if (outline.empty() || (outline.back() != "true" && outline.back() != "false"))
        {
          throw mcrl2::runtime_error(
            "symbolic solver produced invalid output: " + (outline.empty() ? std::string("<empty>") : outline.back()));
        }
        mCRL2log(log::log_level_t::verbose) << "Result: " << outline.back() << std::endl;

        result = outline.back() == "true";

        if (std::filesystem::exists(structure_graph_path))
        {
          m_solved_graph = load_structure_graph(structure_graph_path);
          mCRL2log(log::log_level_t::verbose)
            << "Loaded symbolic structure graph with " << m_solved_graph.extent() << " vertices" << std::endl;
          mCRL2log(log::log_level_t::debug) << "Symbolic structure graph:" << std::endl << m_solved_graph << std::endl;
        }
        else
        {
          mCRL2log(log::log_level_t::warning)
            << "The symbolic solver did not produce a structure graph; refinement will fall back "
               "to random selection."
            << std::endl;
        }
        std::filesystem::remove(structure_graph_path);
      }
      catch (const std::exception& e)
      {
        sym_process.wait();
        std::filesystem::remove(structure_graph_path);
        throw mcrl2::runtime_error("symbolic solver failed: " + std::string(e.what()));
      }
    }
    else
    {
      pbessolve_options options2;
      options2.rewrite_strategy = options.rewrite_strategy;
      options2.replace_constants_by_variables = true;
      options2.remove_unused_rewrite_rules = true;
      options2.optimization = options.optimization;
      options2.number_of_threads = options.number_of_threads;

      m_solved_graph = structure_graph();
      if (options.optimization <= partial_solve_strategy::remove_self_loops)
      {
        pbesinst_structure_graph_algorithm algorithm(options2, p_copy, m_solved_graph, m_datar);
        algorithm.run();
      }
      else
      {
        pbesinst_structure_graph_algorithm2 algorithm(options2, p_copy, m_solved_graph, m_datar);
        algorithm.run();
      }

      // Solve the structure graph
      result = solve_structure_graph(m_solved_graph);
      mCRL2log(log::log_level_t::verbose) << "Structure graph solver returned " << (result ? "TRUE" : "FALSE") << " ("
                                          << m_solved_graph.extent() << " vertices)" << std::endl;
    }
    timer.finish("solving approximation");
    if (timing == solve_timing::report && mcrl2::log::mCRL2logEnabled(log::log_level_t::verbose))
    {
      timer.report();
    }
    reporting_level_scope.reset();
    return {result, m_solved_graph};
  }

  // Solves the underapproximated PBES using structure graph solving
  std::pair<bool, structure_graph> solve_approximation(const pbes& p,
    pbescegps_options options,
    const bool& is_overapproximation,
    solve_timing timing = solve_timing::report)
  {
    data::mutable_map_substitution<> sigma;
    pbes p_copy(p);
    sigma = pbes_system::detail::instantiate_global_variables(p_copy);
    pbes_system::detail::replace_global_variables(p_copy, sigma);

    try
    {
      mCRL2log(log::log_level_t::verbose)
        << "Solving " << (is_overapproximation ? "over" : "under") << "approximated PBES" << std::endl;
      return solve(p_copy, options, timing);
    }
    catch (const std::exception& e)
    {
      throw mcrl2::runtime_error("Exception during structure graph solving: " + std::string(e.what()));
    }
  }

  // Computes, for each equation of the simplified PBES, the ordered parameters
  // that remain after simplification (constelm/parelm). These determine the
  // effective abstraction state and the argument order of structure graph PVIs.
  std::map<core::identifier_string, std::vector<data::variable>> compute_remaining_parameters(const pbes& simplified)
  {
    std::map<core::identifier_string, std::vector<data::variable>> remaining_parameters;
    for (const pbes_equation& eq: simplified.equations())
    {
      remaining_parameters[eq.variable().name()] = as_vector(eq.variable().parameters());
    }
    return remaining_parameters;
  }

  // Solves an under- or over-approximation of the PBES, reusing a previously cached
  // result and structure graph when the same set of equation parameters remains
  // after simplification.
  std::pair<bool, approximation_timing> solve_approximation_cached(const pbes& p,
    abstract_param_state& state,
    bool is_overapproximation,
    const pbescegps_options& options,
    structure_graph& graph,
    solve_timing timing = solve_timing::report)
  {
    stopwatch timer;
    pbes p_approx = apply_abstraction_to_pbes(p, state, is_overapproximation, options);

    std::map<core::identifier_string, std::vector<data::variable>> remaining_parameters
      = compute_remaining_parameters(p_approx);

    auto key = std::make_pair(remaining_parameters, is_overapproximation);
    if (options.use_solution_cache)
    {
      auto cached_entry = m_solution_cache.find(key);
      if (cached_entry != m_solution_cache.end())
      {
        mCRL2log(log::log_level_t::verbose)
          << "Using cached " << (is_overapproximation ? "over" : "under")
          << "-approximation with result: " << (cached_entry->second.first ? "TRUE" : "FALSE") << std::endl;
        mCRL2log(log::log_level_t::verbose) << "Remaining parameters:" << std::endl;
        for (const auto& [eq_name, variables]: remaining_parameters)
        {
          mCRL2log(log::log_level_t::verbose)
            << "  " << eq_name << ": " << core::detail::print_list(variables) << std::endl;
        }
        graph = cached_entry->second.second;
        return {cached_entry->second.first, approximation_timing{true, timer.seconds()}};
      }
    }

    auto [result, solved_graph] = solve_approximation(p_approx, options, is_overapproximation, timing);
    graph = solved_graph;
    if (options.use_solution_cache)
    {
      m_solution_cache[key] = {result, solved_graph};
    }
    return {result, approximation_timing{false, timer.seconds()}};
  }

#ifdef MCRL2_ENABLE_SYLVAN
  std::pair<std::shared_ptr<detail::symbolic_approximation>, approximation_timing>
  solve_approximation_lazy_cached(const pbes& p,
    abstract_param_state& state,
    bool is_overapproximation,
    const pbescegps_options& options,
    const symbolic_reachability_options& reach_options,
    const data::rewriter* shared_rewriter)
  {
    stopwatch timer;
    pbes p_approx = apply_abstraction_to_pbes(p, state, is_overapproximation, options);
    const solution_cache_key key = {compute_remaining_parameters(p_approx), is_overapproximation};
    std::optional<lazy_solution_cache_entry>& slot = is_overapproximation ? m_lazy_over_cache : m_lazy_under_cache;
    if (options.use_solution_cache && slot.has_value() && slot->key == key)
    {
      mCRL2log(log::log_level_t::verbose)
        << "Using cached " << (is_overapproximation ? "over" : "under")
        << "-approximation with result: " << (slot->solver->result() ? "TRUE" : "FALSE") << std::endl;
      mCRL2log(log::log_level_t::verbose) << "Remaining parameters:" << std::endl;
      for (const auto& [eq_name, variables]: key.first)
      {
        mCRL2log(log::log_level_t::verbose)
          << "  " << eq_name << ": " << core::detail::print_list(variables) << std::endl;
      }
      return {slot->solver, approximation_timing{true, timer.seconds()}};
    }

    auto solver = std::make_shared<detail::symbolic_approximation>(p_approx, reach_options, shared_rewriter);
    if (options.use_solution_cache)
    {
      slot = lazy_solution_cache_entry{.key = key, .solver = solver};
    }
    return {solver, approximation_timing{false, timer.seconds()}};
  }
#endif

  // Collects all parameters W = decl(E) from a PBES
  // This gathers all data variables that appear in PBES equations
  std::set<data::variable> extract_equation_parameters(const pbes& p)
  {
    std::set<data::variable> parameters;
    for (const pbes_equation& eq: p.equations())
    {
      for (const auto& param: eq.variable().parameters())
      {
        parameters.insert(atermpp::down_cast<data::variable>(param));
      }
    }
    return parameters;
  }

  // Calculate the indices of the parameters to abstract
  // Maps equation names to sets of parameter indices that should be abstracted
  std::map<core::identifier_string, std::set<std::size_t>> map_parameters_to_abstraction_indices(const pbes& p,
    const std::map<core::identifier_string, std::set<data::variable>>& abstraction_vars_per_eq)
  {
    std::map<core::identifier_string, std::set<std::size_t>> pbes_parameters_abstraction_indices;
    for (const auto& eq: p.binding_variables())
    {
      pbes_parameters_abstraction_indices[eq.name()] = std::set<std::size_t>();
      std::size_t i = 0;
      for (const auto& param: eq.parameters())
      {
        if (abstraction_vars_per_eq.at(eq.name()).contains(param))
        {
          pbes_parameters_abstraction_indices[eq.name()].insert(i);
        }
        ++i;
      }
    }
    return pbes_parameters_abstraction_indices;
  }

  // // Applies abstraction to a PBES expression
  // // Replaces data expressions depending on abstracted variables with true/false
  pbes_expression apply_abstraction(const pbes_expression& expr,
    const std::set<data::variable>& abstraction_vars,
    const std::map<core::identifier_string, std::set<std::size_t>>& pbes_parameters_abstraction_indices,
    bool is_overapproximation);

  // Applies abstraction to all equations in a PBES
  pbes apply_abstraction_to_pbes(const pbes& p,
    const abstract_param_state& state,
    bool is_overapproximation,
    const pbescegps_options& options)
  {
    pbes result = p;

    // Filter the parameters of the PBES binding variables
    std::vector<pbes_equation> new_equations;
    for (const pbes_equation& eq: result.equations())
    {
      propositional_variable bnd_var = eq.variable();
      data::variable_list filtered_params;
      for (const auto& param: bnd_var.parameters())
      {
        if (!state.W.at(bnd_var.name()).contains(param))
        {
          filtered_params.push_front(atermpp::down_cast<data::variable>(param));
        }
      }
      filtered_params = reverse(filtered_params);
      propositional_variable new_bnd_var(bnd_var.name(), filtered_params);
      pbes_equation new_eq(eq.symbol(), new_bnd_var, eq.formula());
      new_equations.push_back(new_eq);
    }
    result.equations() = new_equations;

    // Update the PBES intitial state
    std::size_t i = 0;
    data::data_expression_list filtered_args_vec;
    for (const auto& param: result.initial_state().parameters())
    {
      if (!state.I.at(result.initial_state().name()).contains(i))
      {
        filtered_args_vec.push_front(atermpp::down_cast<data::data_expression>(param));
      }
      ++i;
    }
    filtered_args_vec = reverse(filtered_args_vec);
    result.initial_state() = propositional_variable_instantiation(result.initial_state().name(), filtered_args_vec);

    // Apply abstraction to the formulae
    for (pbes_equation& eq: result.equations())
    {
      // Find abstraction set for this equation
      auto it = state.W.find(eq.variable().name());
      if (it != state.W.end())
      {
        eq.formula() = apply_abstraction(eq.formula(), it->second, state.I, is_overapproximation);
      }
    }

    // Rewrite expressions for simplification
    simplify_data_rewriter<data::rewriter> pbesr(*m_datar);
    pbes_rewrite(result, pbesr);
    std::optional<mcrl2::log::scoped_reporting_level> reporting_level_scope;
    if (mcrl2::log::logger::get_reporting_level() > mcrl2::log::log_level_t::verbose)
    {
      reporting_level_scope.emplace(mcrl2::log::log_level_t::verbose);
    }
    pbes_system::parelm(result, false);
    pbes_constelm_algorithm<data::rewriter, simplify_data_rewriter<data::rewriter>> constelm_algo(*m_datar, pbesr);
    if (!options.no_constelm)
      constelm_algo.run(result);
    pbes_rewrite(result, pbesr);
    pbes_system::parelm(result, false);
    pbes_rewrite(result, pbesr);
    if (options.stategraph)
    {
      pbesstategraph_options opts;
      detail::local_reset_variables_algorithm algo(result, opts);
      algo.run();
      result = algo.result();

      if (!options.no_constelm)
        constelm_algo.run(result);
    }
    reporting_level_scope.reset();
    mCRL2log(log::log_level_t::trace) << pp(result) << std::endl;

    return dataspec_prune_rewriter(true)(result);
  }

  // Helper: Calculate non-Control Flow Parameters (CFP) per equation
  // Populates the abstraction_state directly with W and indices
  void compute_initial_abstraction_set(const pbes& p, const bool use_init_control_flow, abstract_param_state& state)
  {
    // Initialize W with ALL parameters for each equation using add_abstracted_variable
    for (const pbes_equation& eq: p.equations())
    {
      state.I[eq.variable().name()] = std::set<std::size_t>();
      state.W[eq.variable().name()] = std::set<data::variable>();
      for (const auto& param: eq.variable().parameters())
      {
        state.add_abstracted_variable(p, eq.variable().name(), atermpp::down_cast<data::variable>(param));
      }
    }

    if (!use_init_control_flow)
    {
      return;
    }

    std::optional<mcrl2::log::scoped_reporting_level> reporting_level_scope;
    if (mcrl2::log::logger::get_reporting_level() > mcrl2::log::log_level_t::verbose)
    {
      reporting_level_scope.emplace(mcrl2::log::log_level_t::verbose);
    }

    detail::stategraph_pbes stategraph(p, *m_datar);
    pbesstategraph_options opts;
    detail::stategraph_local_algorithm algo(p, opts);

    for (detail::stategraph_equation& equation: stategraph.equations())
    {
      for (detail::predicate_variable& predvar: equation.predicate_variables())
      {
        predvar.simplify_guard();
      }
    }

    algo.run();

    // Get the GCFP vector for each equation
    const std::map<core::identifier_string, std::vector<bool>>& gcfp_map = algo.get_GCFP();
    reporting_level_scope.reset();

    for (const auto& [eq_name, cfp_vector]: gcfp_map)
    {
      // Find the corresponding equation to get parameter list
      auto eq_opt = detail::find_equation_by_name(p, eq_name);
      if (eq_opt)
      {
        const auto& params = as_vector(eq_opt->get().variable().parameters());

        // cfp_vector[i] == true means parameter i is a CFP
        // cfp_vector[i] == false means parameter i is NOT a CFP (non-CFP)
        for (std::size_t i = 0; i < cfp_vector.size() && i < params.size(); ++i)
        {
          if (cfp_vector[i]) // If IS a CFP (remove from non-CFP set)
          {
            state.remove_abstracted_variable(p, eq_name, i);
          }
        }
      }
    }
  }

  // Computes, per equation, the parameters that occur in the guards of predicate
  // variable instances that are in the scope of an infinite quantifier. These
  // parameters must not be abstracted, otherwise the structure graph may contain
  // infinitely many vertices.
  std::map<core::identifier_string, std::set<data::variable>> infinite_quantifier_guard_variables(const pbes& p)
  {
    std::map<core::identifier_string, std::set<data::variable>> result;
    for (const pbes_equation& eq: p.equations())
    {
      // Find the predicate variable instantiations that occur in the scope of an
      // infinite quantifier.
      detail::infinite_quantifier_pvi_traverser scope_traverser(p.data());
      scope_traverser.apply(eq.formula());
      if (scope_traverser.m_pvis.empty())
      {
        continue;
      }

      // Compute the guards of all predicate variable instantiations in the equation.
      detail::guard_traverser guards(*m_datar);
      guards.apply(eq.formula());

      std::set<data::variable> parameters = as_set(eq.variable().parameters());
      for (const auto& [pvi, guard]: guards.top().guards)
      {
        if (!scope_traverser.m_pvis.contains(pvi))
        {
          continue;
        }
        for (const data::variable& v: detail::find_free_variables(guard, data::variable_list(), false))
        {
          if (parameters.contains(v))
          {
            result[eq.variable().name()].insert(v);
          }
        }
      }
    }
    return result;
  }

  // Ensures that parameters occurring in the guards of predicate variable instances
  // in the scope of an infinite quantifier are not abstracted, so that the
  // structure graph does not contain infinitely many vertices.
  void instantiate_infinite_quantifier_guards(const pbes& p, abstract_param_state& state)
  {
    for (const auto& [eq_name, variables]: infinite_quantifier_guard_variables(p))
    {
      for (const data::variable& v: variables)
      {
        if (state.W[eq_name].contains(v))
        {
          mCRL2log(log::log_level_t::verbose)
            << "Not abstracting parameter " << v << " of equation " << eq_name
            << " because it occurs in the guard of a predicate variable instance in the "
               "scope of an infinite quantifier."
            << std::endl;
          state.remove_abstracted_variable(p, eq_name, v);
        }
      }
    }
  }

  // This can probably be optimized if you create a dependency graph a priori
  void make_data_closed(const pbes& p, abstract_param_state& state)
  {
    bool done = false;
    mCRL2log(log::log_level_t::debug) << "======== Closing the data ======" << std::endl;
    auto global_variables = p.global_variables();
    do
    {
      done = true;
      for (const auto& eq: p.equations())
      {
        std::set<propositional_variable_instantiation> pvis = find_propositional_variable_instantiations(eq.formula());
        for (const propositional_variable_instantiation& pvi: pvis)
        {
          std::size_t i = 0;
          mCRL2log(log::log_level_t::trace)
            << "Data-closed: eq " << eq.variable().name() << " pvi " << pvi << " has abstracted parameters at indices "
            << core::detail::print_list(state.I.at(pvi.name())) << " with "
            << core::detail::print_list(state.W.at(pvi.name())) << std::endl;
          for (const auto& pvi_param: pvi.parameters())
          {
            // Check for the terms that we want to instantiate
            if (!contains(state.I.at(pvi.name()), i))
            {
              std::set<data::variable> free_vars = find_free_variables(pvi_param);
              mCRL2log(log::log_level_t::trace) << "Data-closed: free_vars " << core::detail::print_list(free_vars)
                                                << " in \"" << pp(pvi_param) << "\" due to " << pp(pvi) << std::endl;
              for (const data::variable& v: free_vars)
              {
                if (contains(state.W[eq.variable().name()], v)
                    && std::find(global_variables.begin(), global_variables.end(), v) == global_variables.end())
                {
                  mCRL2log(log::log_level_t::debug)
                    << "Data-closed: concrete param " << pp(v)
                    << " in W=" << core::detail::print_list(state.W[eq.variable().name()]) << " of equation "
                    << pvi.name() << " due to " << pp(pvi) << std::endl;
                  // Find the parameter with the same index
                  bool found = false;
                  for (const auto& param: eq.variable().parameters())
                  {
                    if (param.name() == v.name())
                    {
                      state.remove_abstracted_variable(p, eq.variable().name(), v);
                      done = false;
                      found = true;
                      break;
                    }
                  }
                  if (!found)
                  {
                    throw mcrl2::runtime_error("Data-closed: Could not find parameter " + pp(v.name()) + " in equation "
                                               + pp(eq.variable().name()));
                  }
                  mCRL2log(log::log_level_t::debug)
                    << "Data-closed: Updated W=" << core::detail::print_list(state.W[eq.variable().name()])
                    << std::endl;
                }
              }
            }
            ++i;
          }
        }
      }
    }
    while (!done);
    mCRL2log(log::log_level_t::debug) << "======== Data closed ======" << std::endl;
    mCRL2log(log::log_level_t::debug) << "Data closed: W = " << std::endl;
    for (const auto& [eq_name, var_set]: state.W)
    {
      mCRL2log(log::log_level_t::debug) << "" << eq_name << ": " << core::detail::print_list(var_set) << std::endl;
    }
  }

  // Computes the ruling relation from the PBES structure.
  // dⱼ ≽ dₘ (dⱼ rules dₘ) iff dⱼ appears in the guard of a self-recursive
  // transition that changes dₘ. For mutual pairs (A≽B and B≽A), only the
  // direction with more transition occurrences is kept. Longer cycles are broken
  // afterwards by removing the edge ruling the most dominant node of the cycle,
  // so the final relation is a strict order (DAG).
  void compute_ruling_relation(const pbes& p, const double minimum_ruling_strength)
  {
    m_ruling_relation = pbes_system::compute_ruling_relation(p, *m_datar, minimum_ruling_strength);
  }

  // Enforces the order-ideal invariant: abstracted gate → abstracted data.
  // Contrapositive: if dₘ is concrete and dⱼ ≽ dₘ and dⱼ is abstracted,
  // then dⱼ must be made concrete too. Uses a TODO set for efficiency:
  // only parameters affected by newly-concrete parameters are checked.
  void make_rules_ideal(const pbes& p, abstract_param_state& state)
  {
    // Phase 1: find all violations — concrete parameters with abstracted rulers.
    // Each violation requires un-abstracting the ruler (making it concrete).
    std::deque<std::pair<core::identifier_string, data::variable>> todo;

    for (const auto& [eq_name, ruled_by_map]: m_ruling_relation.ruled_by)
    {
      for (const auto& [d_m, rulers]: ruled_by_map)
      {
        if (!state.W[eq_name].contains(d_m)) // dₘ is concrete
        {
          for (const auto& d_j: rulers)
          {
            if (state.W[eq_name].contains(d_j)) // dⱼ is abstracted → violation
            {
              todo.emplace_back(eq_name, d_j);
            }
          }
        }
      }
    }

    // Phase 2: cascade. When dⱼ is un-abstracted (made concrete), its own
    // rulers must also be concrete (by the order ideal applied to dⱼ as data).
    std::set<std::pair<core::identifier_string, data::variable>> seen;
    while (!todo.empty())
    {
      auto key = todo.front();
      todo.pop_front();
      if (!seen.insert(key).second)
      {
        continue;
      }

      auto& [eq_name, d_j] = key;
      if (!state.W[eq_name].contains(d_j))
      {
        continue; // already concrete
      }

      state.remove_abstracted_variable(p, eq_name, d_j);
      mCRL2log(log::log_level_t::debug) << "Rules ideal: un-abstracted " << d_j.name() << " from " << eq_name
                                        << std::endl;

      // dⱼ is now concrete — its rulers must be concrete too.
      auto it = m_ruling_relation.ruled_by.find(eq_name);
      if (it != m_ruling_relation.ruled_by.end())
      {
        auto rulers_it = it->second.find(d_j);
        if (rulers_it != it->second.end())
        {
          for (const auto& d_k: rulers_it->second) // dₖ ≽ dⱼ
          {
            if (state.W[eq_name].contains(d_k)) // dₖ is abstracted
            {
              todo.emplace_back(eq_name, d_k);
            }
          }
        }
      }
    }
  }

  void print_abstraction_summary(const abstract_param_state& state)
  {
    for (const auto& [eq_name, var_set]: state.W)
    {
      std::string param_names;
      for (const data::variable& var: var_set)
      {
        param_names += var.name();
        param_names += " ";
      }
      std::string indices;
      for (const std::size_t& i: state.I.at(eq_name))
      {
        indices += std::to_string(i);
        indices += " ";
      }
      mCRL2log(log::log_level_t::verbose) << "Abstracted parameters for " << eq_name << ": " << param_names;
      mCRL2log(log::log_level_t::debug) << " (indices: " << indices << ")" << std::endl;
      mCRL2log(log::log_level_t::verbose) << std::endl;
    }
  }

  // Removes one parameter from one equation's abstraction set
  void unabstract_one_parameter(const pbes& p,
    abstract_param_state& state,
    const pbescegps_options& options,
    const std::set<core::identifier_string>& graph_equations,
    const std::optional<core::identifier_string>& priority_equation)
  {
    mCRL2log(log::log_level_t::verbose)
      << "Refinement strategy could not select a parameter; falling back to un-abstracting one "
         "parameter."
      << std::endl;
    // Equation order is rank order, so reverse iteration visits the lowest
    // equations first. Prefer the last equation matched during edge refinement,
    // then graph equations, then the remaining equations.
    std::vector<core::identifier_string> candidate_equations;
    candidate_equations.reserve(p.equations().size());
    if (priority_equation)
    {
      candidate_equations.push_back(*priority_equation);
    }
    for (const auto& it: std::ranges::reverse_view(p.equations()))
    {
      const core::identifier_string& eq_name = it.variable().name();
      if (graph_equations.contains(eq_name) && (!priority_equation || eq_name != *priority_equation))
      {
        candidate_equations.push_back(eq_name);
      }
    }
    for (const auto& it: std::ranges::reverse_view(p.equations()))
    {
      const core::identifier_string& eq_name = it.variable().name();
      if (!graph_equations.contains(eq_name) && (!priority_equation || eq_name != *priority_equation))
      {
        candidate_equations.push_back(eq_name);
      }
    }

    bool found = false;
    for (const core::identifier_string& eq_name: candidate_equations)
    {
      auto abstraction_it = state.W.find(eq_name);
      if (abstraction_it != state.W.end() && !abstraction_it->second.empty())
      {
        auto eq_opt = detail::find_equation_by_name(p, eq_name);
        if (eq_opt)
        {
          pbes_expression eq_formula = eq_opt->get().formula();
          propositional_variable bound_variable = eq_opt->get().variable();
          // The abstracted parameters that actually occur in the formula. Parameters
          // that only occur in the arguments of a successor are carried into it rather
          // than guarding the transition, so they are excluded.
          const std::set<data::variable> formula_free_vars
            = detail::find_free_variables(eq_formula, data::variable_list(), false);
          std::set<data::variable> essential_vars;
          std::set_intersection(formula_free_vars.begin(),
            formula_free_vars.end(),
            state.W[eq_name].begin(),
            state.W[eq_name].end(),
            std::inserter(essential_vars, essential_vars.begin()));
          mCRL2log(log::log_level_t::debug) << "Essential variables: " << eq_name << ": " << essential_vars.size()
                                            << " (" << core::detail::print_list(essential_vars) << ")" << std::endl;

          if (essential_vars.empty())
          {
            const std::set<data::variable> irrelevant = state.W[eq_name];
            for (const data::variable& var: irrelevant)
            {
              mCRL2log(log::log_level_t::verbose)
                << "Un-abstracting " << var.name() << " from " << eq_name << std::endl;
              state.remove_abstracted_variable(p, eq_name, var);
            }
            found = true;
            continue;
          }

          std::optional<data::variable> selected_var;

          if (options.var_choice == var_choice_strategy::all)
          {
            for (const data::variable& var: essential_vars)
            {
              mCRL2log(log::log_level_t::verbose)
                << "Un-abstracting " << var.name() << " from " << eq_name << std::endl;
              state.remove_abstracted_variable(p, eq_name, var);
            }
            found = true;
            return;
          }
          else if (options.var_choice == var_choice_strategy::count)
          {
            selected_var = detail::choose_variable_by_count(eq_name, eq_formula, essential_vars, m_var_count_cache);
          }
          else if (options.var_choice == var_choice_strategy::rhs)
          {
            selected_var = detail::choose_variable_by_rhs_order(eq_formula, essential_vars);
          }
          else if (options.var_choice == var_choice_strategy::ruling)
          {
            const auto& var_counts = detail::get_or_compute_variable_counts(eq_name, eq_formula, m_var_count_cache);
            selected_var
              = detail::choose_variable_by_ruling_order(eq_name, essential_vars, m_ruling_relation, var_counts);
            if (!selected_var)
            {
              selected_var = detail::choose_variable_by_rhs_order(eq_formula, essential_vars);
            }
          }
          else if (options.var_choice == var_choice_strategy::lhs)
          {
            selected_var = detail::choose_variable_by_lhs_order(bound_variable, essential_vars, std::nullopt);
          }
          else
          {
            throw mcrl2::runtime_error("Unknown var-choice option; this should not happen.");
          }

          if (selected_var)
          {
            mCRL2log(log::log_level_t::verbose)
              << "Un-abstracting " << selected_var->name() << " from " << eq_name << std::endl;
            state.remove_abstracted_variable(p, eq_name, *selected_var);
            found = true;
            return;
          }
        }
      }
    }

    if (!found)
      throw mcrl2::runtime_error("No essential variable found for un-abstracting parameter.");
  }

  bool run_cegps_algorithm(pbes& p, pbescegps_options options)
  {
    abstract_param_state unused_state;
    return run_cegps_algorithm(p, options, unused_state);
  }

  bool run_cegps_algorithm(pbes& p, pbescegps_options options, abstract_param_state& final_state)
  {
    if (!std::isfinite(options.minimum_ruling_strength) || options.minimum_ruling_strength < 0.0
        || options.minimum_ruling_strength > 100.0)
    {
      throw mcrl2::runtime_error("The minimum ruling strength must be between 0 and 100.");
    }

#ifndef MCRL2_ENABLE_SYLVAN
    if (options.solve_symbolic_lazy)
    {
      throw mcrl2::runtime_error("lazy symbolic refinement requires MCRL2_ENABLE_SYLVAN");
    }
#endif

#ifdef MCRL2_ENABLE_SYLVAN
    // Parse --solve-symbolic-args once, up front.
    symbolic_reachability_options lazy_reach_options;
    if (options.solve_symbolic_lazy)
    {
      lazy_reach_options = lazy_symbolic_reachability_options(options);
    }
#endif

    // Instantiate globals once, before the rewriter, as the solving paths do.
    const std::size_t global_variable_count = p.global_variables().size();
    pbes_system::detail::instantiate_global_variables(p);
    if (global_variable_count > 0)
    {
      mCRL2log(log::log_level_t::verbose) << "Instantiated " << global_variable_count
                                          << " global variables before constructing the shared rewriter." << std::endl;
    }

    m_datar.reset();
#ifdef MCRL2_ENABLE_SYLVAN
    m_lazy_rewriter_setup.reset();
    if (options.solve_symbolic_lazy && lazy_reach_options.rewrite_strategy == options.rewrite_strategy)
    {
      m_lazy_rewriter_setup.emplace(make_lazy_symbolic_rewriter_setup(p, options, lazy_reach_options));
      m_datar.emplace(construct_cegps_rewriter(m_lazy_rewriter_setup->data,
        options.rewrite_strategy,
        m_lazy_rewriter_setup->function_symbols,
        p.global_variables(),
        options.remove_unused_rewrite_rules));
    }
    else
#endif
    {
      m_datar.emplace(construct_cegps_rewriter(p.data(),
        options.rewrite_strategy,
        find_function_symbols(p),
        p.global_variables(),
        options.remove_unused_rewrite_rules));
    }
#ifdef MCRL2_ENABLE_SYLVAN
    const data::rewriter* lazy_shared_rewriter
      = options.solve_symbolic_lazy && lazy_reach_options.rewrite_strategy == options.rewrite_strategy ? &*m_datar
                                                                                                       : nullptr;
#endif

    // Compute the ruling relation on an SRF PBES: its summands match the
    // transitions and equations of the symbolic structure graphs.
    if (needs_ruling_relation(options))
    {
      algorithms::normalize(p);
      p = pbes2srf(p, true).to_pbes();
      // SRF reintroduces implications, which the abstraction rewriter rejects.
      algorithms::normalize(p);
      compute_ruling_relation(p, options.minimum_ruling_strength);

      if (!options.ruling_file.empty())
      {
        detail::save_ruling_relation(m_ruling_relation, options.ruling_file);
      }
    }

    // Calculate non-Control Flow Parameters (parameters to abstract) per equation
    abstract_param_state state;
    if (options.initial_state_file.empty())
    {
      compute_initial_abstraction_set(p, options.init_control_flow, state);
    }
    else
    {
      detail::initialize_initial_abstraction_state(p, state, options.initial_state_file);
    }

    if (options.instantiate_infinite_quantifier_guards)
    {
      instantiate_infinite_quantifier_guards(p, state);
    }

    pbes original_p = p;

    // Ensure W is data-closed
    make_data_closed(p, state);

    // Ensure W is rule-ideal: abstracted gate → abstracted data
    if (options.rules_ideal)
    {
      make_rules_ideal(p, state);
      make_data_closed(p, state);
    }

    // Collect sorts to abstract (non-CFP parameters)
    print_abstraction_summary(state);

    // Iterative refinement loop
    std::size_t round = 0;
    do
    {
      // Check if all equations have empty abstraction sets
      bool all_empty = true;
      for (const auto& [eq_name, var_set]: state.W)
      {
        if (!var_set.empty())
        {
          all_empty = false;
          break;
        }
      }

      if (all_empty)
      {
        mCRL2log(log::log_level_t::debug) << "No parameters to abstract, solving normally." << std::endl;
        final_state = state;
        stopwatch timer;
        if (options.solve_symbolic_lazy)
        {
#ifdef MCRL2_ENABLE_SYLVAN
          detail::symbolic_approximation approx(p, lazy_reach_options, lazy_shared_rewriter);
          const bool result = approx.result();
          mCRL2log(log::log_level_t::verbose)
            << format_approximation_timing("final solve", timer.seconds()) << std::endl;
          return result;
#else
          throw mcrl2::runtime_error("lazy symbolic refinement requires MCRL2_ENABLE_SYLVAN");
#endif
        }
        const bool result = solve(p, options, solve_timing::suppress).first;
        mCRL2log(log::log_level_t::verbose)
          << format_approximation_timing("final solve", timer.seconds()) << std::endl;
        return result;
      }

      ++round;
      stopwatch round_timer;

      // Try under-approximation
      mCRL2log(log::log_level_t::verbose) << "Trying under-approximation..." << std::endl;
      structure_graph under_graph;
      bool under_result = false;
      approximation_timing under_timing;
#ifdef MCRL2_ENABLE_SYLVAN
      std::shared_ptr<detail::symbolic_approximation> under_solver;
      std::unique_ptr<detail::lazy_symbolic_refinement_graph> under_lazy;
#endif
      if (options.solve_symbolic_lazy)
      {
#ifdef MCRL2_ENABLE_SYLVAN
        const auto [solver, timing] = solve_approximation_lazy_cached(p,
          state,
          false,
          options,
          lazy_reach_options,
          lazy_shared_rewriter);
        under_solver = solver;
        under_timing = timing;
        under_result = under_solver->result();
#else
        throw mcrl2::runtime_error("lazy symbolic refinement requires MCRL2_ENABLE_SYLVAN");
#endif
      }
      else
      {
        const auto [result, timing]
          = solve_approximation_cached(p, state, false, options, under_graph, solve_timing::suppress);
        under_result = result;
        under_timing = timing;
      }
      mCRL2log(log::log_level_t::verbose)
        << format_approximation_timing("under-approximation", under_timing.seconds, under_timing.cached) << std::endl;

      if (under_result)
      {
        mCRL2log(log::log_level_t::verbose) << "Under-approximation solved to TRUE" << std::endl;
        print_abstraction_summary(state);
        final_state = state;
        mCRL2log(log::log_level_t::verbose) << format_round_timing(round, round_timer.seconds()) << std::endl;
        return true;
      }

      // Try over-approximation
      mCRL2log(log::log_level_t::verbose) << "Trying over-approximation..." << std::endl;
      structure_graph over_graph;
      bool over_result = false;
      approximation_timing over_timing;
#ifdef MCRL2_ENABLE_SYLVAN
      std::shared_ptr<detail::symbolic_approximation> over_solver;
      std::unique_ptr<detail::lazy_symbolic_refinement_graph> over_lazy;
#endif
      if (options.solve_symbolic_lazy)
      {
#ifdef MCRL2_ENABLE_SYLVAN
        const auto [solver, timing] = solve_approximation_lazy_cached(p,
          state,
          true,
          options,
          lazy_reach_options,
          lazy_shared_rewriter);
        over_solver = solver;
        over_timing = timing;
        over_result = over_solver->result();
#else
        throw mcrl2::runtime_error("lazy symbolic refinement requires MCRL2_ENABLE_SYLVAN");
#endif
      }
      else
      {
        const auto [result, timing]
          = solve_approximation_cached(p, state, true, options, over_graph, solve_timing::suppress);
        over_result = result;
        over_timing = timing;
      }
      mCRL2log(log::log_level_t::verbose)
        << format_approximation_timing("over-approximation", over_timing.seconds, over_timing.cached) << std::endl;

      if (!over_result)
      {
        mCRL2log(log::log_level_t::verbose) << "Over-approximation solved to FALSE" << std::endl;
        print_abstraction_summary(state);
        final_state = state;
        mCRL2log(log::log_level_t::verbose) << format_round_timing(round, round_timer.seconds()) << std::endl;
        return false;
      }

      // Both approximations are inconclusive, refine by un-abstracting one parameter
      mCRL2log(log::log_level_t::verbose) << "Both approximations inconclusive, refining..." << std::endl;
      p = original_p;

      // Create the approximated PBES instances for matching
      pbes under_pbes = apply_abstraction_to_pbes(p, state, false, options);
      pbes over_pbes = apply_abstraction_to_pbes(p, state, true, options);

      pbescegps_refine_strategies refine;
      bool refined = false;
      const auto refine_start = std::chrono::steady_clock::now();
      if (options.solve_symbolic_lazy)
      {
#ifdef MCRL2_ENABLE_SYLVAN
        under_lazy = std::make_unique<detail::lazy_symbolic_refinement_graph>(*under_solver);
        over_lazy = std::make_unique<detail::lazy_symbolic_refinement_graph>(*over_solver);
        refined = refine.refine_using_strategies(p,
          under_pbes,
          over_pbes,
          state,
          options,
          *under_lazy,
          *over_lazy,
          *m_datar,
          m_ruling_relation);
#else
        throw mcrl2::runtime_error("lazy symbolic refinement requires MCRL2_ENABLE_SYLVAN");
#endif
      }
      else
      {
        detail::structure_graph_refinement_graph under_view(under_graph);
        detail::structure_graph_refinement_graph over_view(over_graph);
        refined = refine.refine_using_strategies(p,
          under_pbes,
          over_pbes,
          state,
          options,
          under_view,
          over_view,
          *m_datar,
          m_ruling_relation);
      }
      const std::chrono::duration<double> refine_elapsed = std::chrono::steady_clock::now() - refine_start;
      mCRL2log(log::log_level_t::verbose)
        << "Refinement step took " << std::fixed << std::setprecision(3) << refine_elapsed.count() << " s" << std::endl;
      if (!refined)
      {
        std::set<core::identifier_string> graph_equations;
        if (options.solve_symbolic_lazy)
        {
#ifdef MCRL2_ENABLE_SYLVAN
          graph_equations = under_lazy->equation_names();
          const std::set<core::identifier_string> over_equations = over_lazy->equation_names();
          graph_equations.insert(over_equations.begin(), over_equations.end());
#endif
        }
        else
        {
          detail::structure_graph_refinement_graph under_view(under_graph);
          detail::structure_graph_refinement_graph over_view(over_graph);
          graph_equations = under_view.equation_names();
          const std::set<core::identifier_string> over_equations = over_view.equation_names();
          graph_equations.insert(over_equations.begin(), over_equations.end());
        }
        unabstract_one_parameter(p, state, options, graph_equations, refine.first_mismatch_equation());
      }
      make_data_closed(p, state);
      if (options.rules_ideal)
      {
        make_rules_ideal(p, state);
        make_data_closed(p, state);
      }
      print_abstraction_summary(state);
      mCRL2log(log::log_level_t::verbose) << format_round_timing(round, round_timer.seconds()) << std::endl;
    }
    while (true);

    throw mcrl2::runtime_error("Could not find a solution");
  }
};

// Abstraction builder implementation
// Must be defined outside the struct due to template constraints
inline pbes_expression pbescegps_iterator::apply_abstraction(const pbes_expression& expr,
  const std::set<data::variable>& abstraction_vars,
  const std::map<core::identifier_string, std::set<std::size_t>>& pbes_parameters_abstraction_indices,
  bool is_overapproximation)
{
  mCRL2log(log::log_level_t::trace) << "=== Entering apply_abstraction ===" << std::endl;
  mCRL2log(log::log_level_t::trace) << "Abstraction mode: "
                                    << (is_overapproximation ? "OVER-approximation" : "UNDER-approximation")
                                    << std::endl;
  mCRL2log(log::log_level_t::trace) << "Number of variables to abstract: " << abstraction_vars.size() << std::endl;
  for (const auto& var: abstraction_vars)
  {
    mCRL2log(log::log_level_t::trace) << "  - " << var.name() << std::endl;
  }

  pbes_expression result;
  abstraction_rewriter<> rewriter(abstraction_vars, pbes_parameters_abstraction_indices, is_overapproximation);
  mCRL2log(log::log_level_t::trace) << "Created abstraction_rewriter, now applying to expression" << std::endl;
  rewriter.apply(result, expr);
  mCRL2log(log::log_level_t::trace) << "=== Exiting apply_abstraction ===" << std::endl;
  return result;
}

inline bool pbescegps(const std::string& input_filename,
  const utilities::file_format& input_format,
  const pbescegps_options options)
{
  pbes p;
  load_pbes(p, input_filename, input_format);
  algorithms::normalize(p);

  pbescegps_iterator iterator;
  bool result = iterator.run_cegps_algorithm(p, options);

  mCRL2log(log::log_level_t::info) << (result ? "true" : "false") << std::endl;
  return result;
}
}; // namespace mcrl2::pbes_system

#endif // MCRL2_PBES_TOOLS_PBESCEGPS_H

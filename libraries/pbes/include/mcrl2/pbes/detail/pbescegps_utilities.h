// Author(s): Jore Booy
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file mcrl2/pbes/detail/pbescegps_utilities.h
/// \brief Shared types and utility functions for the CEGPS algorithm.

#ifndef MCRL2_PBES_DETAIL_PBESCEGPS_UTILITIES_H
#define MCRL2_PBES_DETAIL_PBESCEGPS_UTILITIES_H

#include "mcrl2/atermpp/aterm.h"
#include "mcrl2/core/detail/print_utility.h"
#include "mcrl2/core/identifier_string.h"
#include "mcrl2/data/data_expression.h"
#include "mcrl2/data/rewrite_strategy.h"
#include "mcrl2/data/rewriter.h"
#include "mcrl2/data/variable.h"
#include "mcrl2/pbes/detail/count_free_variables.h"
#include "mcrl2/pbes/detail/find_free_variables.h"
#include "mcrl2/pbes/detail/guard_traverser.h"
#include "mcrl2/pbes/pbes.h"
#include "mcrl2/pbes/pbes_expression.h"
#include "mcrl2/pbes/pbessolve_options.h"
#include "mcrl2/pbes/propositional_variable.h"
#include "mcrl2/utilities/exception.h"
#include "mcrl2/utilities/logger.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <fstream>
#include <functional>
#include <map>
#include <optional>
#include <ranges>
#include <set>
#include <sstream>
#include <vector>

namespace mcrl2::pbes_system
{

enum class var_choice_strategy
{
  lhs, // variable order of the left-hand side of the equation
  rhs, // variable order of the right-hand side of the equation
  count, // free variable that occurs most often (excluding data expressions in PVI)
  all, // un-abstract all variables that occur
  ruling // prioritize based on the ruled-by ordering: pick the variable that rules the most others
};

inline std::string to_string(const var_choice_strategy& strategy)
{
  switch (strategy)
  {
  case var_choice_strategy::lhs:
    return "lhs";
  case var_choice_strategy::rhs:
    return "rhs";
  case var_choice_strategy::count:
    return "count";
  case var_choice_strategy::all:
    return "all";
  case var_choice_strategy::ruling:
    return "ruling";
  }
  return "lhs";
}

inline std::ostream& operator<<(std::ostream& os, const var_choice_strategy& strategy)
{
  return os << to_string(strategy);
}

inline std::istream& operator>>(std::istream& is, var_choice_strategy& strategy)
{
  std::string s;
  is >> s;
  if (s == "lhs")
  {
    strategy = var_choice_strategy::lhs;
  }
  else if (s == "rhs")
  {
    strategy = var_choice_strategy::rhs;
  }
  else if (s == "count")
  {
    strategy = var_choice_strategy::count;
  }
  else if (s == "all")
  {
    strategy = var_choice_strategy::all;
  }
  else if (s == "ruling")
  {
    strategy = var_choice_strategy::ruling;
  }
  else
  {
    is.setstate(std::ios_base::failbit);
  }
  return is;
}

struct pbescegps_options
{
  data::rewrite_strategy rewrite_strategy = data::rewrite_strategy::jitty;
  partial_solve_strategy optimization = partial_solve_strategy::propagate_solved_equations_using_substitution;
  bool init_control_flow = false;
  bool solve_symbolic = false;
  bool solve_symbolic_lazy = false; // solve and refine in-process, lazily querying the symbolic game
  bool symbolic_structure_graph = false; // build graph symbolically
  bool symbolic_structure_graph_complete = false; // build the complete graph symbolically
  bool stategraph = false;
  var_choice_strategy var_choice = var_choice_strategy::lhs;
  std::string solve_symbolic_args = ""; // arguments for the symbolic solver
  std::size_t number_of_threads = 1;
  std::string initial_state_file = ""; // if non-empty, read the initial abstraction state from this file
  bool instantiate_infinite_quantifier_guards = false; // if true, do not abstract parameters that occur in the
                                                       // guards of predicate variable instances in the scope of an
                                                       // infinite quantifier
  bool rules_ideal = false; // if true, enforce the order-ideal invariant after each refinement step
  std::string ruling_file = ""; // if non-empty, write the ruling relation to this file as text
  double minimum_ruling_strength = 0.0; // minimum percentage of changes that must be guarded by a ruler
  bool use_solution_cache = true; // if false, never reuse a previously solved approximation with the same remaining
                                  // parameters (pbesfindabs disables this so every set is solved independently)
};

inline std::ostream& operator<<(std::ostream& out, const pbescegps_options& options)
{
  out << "rewrite-strategy = " << options.rewrite_strategy << std::endl;
  out << "optimization = " << static_cast<int>(options.optimization) << std::endl;
  out << "init-cfp = " << std::boolalpha << options.init_control_flow << std::endl;
  out << "solve-symbolic = " << std::boolalpha << options.solve_symbolic << std::endl;
  out << "solve-symbolic-lazy = " << std::boolalpha << options.solve_symbolic_lazy << std::endl;
  out << "symbolic-structure-graph = " << std::boolalpha << options.symbolic_structure_graph << std::endl;
  out << "symbolic-structure-graph-complete = " << std::boolalpha << options.symbolic_structure_graph_complete
      << std::endl;
  out << "stategraph = " << std::boolalpha << options.stategraph << std::endl;
  out << "var-choice = " << options.var_choice << std::endl;
  out << "solve-symbolic-args = " << options.solve_symbolic_args << std::endl;
  out << "threads = " << options.number_of_threads << std::endl;
  out << "initial-state = " << options.initial_state_file << std::endl;
  out << "instantiate-infinite-quantifier-guards = " << std::boolalpha
      << options.instantiate_infinite_quantifier_guards << std::endl;
  out << "rules-ideal = " << std::boolalpha << options.rules_ideal << std::endl;
  out << "ruling = " << options.ruling_file << std::endl;
  out << "minimum-ruling-strength = " << options.minimum_ruling_strength << std::endl;
  out << "use-solution-cache = " << std::boolalpha << options.use_solution_cache << std::endl;
  return out;
}

// True when the ruling relation is needed: to prioritise parameters, enforce the
// order-ideal invariant, or write it to a file.
inline bool needs_ruling_relation(const pbescegps_options& options)
{
  return options.var_choice == var_choice_strategy::ruling || options.rules_ideal || !options.ruling_file.empty();
}

// The ruled-by relation with cached dominance info.
// ruled_by[eq][dₘ] = { dⱼ | dⱼ ≽ dₘ in eq }.
// tree_size[eq][dⱼ] = number of parameters dⱼ (transitively) rules in eq.
struct ruling_relation_type
{
  using equation_relation = std::map<data::variable, std::set<data::variable>>;
  using equation_tree_sizes = std::map<data::variable, std::size_t>;

  std::map<core::identifier_string, equation_relation> ruled_by;
  std::map<core::identifier_string, equation_tree_sizes> tree_size;

  // (Re)computes tree_size from ruled_by. Must be called after mutating ruled_by.
  void compute_tree_sizes()
  {
    tree_size.clear();
    for (const auto& [eq_name, ruled_by_map]: ruled_by)
    {
      auto& sizes = tree_size[eq_name];
      for (const auto& [d_m, rulers]: ruled_by_map)
      {
        sizes.try_emplace(d_m, 0);
        for (const data::variable& d_j: rulers)
        {
          sizes.try_emplace(d_j, 0);
        }
      }

      // Walk upward from each parameter; every ancestor gains one descendant.
      // visited counts a shared descendant only once.
      for (const auto& [d_m, rulers]: ruled_by_map)
      {
        std::set<data::variable> visited;
        std::vector<data::variable> todo;
        for (const data::variable& d_j: rulers)
        {
          if (visited.insert(d_j).second)
          {
            todo.push_back(d_j);
          }
        }
        while (!todo.empty())
        {
          const data::variable d_j = todo.back();
          todo.pop_back();
          ++sizes[d_j];
          auto it = ruled_by_map.find(d_j);
          if (it != ruled_by_map.end())
          {
            for (const data::variable& ancestor: it->second)
            {
              if (visited.insert(ancestor).second)
              {
                todo.push_back(ancestor);
              }
            }
          }
        }
      }
    }
  }
};

namespace detail
{

// Helper to find an equation by name in a PBES
inline std::optional<std::reference_wrapper<const pbes_equation>> find_equation_by_name(const pbes& p,
  const core::identifier_string& eq_name)
{
  for (const pbes_equation& eq: p.equations())
  {
    if (eq.variable().name() == eq_name)
    {
      return std::ref(eq);
    }
  }
  return std::nullopt;
}

// Traverser that collects the propositional variable instantiations that occur
// in the scope of an infinite quantifier, i.e. a forall/exists whose bound
// variables have a sort that cannot be determined to be finite.
struct infinite_quantifier_pvi_traverser : public pbes_expression_traverser<infinite_quantifier_pvi_traverser>
{
  using super = pbes_expression_traverser<infinite_quantifier_pvi_traverser>;
  using super::apply;
  using super::enter;
  using super::leave;

  const data::data_specification& m_data_spec;

  // The propositional variable instantiations found in the scope of an infinite quantifier.
  std::set<propositional_variable_instantiation> m_pvis;

  // Stack that tracks whether the current subexpression is in the scope of an infinite quantifier.
  std::vector<bool> m_scope;

  explicit infinite_quantifier_pvi_traverser(const data::data_specification& data_spec)
    : m_data_spec(data_spec)
  {}

  // Returns true if the current subexpression is in the scope of an infinite quantifier.
  bool in_infinite_scope() const
  {
    return !m_scope.empty() && m_scope.back();
  }

  // Returns true if at least one bound variable has a sort that is not certainly finite.
  bool is_infinite(const data::variable_list& variables) const
  {
    for (const data::variable& v: variables)
    {
      if (!m_data_spec.is_certainly_finite(v.sort()))
      {
        return true;
      }
    }
    return false;
  }

  void enter(const forall& x)
  {
    m_scope.push_back(in_infinite_scope() || is_infinite(x.variables()));
  }

  void leave(const forall&)
  {
    m_scope.pop_back();
  }

  void enter(const exists& x)
  {
    m_scope.push_back(in_infinite_scope() || is_infinite(x.variables()));
  }

  void leave(const exists&)
  {
    m_scope.pop_back();
  }

  void apply(const propositional_variable_instantiation& x)
  {
    if (in_infinite_scope())
    {
      m_pvis.insert(x);
    }
  }
};

} // namespace detail

struct abstract_param_state
{
  std::map<core::identifier_string, std::set<data::variable>> W;
  std::map<core::identifier_string, std::set<std::size_t>> I;

  void remove_abstracted_variable(const pbes& p, const core::identifier_string& eq_name, const std::size_t& i)
  {
    I[eq_name].erase(i);
    auto eq_opt = detail::find_equation_by_name(p, eq_name);
    if (eq_opt)
    {
      auto asdf = atermpp::down_cast<data::variable>(as_vector(eq_opt->get().variable().parameters())[i]);
      W[eq_name].erase(asdf);
      mCRL2log(log::log_level_t::debug) << "removed " << std::to_string(i) << " (parameter " << pp(asdf) << ") from " << pp(eq_name)
                           << std::endl;
    }
  }

  void remove_abstracted_variable(const pbes& p, const core::identifier_string& eq_name, const data::variable& var)
  {
    W[eq_name].erase(var);
    auto eq_opt = detail::find_equation_by_name(p, eq_name);
    bool found = false;
    if (eq_opt)
    {
      std::size_t i = 0;
      for (const auto& param: as_vector(eq_opt->get().variable().parameters()))
      {
        if (param.name() == var.name())
        {
          I[eq_name].erase(i);
          mCRL2log(log::log_level_t::debug) << "removed " << std::to_string(i) << " (parameter " << pp(var) << ") from "
                               << pp(eq_name) << std::endl;
          found = true;
          break;
        }
        ++i;
      }
    }
    if (!found)
    {
      throw mcrl2::runtime_error("parameter " + pp(var) + " not found in equation");
    }
  }

  void add_abstracted_variable(const pbes& p, const core::identifier_string& eq_name, const data::variable& var)
  {
    W[eq_name].insert(var);
    auto eq_opt = detail::find_equation_by_name(p, eq_name);
    bool found = false;
    if (eq_opt)
    {
      std::size_t i = 0;
      for (const auto& param: as_vector(eq_opt->get().variable().parameters()))
      {
        if (param.name() == var.name())
        {
          I[eq_name].insert(i);
          found = true;
          break;
        }
        ++i;
      }
    }
    if (!found)
    {
      throw mcrl2::runtime_error("parameter " + pp(var) + " not found in equation");
    }
  }
};

namespace detail
{

// Cached free-variable occurrence counts for var_name, computed from
// equation_formula. PVI arguments are excluded (guards only).
inline const std::map<data::variable, std::size_t>& get_or_compute_variable_counts(
  const core::identifier_string& var_name,
  const pbes_expression& equation_formula,
  std::map<core::identifier_string, std::map<data::variable, std::size_t>>& cache)
{
  auto var_count_it = cache.find(var_name);
  if (var_count_it == cache.end())
  {
    mCRL2log(log::log_level_t::debug) << "Cache miss for " << var_name << std::endl;
    var_count_it = cache.emplace(var_name, count_free_variable_occurrences(equation_formula, false)).first;
  }
  return var_count_it->second;
}

inline std::optional<data::variable> choose_variable_by_count(const core::identifier_string& var_name,
  const pbes_expression& equation_formula,
  const std::set<data::variable>& abstracted_vars,
  std::map<core::identifier_string, std::map<data::variable, std::size_t>>& cache)
{
  const std::map<data::variable, std::size_t>& var_counts
    = get_or_compute_variable_counts(var_name, equation_formula, cache);
  std::size_t best_count = 0;
  std::optional<data::variable> best_var;
  for (const data::variable& var: abstracted_vars)
  {
    if (var_counts.find(var) != var_counts.end())
    {
      mCRL2log(log::log_level_t::debug) << "  - " << var.name() << " -> " << var_counts.at(var) << std::endl;
      std::size_t count = var_counts.at(var);
      if (count > best_count)
      {
        best_count = count;
        best_var = var;
      }
    }
  }
  return best_var;
}

inline std::optional<data::variable> choose_variable_by_lhs_order(const data::variable_list& all_parameters,
  const std::set<data::variable>& abstracted_vars,
  const std::optional<pbes_expression>& formula)
{
  std::set<data::variable> free_vars
    = formula ? find_free_variables(*formula, data::variable_list(), false) : abstracted_vars;
  for (const data::variable& param: all_parameters)
  {
    if (abstracted_vars.contains(param) && free_vars.contains(param))
    {
      return param;
    }
  }
  return std::nullopt;
}

inline std::optional<data::variable> choose_variable_by_lhs_order(const propositional_variable& bound_variable,
  const std::set<data::variable>& abstracted_vars,
  const std::optional<pbes_expression>& formula)
{
  return choose_variable_by_lhs_order(bound_variable.parameters(), abstracted_vars, formula);
}

inline std::optional<data::variable> choose_variable_by_rhs_order(const pbes_expression& formula,
  const std::set<data::variable>& essential_vars)
{
  const std::vector<data::variable> vars = find_free_variables_in_order(formula, data::variable_list(), false);
  mCRL2log(log::log_level_t::debug) << "vars: " << core::detail::print_list(vars) << std::endl;
  for (const data::variable& var: vars)
  {
    if (essential_vars.contains(var))
    {
      return var;
    }
  }
  return std::nullopt;
}

// All parameters that (transitively) rule `start` under the (acyclic) ruled-by relation.
inline std::set<data::variable> dominant_ancestors(const data::variable& start,
  const ruling_relation_type::equation_relation& ruled_by_map)
{
  std::set<data::variable> ancestors;
  std::vector<data::variable> todo;
  if (auto it = ruled_by_map.find(start); it != ruled_by_map.end())
  {
    todo.assign(it->second.begin(), it->second.end());
  }
  while (!todo.empty())
  {
    const data::variable var = todo.back();
    todo.pop_back();
    if (ancestors.insert(var).second)
    {
      auto it = ruled_by_map.find(var);
      if (it != ruled_by_map.end())
      {
        todo.insert(todo.end(), it->second.begin(), it->second.end());
      }
    }
  }
  return ancestors;
}

struct dominators_cache_type
{
  std::map<data::variable, std::set<data::variable>> closure;

  const std::set<data::variable>& operator()(const data::variable& start,
    const ruling_relation_type::equation_relation& ruled_by_map)
  {
    auto it = closure.find(start);
    if (it == closure.end())
    {
      it = closure.emplace(start, dominant_ancestors(start, ruled_by_map)).first;
    }
    return it->second;
  }
};

// Chooses the most dominant essential variable. Candidates are ranked by
// dominance tree size, then occurrence count in var_counts, then name.
inline std::optional<data::variable> choose_variable_by_ruling_order(const core::identifier_string& eq_name,
  const std::set<data::variable>& essential_vars,
  const ruling_relation_type& ruling_relation,
  const std::map<data::variable, std::size_t>& var_counts = {})
{
  auto eq_it = ruling_relation.ruled_by.find(eq_name);
  if (eq_it == ruling_relation.ruled_by.end())
  {
    return std::nullopt;
  }

  auto sizes_it = ruling_relation.tree_size.find(eq_name);
  if (sizes_it == ruling_relation.tree_size.end())
  {
    return std::nullopt; // no cached tree sizes
  }
  const ruling_relation_type::equation_tree_sizes& tree_sizes = sizes_it->second;

  // Occurrence count; absent variables count as zero.
  auto count = [&var_counts](const data::variable& var) -> std::size_t
  {
    auto it = var_counts.find(var);
    return it == var_counts.end() ? 0 : it->second;
  };

  std::size_t best_tree_size = 0;
  std::optional<data::variable> best_var;

  // Reuse one ancestor cache across all essential variables.
  dominators_cache_type cache;
  for (const data::variable& var: essential_vars)
  {
    std::optional<data::variable> candidate;
    std::size_t size = 0;
    for (const data::variable& ancestor: cache(var, eq_it->second))
    {
      if (!essential_vars.contains(ancestor))
      {
        continue;
      }
      const std::size_t ancestor_size = tree_sizes.contains(ancestor) ? tree_sizes.at(ancestor) : 0;
      // Largest tree size, then count, then name.
      if (!candidate.has_value() || ancestor_size > size
          || (ancestor_size == size
              && (count(ancestor) > count(*candidate)
                  || (count(ancestor) == count(*candidate) && pp(ancestor.name()) < pp(candidate->name())))))
      {
        candidate = ancestor;
        size = ancestor_size;
      }
    }

    // No essential ancestor: var is its own candidate.
    if (!candidate.has_value())
    {
      candidate = var;
      size = tree_sizes.contains(var) ? tree_sizes.at(var) : 0;
    }

    mCRL2log(log::log_level_t::debug) << "  - " << var.name() << " -> candidate " << candidate->name() << " (tree size: " << size
                         << ", count: " << count(*candidate) << ")" << std::endl;

    if (size > best_tree_size
        || (size == best_tree_size && best_var.has_value()
            && (count(*candidate) > count(*best_var)
                || (count(*candidate) == count(*best_var) && pp(candidate->name()) < pp(best_var->name())))))
    {
      best_tree_size = size;
      best_var = candidate;
    }
  }

  return best_var;
}

// Helper to extract equation name from "Abstracted parameters for X0:" format
inline std::string parse_verbose_equation_name(std::istringstream& iss, const std::string& line)
{
  std::string word, eq_name;
  if (!(iss >> word) || word != "parameters")
  {
    throw mcrl2::runtime_error("initial-state: expected 'parameters' in line \"" + line + "\"");
  }
  if (!(iss >> word) || word != "for")
  {
    throw mcrl2::runtime_error("initial-state: expected 'for' in line \"" + line + "\"");
  }
  if (!(iss >> eq_name))
  {
    throw mcrl2::runtime_error("initial-state: missing equation name in line \"" + line + "\"");
  }
  if (eq_name.size() > 1 && eq_name.back() == ':')
  {
    eq_name.pop_back();
  }
  else
  {
    char colon = '\0';
    if (!(iss >> colon) || colon != ':')
    {
      throw mcrl2::runtime_error("initial-state: expected ':' after the equation name in line \"" + line + "\"");
    }
  }
  return eq_name;
}

// Helper to extract equation name from "X0:" or "X0 :" format
inline std::string parse_bare_equation_name(std::istringstream& iss, const std::string& token, const std::string& line)
{
  std::string eq_name = token;
  if (eq_name.size() > 1 && eq_name.back() == ':')
  {
    eq_name.pop_back();
  }
  else
  {
    std::string colon;
    if (!(iss >> colon) || colon != ":")
    {
      throw mcrl2::runtime_error("initial-state: expected ':' after the equation name in line \"" + line + "\"");
    }
  }
  return eq_name;
}

// Helper to process a parameter token (index or name) and add it to state
inline void add_parameter_by_token(const pbes& p,
  abstract_param_state& state,
  const core::identifier_string& eq_name,
  const std::string& token,
  const std::vector<data::variable>& params)
{
  if (!token.empty() && std::isdigit(static_cast<unsigned char>(token[0])))
  {
    // Token is a parameter index.
    const std::size_t idx = std::stoul(token);
    if (idx >= params.size())
    {
      throw mcrl2::runtime_error(
        "initial-state: parameter index " + token + " out of bounds in equation " + core::pp(eq_name));
    }
    state.add_abstracted_variable(p, eq_name, params[idx]);
  }
  else
  {
    // Token is a parameter name.
    for (const auto& param: params)
    {
      if (param.name() == core::identifier_string(token))
      {
        state.add_abstracted_variable(p, eq_name, param);
        return;
      }
    }
    throw mcrl2::runtime_error("initial-state: parameter " + token + " not found in equation " + core::pp(eq_name));
  }
}

// Parses one line describing the abstracted parameters of a single equation and
// adds them to the initial abstraction state. The accepted formats are:
//   Abstracted parameters for X0: value_ValueBool57 value_ValueReal5
//   X0: value_ValueBool57 value_ValueReal5
//   X0: 0 3 7     (parameter indices)
inline void parse_initial_state_line(const pbes& p, abstract_param_state& state, const std::string& line)
{
  std::istringstream iss(line);
  std::string token;

  if (!(iss >> token))
  {
    return; // empty line
  }

  // Parse equation name
  std::string eq_name
    = (token == "Abstracted") ? parse_verbose_equation_name(iss, line) : parse_bare_equation_name(iss, token, line);

  auto eq_opt = find_equation_by_name(p, eq_name);
  if (!eq_opt)
  {
    throw mcrl2::runtime_error("initial-state: equation " + core::pp(eq_name) + " not found in the PBES");
  }
  const std::vector<data::variable> params = as_vector(eq_opt->get().variable().parameters());

  // Parse and add parameters
  while (iss >> token)
  {
    if (token[0] == '(')
    {
      break; // ignore trailing parenthetical remarks, e.g. "(indices: 0 1 2)"
    }
    add_parameter_by_token(p, state, eq_name, token, params);
  }
}

// Initializes the abstraction state from a file containing lines as printed by
// print_abstraction_summary. Equations not mentioned in the file get an empty
// abstraction set, i.e. they are solved fully concretely.
inline void
initialize_initial_abstraction_state(const pbes& p, abstract_param_state& state, const std::string& filename)
{
  for (const pbes_equation& eq: p.equations())
  {
    state.I[eq.variable().name()] = std::set<std::size_t>();
    state.W[eq.variable().name()] = std::set<data::variable>();
  }

  std::ifstream file(filename);
  if (!file.is_open())
  {
    throw mcrl2::runtime_error("initial-state: cannot open file " + filename);
  }

  std::string line;
  while (std::getline(file, line))
  {
    if (line.empty() || line[0] == '#')
    {
      continue;
    }
    parse_initial_state_line(p, state, line);
  }
}
// counts[eq][dₘ][dⱼ] = # recursive transitions in eq where dₘ changes while guarded by dⱼ.
using ruling_counts_type
  = std::map<core::identifier_string, std::map<data::variable, std::map<data::variable, std::size_t>>>;

// changes[eq][dₘ] = # recursive transitions in eq where dₘ changes, regardless of guard.
using pvi_change_counts_type = std::map<core::identifier_string, std::map<data::variable, std::size_t>>;

// Raw ruling evidence: guarded changes and total changes per parameter.
struct ruling_statistics_type
{
  ruling_counts_type counts;
  pvi_change_counts_type changes;
};

inline ruling_statistics_type count_rulings(const pbes& p, const data::rewriter& datar)
{
  ruling_statistics_type stats;

  for (const pbes_equation& eq: p.equations())
  {
    const auto& eq_name = eq.variable().name();
    const auto params = as_vector(eq.variable().parameters());
    const auto params_set = std::set<data::variable>(params.begin(), params.end());

    detail::guard_traverser guard_trav(datar);
    guard_trav.apply(eq.formula());

    for (const auto& [pvi, guard_expr]: guard_trav.expression_stack.back().guards)
    {
      if (pvi.name() != eq_name)
      {
        continue;
      }

      std::set<data::variable> free_vars = find_free_variables(guard_expr, data::variable_list(), false);
      std::set<data::variable> guard_vars;
      std::set_intersection(free_vars.begin(),
        free_vars.end(),
        params_set.begin(),
        params_set.end(),
        std::inserter(guard_vars, guard_vars.begin()));

      auto pvi_args = as_vector(pvi.parameters());
      for (std::size_t j = 0; j < params.size() && j < pvi_args.size(); ++j)
      {
        if (pvi_args[j] != atermpp::down_cast<data::data_expression>(params[j]))
        {
          ++stats.changes[eq_name][params[j]];
          for (const auto& gv: guard_vars)
          {
            if (params[j] != gv)
            {
              ++stats.counts[eq_name][params[j]][gv];
            }
          }
        }
      }
    }
  }

  return stats;
}

// A frozen parameter can only be a ruler, never ruled. Flip its edges to push it
// to the bottom of the hierarchy.
inline void flip_frozen_rulers(ruling_statistics_type& stats)
{
  for (auto& [eq_name, ruled_by_counts]: stats.counts)
  {
    const auto changes_it = stats.changes.find(eq_name);
    if (changes_it == stats.changes.end())
    {
      continue;
    }
    const auto& changes_map = changes_it->second;

    // Collect first to avoid disturbing the iteration.
    std::vector<std::pair<data::variable, data::variable>> flips; // (d_m, frozen d_f)
    for (const auto& [d_m, rulers_counts]: ruled_by_counts)
    {
      for (const auto& [d_f, count_f]: rulers_counts)
      {
        const auto changes_f_it = changes_map.find(d_f);
        if (changes_f_it == changes_map.end() || changes_f_it->second == 0)
        {
          flips.emplace_back(d_m, d_f);
        }
      }
    }
    for (const auto& [d_m, d_f]: flips)
    {
      const std::size_t count = ruled_by_counts.at(d_m).at(d_f);
      ruled_by_counts.at(d_m).erase(d_f);
      stats.counts[eq_name][d_f][d_m] += count;
    }
    for (auto it = ruled_by_counts.begin(); it != ruled_by_counts.end();)
    {
      if (it->second.empty())
      {
        it = ruled_by_counts.erase(it);
      }
      else
      {
        ++it;
      }
    }
  }
}

// Logs raw ruling statistics per equation.
inline void log_ruling_statistics(const ruling_statistics_type& stats)
{
  mCRL2log(log::log_level_t::debug) << "=== Ruling statistics ===" << std::endl;
  for (const auto& [eq_name, ruled_by_counts]: stats.counts)
  {
    for (const auto& [d_m, rulers_counts]: ruled_by_counts)
    {
      // d_m may be a frozen parameter (after flip_frozen_rulers) that never changes.
      const auto& changes_eq = stats.changes.at(eq_name);
      const bool is_frozen = !changes_eq.contains(d_m) || changes_eq.at(d_m) == 0;
      const std::size_t total = is_frozen ? 0 : changes_eq.at(d_m);
      if (is_frozen)
      {
        mCRL2log(log::log_level_t::debug) << eq_name << ": " << pp(d_m) << " never changes (frozen)" << std::endl;
      }
      else
      {
        mCRL2log(log::log_level_t::debug) << eq_name << ": " << pp(d_m) << " changes in " << total << " transitions" << std::endl;
      }
      for (const auto& [d_j, count_j]: rulers_counts)
      {
        if (is_frozen)
        {
          mCRL2log(log::log_level_t::debug) << eq_name << ": " << pp(d_m) << " ruled by " << pp(d_j) << " (" << count_j
                               << " transitions)" << std::endl;
        }
        else
        {
          const double pct = static_cast<double>(count_j) / static_cast<double>(total);
          mCRL2log(log::log_level_t::debug) << eq_name << ": " << pp(d_m) << " ruled by " << pp(d_j) << " (" << count_j << "/"
                               << total << " = " << pct * 100 << "%)" << std::endl;
        }
      }
    }
  }
}

// percentages[eq][dₘ][dⱼ] = share of dₘ's changes guarded by dⱼ, so rarely and
// often changing parameters compare on the same scale.
using ruling_percentages_type
  = std::map<core::identifier_string, std::map<data::variable, std::map<data::variable, double>>>;

inline ruling_percentages_type compute_ruling_percentages(const ruling_statistics_type& stats)
{
  ruling_percentages_type percentages;
  for (const auto& [eq_name, ruled_by_counts]: stats.counts)
  {
    for (const auto& [d_m, rulers_counts]: ruled_by_counts)
    {
      // A frozen d_m has no change count; fall back to 1 and cap the share at 1.
      const auto& changes_map = stats.changes.at(eq_name);
      const std::size_t total = changes_map.contains(d_m) ? changes_map.at(d_m) : 1;
      for (const auto& [d_j, count_j]: rulers_counts)
      {
        double pct = static_cast<double>(count_j) / static_cast<double>(total);
        if (pct > 1.0)
        {
          pct = 1.0;
        }
        percentages[eq_name][d_m][d_j] = pct;
      }
    }
  }
  return percentages;
}

// Keeps only the stronger direction of mutual pairs; ties broken by name.
inline ruling_relation_type build_ruling_relation(const ruling_percentages_type& percentages,
  const double minimum_ruling_strength = 0.0)
{
  ruling_relation_type relation;

  for (const auto& [eq_name, ruled_by_percentages]: percentages)
  {
    const auto& eq_percentages = percentages.at(eq_name);
    for (const auto& [d_m, rulers_percentages]: ruled_by_percentages)
    {
      for (const auto& [d_j, pct_j]: rulers_percentages)
      {
        if (pct_j * 100.0 < minimum_ruling_strength)
        {
          continue;
        }

        auto ruled_it = eq_percentages.find(d_j);
        if (ruled_it != eq_percentages.end())
        {
          auto rev_pct_it = ruled_it->second.find(d_m);
          if (rev_pct_it != ruled_it->second.end())
          {
            const double pct_m = rev_pct_it->second;
            if (pct_j < pct_m)
            {
              continue;
            }
            else if (pct_j == pct_m && pp(d_m.name()) < pp(d_j.name()))
            {
              continue;
            }
          }
        }
        relation.ruled_by[eq_name][d_m].insert(d_j);
      }
    }
  }

  return relation;
}

// Breaks cycles of length 3+, making the relation a strict order. Each cycle is
// broken by dropping the edge out of its most dominant node.
inline void
break_ruling_cycles(const pbes& p, const ruling_percentages_type& percentages, ruling_relation_type& relation)
{
  for (const pbes_equation& eq: p.equations())
  {
    const auto& eq_name = eq.variable().name();
    auto rel_it = relation.ruled_by.find(eq_name);
    if (rel_it == relation.ruled_by.end())
    {
      continue;
    }
    auto& ruled_by_map = rel_it->second;

    auto pct_it = percentages.find(eq_name);
    auto node_weight = [&](const data::variable& v) -> double
    {
      if (pct_it == percentages.end())
      {
        return 0.0;
      }
      auto it = pct_it->second.find(v);
      if (it == pct_it->second.end())
      {
        return 0.0;
      }
      double sum = 0.0;
      for (const auto& [ruler, pct]: it->second)
      {
        sum += pct;
      }
      return sum;
    };

    while (true)
    {
      std::set<data::variable> done;
      std::vector<data::variable> path;
      std::function<bool(const data::variable&)> dfs = [&](const data::variable& current) -> bool
      {
        if (done.contains(current))
        {
          return false;
        }
        if (std::find(path.begin(), path.end(), current) != path.end())
        {
          path.push_back(current);
          return true;
        }
        path.push_back(current);
        auto rit = ruled_by_map.find(current);
        if (rit != ruled_by_map.end())
        {
          for (const data::variable& ruler: rit->second)
          {
            if (dfs(ruler))
            {
              return true;
            }
          }
        }
        path.pop_back();
        done.insert(current);
        return false;
      };

      bool cycle_found = false;
      for (const auto& [d_m, rulers]: ruled_by_map)
      {
        if (dfs(d_m))
        {
          cycle_found = true;
          break;
        }
      }
      if (!cycle_found)
      {
        break;
      }

      const std::vector<data::variable> cycle(path.begin()
                                                + (std::find(path.begin(), path.end(), path.back()) - path.begin()),
        path.end() - 1);

      const data::variable* v_max = &cycle.front();
      for (const data::variable& v: cycle)
      {
        double w = node_weight(v);
        double w_max = node_weight(*v_max);
        if (w > w_max || (w == w_max && pp(v.name()) < pp(v_max->name())))
        {
          v_max = &v;
        }
      }
      std::size_t idx = static_cast<std::size_t>(std::find(cycle.begin(), cycle.end(), *v_max) - cycle.begin());
      const data::variable& succ = cycle[(idx + 1) % cycle.size()];

      ruled_by_map[*v_max].erase(succ);
      if (ruled_by_map[*v_max].empty())
      {
        ruled_by_map.erase(*v_max);
      }
    }
  }
}

// Drops ruling edges already implied by a longer chain, keeping only the
// covering pairs. Branching dependencies are kept.
inline void remove_transitive_rulings(ruling_relation_type& relation)
{
  for (auto& [eq_name, ruled_by_map]: relation.ruled_by)
  {
    // Returns true when d_start is (transitively) ruled by d_target.
    std::function<bool(const data::variable&, const data::variable&, std::set<data::variable>&)> rules_transitively
      = [&](const data::variable& d_start, const data::variable& d_target, std::set<data::variable>& visited) -> bool
    {
      auto it = ruled_by_map.find(d_start);
      if (it == ruled_by_map.end())
      {
        return false;
      }
      for (const data::variable& d_ruler: it->second)
      {
        if (d_ruler == d_target || (visited.insert(d_ruler).second && rules_transitively(d_ruler, d_target, visited)))
        {
          return true;
        }
      }
      return false;
    };

    // Collect first so every edge is judged against the original relation.
    std::vector<std::pair<data::variable, data::variable>> removals;
    for (const auto& [d_m, rulers]: ruled_by_map)
    {
      for (const data::variable& d_j: rulers)
      {
        for (const data::variable& d_k: rulers)
        {
          if (d_k == d_j)
          {
            continue;
          }
          std::set<data::variable> visited;
          if (rules_transitively(d_k, d_j, visited))
          {
            removals.emplace_back(d_m, d_j);
            break;
          }
        }
      }
    }

    for (const auto& [d_m, d_j]: removals)
    {
      ruled_by_map[d_m].erase(d_j);
    }
    for (auto it = ruled_by_map.begin(); it != ruled_by_map.end();)
    {
      if (it->second.empty())
      {
        it = ruled_by_map.erase(it);
      }
      else
      {
        ++it;
      }
    }
  }
}

inline void log_ruling_relation(const ruling_relation_type& relation)
{
  mCRL2log(log::log_level_t::debug) << "=== Ruling relation ===" << std::endl;
  for (const auto& [eq_name, ruled_by_map]: relation.ruled_by)
  {
    for (const auto& [d_m, parameters]: ruled_by_map)
    {
      mCRL2log(log::log_level_t::debug) << eq_name << ": " << pp(d_m) << " ruled by " << core::detail::print_list(parameters)
                           << std::endl;
    }
  }
  for (const auto& [eq_name, sizes]: relation.tree_size)
  {
    for (const auto& [d_j, size]: sizes)
    {
      if (size > 0)
      {
        mCRL2log(log::log_level_t::debug) << eq_name << ": " << pp(d_j) << " rules " << size << " parameters (tree size)"
                             << std::endl;
      }
    }
  }
}

// Saves the ruling relation to a file in text format.
inline void save_ruling_relation(const ruling_relation_type& relation, const std::string& filename)
{
  std::ofstream out(filename);
  if (!out.is_open())
  {
    throw mcrl2::runtime_error("Could not open file '" + filename + "' for writing the ruling relation.");
  }
  out << "=== Ruling relation ===" << std::endl;
  for (const auto& [eq_name, ruled_by_map]: relation.ruled_by)
  {
    for (const auto& [d_m, parameters]: ruled_by_map)
    {
      out << eq_name << ": " << pp(d_m) << " ruled by " << core::detail::print_list(parameters) << std::endl;
    }
  }
}

} // namespace detail

// Computes the ruled-by relation: relation[eq][dₘ] = { dⱼ | dⱼ ≽ dₘ in eq }.
// dⱼ rules dₘ when some recursive transition changes dₘ while guarded by dⱼ.
// Mutual pairs are pruned to the stronger direction, cycles are broken, and
// transitively implied edges are removed. Tree sizes are cached for the ruling
// strategy.
inline ruling_relation_type compute_ruling_relation(const pbes& p,
  const data::rewriter& datar,
  const double minimum_ruling_strength = 0.0)
{
  if (!std::isfinite(minimum_ruling_strength) || minimum_ruling_strength < 0.0 || minimum_ruling_strength > 100.0)
  {
    throw mcrl2::runtime_error("The minimum ruling strength must be between 0 and 100.");
  }

  detail::ruling_statistics_type stats = detail::count_rulings(p, datar);
  detail::flip_frozen_rulers(stats);
  detail::log_ruling_statistics(stats);
  detail::ruling_percentages_type percentages = detail::compute_ruling_percentages(stats);
  ruling_relation_type relation = detail::build_ruling_relation(percentages, minimum_ruling_strength);
  detail::break_ruling_cycles(p, percentages, relation);
  detail::remove_transitive_rulings(relation);
  relation.compute_tree_sizes();
  detail::log_ruling_relation(relation);
  return relation;
}

} // namespace mcrl2::pbes_system

#endif // MCRL2_PBES_DETAIL_PBESCEGPS_UTILITIES_H

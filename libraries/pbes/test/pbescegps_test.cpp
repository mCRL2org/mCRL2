// Author(s): Jore Booy
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file pbescegps_test.cpp
/// \brief Tests for the pbescegps tool.

#include "mcrl2/pbes/tools/pbescegps.h"
#define BOOST_TEST_MODULE pbescegps_test
#include <boost/test/included/unit_test.hpp>

#include "mcrl2/data/parse.h"
#include "mcrl2/data/pos.h"
#include "mcrl2/pbes/detail/pbescegps_utilities.h"
#include "mcrl2/pbes/pbes.h"
#include "mcrl2/pbes/txt2pbes.h"
#include <sstream>

using namespace mcrl2;
using namespace pbes_system;
using namespace pbes_system::detail;

static bool run_cegps(const std::string& text, pbescegps_options options, abstract_param_state& final_state)
{
  pbes p = txt2pbes(text, false);
  pbescegps_iterator iterator;
  return iterator.run_cegps_algorithm(p, options, final_state);
}

// Return the set of still-abstracted parameter names for equation eq_name.
static std::set<std::string> abstracted_names(const abstract_param_state& state, const std::string& eq_name)
{
  std::set<std::string> names;
  auto it = state.W.find(core::identifier_string(eq_name));
  if (it != state.W.end())
  {
    for (const data::variable& v: it->second)
    {
      names.insert(std::string(v.name()));
    }
  }
  return names;
}

// Convenience overload that drops the final state.
static bool run_cegps(const std::string& text,
  pbescegps_options options,
  const std::string& eq_name,
  std::set<std::string>& result_names)
{
  abstract_param_state final_state;
  bool r = run_cegps(text, options, final_state);
  result_names = abstracted_names(final_state, eq_name);
  return r;
}

static pbescegps_options default_options()
{
  pbescegps_options opts;
  opts.rewrite_strategy = data::rewrite_strategy::jitty;
  opts.var_choice = var_choice_strategy::lhs;
  return opts;
}

BOOST_AUTO_TEST_CASE(test_approximation_timing_format)
{
  BOOST_CHECK_EQUAL(format_approximation_timing("under-approximation", 0.105), "under-approximation took 0.105s");
  BOOST_CHECK_EQUAL(format_approximation_timing("over-approximation", 0.0, true),
    "over-approximation took 0.000s (cached)");
  BOOST_CHECK_EQUAL(format_approximation_timing("over-approximation", 12.3456), "over-approximation took 12.346s");
}

BOOST_AUTO_TEST_CASE(test_round_timing_format)
{
  BOOST_CHECK_EQUAL(format_round_timing(1, 0.214), "round 1 took 0.214s");
  BOOST_CHECK_EQUAL(format_round_timing(10, 12.3456), "round 10 took 12.346s");
}

// Deterministic check that the rewriter prunes unused data equations.
BOOST_AUTO_TEST_CASE(test_used_data_equation_selector_prunes_unused_equations)
{
  const std::string data_text = "sort S = struct c1 | c2;\n"
                                "map used: S -> Bool;\n"
                                "    unused: S -> Bool;\n"
                                "eqn used(c1) = true;\n"
                                "    used(c2) = false;\n"
                                "    unused(c1) = true;\n"
                                "    unused(c2) = true;\n";

  const data::data_specification specification = data::parse_data_specification(data_text);

  std::set<data::function_symbol> context;
  for (const data::function_symbol& mapping: specification.user_defined_mappings())
  {
    if (std::string(mapping.name()) == "used")
    {
      context.insert(mapping);
    }
  }
  BOOST_REQUIRE_EQUAL(context.size(), 1u);

  const data::used_data_equation_selector selector
    = data::used_data_equation_selector(specification, context, std::set<data::variable>(), false);

  std::size_t used_equations = 0;
  std::size_t unused_equations = 0;
  for (const data::data_equation& equation: specification.user_defined_equations())
  {
    BOOST_REQUIRE(data::is_application(equation.lhs()));
    const data::data_expression& head = atermpp::down_cast<data::application>(equation.lhs()).head();
    BOOST_REQUIRE(data::is_function_symbol(head));
    const std::string name = atermpp::down_cast<data::function_symbol>(head).name();
    if (name == "used")
    {
      BOOST_CHECK(selector(equation));
      ++used_equations;
    }
    else if (name == "unused")
    {
      BOOST_CHECK(!selector(equation));
      ++unused_equations;
    }
  }
  BOOST_CHECK_EQUAL(used_equations, 2u);
  BOOST_CHECK_EQUAL(unused_equations, 2u);

  // The pruned rewriter cannot reduce an unused mapping.
  const data::data_expression used_term = data::parse_data_expression("used(c1)", specification);
  const data::data_expression unused_term = data::parse_data_expression("unused(c1)", specification);

  const data::rewriter pruned
    = construct_cegps_rewriter(specification, data::rewrite_strategy::jitty, context, std::set<data::variable>(), true);
  const data::rewriter unrestricted = construct_cegps_rewriter(specification,
    data::rewrite_strategy::jitty,
    context,
    std::set<data::variable>(),
    false);

  BOOST_CHECK(pruned(used_term) == data::sort_bool::true_());
  BOOST_CHECK(pruned(unused_term) == unused_term);
  BOOST_CHECK(unrestricted(unused_term) == data::sort_bool::true_());
}

// Globals are instantiated before the shared rewriter is built.
BOOST_AUTO_TEST_CASE(test_global_variables_are_instantiated_before_rewriting)
{
  pbes p = txt2pbes("glob b: Bool;\n"
                    "pbes\n"
                    "nu X = val(b) || X;\n"
                    "init X;\n",
    false);
  BOOST_REQUIRE_EQUAL(p.global_variables().size(), 1u);

  abstract_param_state state;
  pbescegps_iterator iterator;
  BOOST_CHECK(iterator.run_cegps_algorithm(p, default_options(), state));
  BOOST_CHECK(p.global_variables().empty());
}

namespace
{
// Receives the messages that are written through the mCRL2 logger, so that a
// test can assert on the exact lines produced by the refinement loop.
class capturing_output_policy : public log::output_policy
{
public:
  std::string text;

  void output(log::log_level_t, time_t, const std::string& msg, bool) override
  {
    text += msg;
  }
};

// Registers a capturing policy for the duration of a scope.
class scoped_output_policy
{
public:
  scoped_output_policy()
  {
    log::logger::register_output_policy(m_policy);
  }

  ~scoped_output_policy()
  {
    log::logger::unregister_output_policy(m_policy);
  }

  const capturing_output_policy& policy() const
  {
    return m_policy;
  }

private:
  capturing_output_policy m_policy;
};

// Redirects std::cerr for the duration of a scope. solve() writes its YAML
// timing block to std::cerr, bypassing the logger.
class scoped_cerr_capture
{
public:
  scoped_cerr_capture()
    : m_old(std::cerr.rdbuf(m_captured.rdbuf()))
  {}

  ~scoped_cerr_capture()
  {
    std::cerr.rdbuf(m_old);
  }

  std::string str() const
  {
    return m_captured.str();
  }

private:
  std::ostringstream m_captured;
  std::streambuf* m_old;
};
} // namespace

// The first parameter of the named equation.
static data::variable first_parameter(const pbes& p, const std::string& eq_name)
{
  const pbes_equation& eq = detail::find_equation_by_name(p, core::identifier_string(eq_name))->get();
  return atermpp::down_cast<data::variable>(*eq.variable().parameters().begin());
}

// A second solve of the same abstracted PBES is served from the solution cache,
// and the timing result has to say so.
BOOST_AUTO_TEST_CASE(test_cache_hit_is_reported)
{
  pbes p = txt2pbes("pbes nu X(n: Nat) = (val(n < 5)) && X(n + 1); init X(0);");
  pbescegps_options opts = default_options();
  opts.use_solution_cache = true;
  pbescegps_iterator iterator;
  iterator.initialize(p, opts);

  abstract_param_state state;
  state.add_abstracted_variable(p, core::identifier_string("X"), first_parameter(p, "X"));

  structure_graph first_graph;
  const auto [first_result, first_timing] = iterator.solve_approximation_cached(p, state, true, opts, first_graph);
  BOOST_CHECK(!first_timing.cached);
  BOOST_CHECK(first_timing.seconds >= 0.0);

  structure_graph second_graph;
  const auto [second_result, second_timing] = iterator.solve_approximation_cached(p, state, true, opts, second_graph);
  BOOST_CHECK(second_timing.cached);
  BOOST_CHECK_EQUAL(first_result, second_result);
  BOOST_CHECK_EQUAL(first_graph.extent(), second_graph.extent());
}

// --no-constelm must skip the constelm pass in the approximations, so a
// parameter that constelm would eliminate is still present afterwards.
BOOST_AUTO_TEST_CASE(test_no_constelm_keeps_parameters)
{
  pbes p = txt2pbes("pbes nu X(m: Nat, n: Nat) = val(n < 5) && X(m, 0); init X(0, 0);");
  pbescegps_options opts = default_options();
  pbescegps_iterator iterator;
  iterator.initialize(p, opts);

  abstract_param_state state;
  state.add_abstracted_variable(p, core::identifier_string("X"), first_parameter(p, "X"));

  const core::identifier_string equation_name("X");
  const pbes with_constelm = iterator.apply_abstraction_to_pbes(p, state, false, opts);
  BOOST_CHECK(iterator.compute_remaining_parameters(with_constelm).at(equation_name).empty());

  opts.no_constelm = true;
  const pbes without_constelm = iterator.apply_abstraction_to_pbes(p, state, false, opts);
  const auto without_constelm_parameters = iterator.compute_remaining_parameters(without_constelm);
  BOOST_REQUIRE_EQUAL(without_constelm_parameters.at(equation_name).size(), 1u);
  BOOST_CHECK_EQUAL(std::string(without_constelm_parameters.at(equation_name).front().name()), "n");
}

// A run that starts with nothing to abstract solves the original PBES; that
// solve has to be timed too, otherwise the most expensive part of the run is
// invisible.
BOOST_AUTO_TEST_CASE(test_final_solve_is_reported)
{
  scoped_output_policy output;
  log::scoped_reporting_level level(log::log_level_t::verbose);

  pbes p = txt2pbes("pbes nu X = true; init X;");
  abstract_param_state final_state;
  pbescegps_iterator iterator;
  BOOST_REQUIRE(iterator.run_cegps_algorithm(p, default_options(), final_state));

  BOOST_CHECK(output.policy().text.find("final solve took ") != std::string::npos);
}

// The refinement loop reports one line per approximation and one per round at
// verbose level.
BOOST_AUTO_TEST_CASE(test_refinement_reports_timing_at_verbose)
{
  scoped_output_policy output;
  log::scoped_reporting_level level(log::log_level_t::verbose);

  pbes p = txt2pbes("pbes nu X(b: Bool) = (val(b)) && X(!b); init X(true);");
  abstract_param_state final_state;
  pbescegps_iterator iterator;
  BOOST_CHECK(!iterator.run_cegps_algorithm(p, default_options(), final_state));

  const std::string& text = output.policy().text;
  BOOST_CHECK(text.find("under-approximation took ") != std::string::npos);
  BOOST_CHECK(text.find("round 1 took ") != std::string::npos);
}

// Nothing new is printed at the default (info) level.
BOOST_AUTO_TEST_CASE(test_refinement_reports_no_timing_at_info)
{
  scoped_output_policy output;

  pbes p = txt2pbes("pbes nu X(b: Bool) = (val(b)) && X(!b); init X(true);");
  abstract_param_state final_state;
  pbescegps_iterator iterator;
  BOOST_CHECK(!iterator.run_cegps_algorithm(p, default_options(), final_state));

  BOOST_CHECK(output.policy().text.find("under-approximation took ") == std::string::npos);
  BOOST_CHECK(output.policy().text.find("round 1 took ") == std::string::npos);
}

// solve() keeps its YAML timing block for direct callers such as pbesfindabs,
// and the refinement loop can switch it off in favour of the one-line report.
BOOST_AUTO_TEST_CASE(test_solve_timing_report_can_be_suppressed)
{
  log::scoped_reporting_level level(log::log_level_t::verbose);
  pbes p = txt2pbes("pbes nu X(n: Nat) = (val(n < 5)) && X(n + 1); init X(0);");
  pbescegps_options opts = default_options();
  opts.use_solution_cache = false;
  pbescegps_iterator iterator;
  iterator.initialize(p, opts);

  abstract_param_state state;
  state.add_abstracted_variable(p, core::identifier_string("X"), first_parameter(p, "X"));

  structure_graph reported_graph;
  std::string reported;
  {
    scoped_cerr_capture capture;
    iterator.solve_approximation_cached(p, state, true, opts, reported_graph);
    reported = capture.str();
  }
  BOOST_CHECK(reported.find("solving approximation") != std::string::npos);

  structure_graph suppressed_graph;
  std::string suppressed;
  {
    scoped_cerr_capture capture;
    iterator.solve_approximation_cached(p, state, true, opts, suppressed_graph, solve_timing::suppress);
    suppressed = capture.str();
  }
  BOOST_CHECK(suppressed.find("solving approximation") == std::string::npos);
}

BOOST_AUTO_TEST_CASE(test_remaining_parameter_cache_key_preserves_order)
{
  pbes first = txt2pbes("pbes nu X(a: Bool, b: Bool) = val(a); init X(false, true);");
  pbes reordered = txt2pbes("pbes nu X(b: Bool, a: Bool) = val(a); init X(true, false);");
  pbescegps_iterator iterator;

  const auto first_parameters = iterator.compute_remaining_parameters(first);
  const auto reordered_parameters = iterator.compute_remaining_parameters(reordered);
  const core::identifier_string equation_name("X");

  const std::set<data::variable> first_parameter_set(first_parameters.at(equation_name).begin(),
    first_parameters.at(equation_name).end());
  const std::set<data::variable> reordered_parameter_set(reordered_parameters.at(equation_name).begin(),
    reordered_parameters.at(equation_name).end());
  BOOST_CHECK(first_parameter_set == reordered_parameter_set);
  BOOST_CHECK(first_parameters.at(equation_name) != reordered_parameters.at(equation_name));
}

BOOST_AUTO_TEST_CASE(test_remaining_parameter_cache_key_preserves_equation_membership)
{
  pbes first = txt2pbes("pbes nu X(a: Bool, b: Bool) = val(a);"
                        "mu Y(a: Bool) = val(a);"
                        "init X(false, true);");
  pbes second = txt2pbes("pbes nu X(a: Bool) = val(a);"
                         "mu Y(a: Bool, b: Bool) = val(a);"
                         "init X(false);");
  pbescegps_iterator iterator;

  BOOST_CHECK(iterator.compute_remaining_parameters(first) != iterator.compute_remaining_parameters(second));
}

// nu equation, no transitions: nothing abstracted.
BOOST_AUTO_TEST_CASE(test_no_transitions)
{
  std::string text = "pbes nu X(a: Bool, b: Bool) = val(a);"
                     "init X(false, true);";
  std::set<std::string> abstracted;
  BOOST_CHECK(!run_cegps(text, default_options(), "X", abstracted));
  BOOST_CHECK((abstracted == std::set<std::string>{}));
}

// mu equation, no transitions: nothing abstracted.
BOOST_AUTO_TEST_CASE(test_mu_equation)
{
  std::string text = "pbes mu X(a: Bool, b: Bool) = val(a && b);"
                     "init X(true, true);";
  std::set<std::string> abstracted;
  BOOST_CHECK(run_cegps(text, default_options(), "X", abstracted));
  BOOST_CHECK((abstracted == std::set<std::string>{}));
}

// nu X self-transition on a: both params abstracted.
// X(false, true) = X(true, true) = true.
BOOST_AUTO_TEST_CASE(test_self_transition)
{
  std::string text = "pbes nu X(a: Bool, b: Bool) = (val(a) || X(!a, b));"
                     "init X(false, true);";
  std::set<std::string> abstracted;
  BOOST_CHECK(run_cegps(text, default_options(), "X", abstracted));
  BOOST_CHECK((abstracted == std::set<std::string>{"a", "b"}));
}

// Two equations: nu Z calls mu X0.
BOOST_AUTO_TEST_CASE(test_two_equations)
{
  std::string text = "pbes nu Z(a: Bool, b: Bool) = X0(a, b) && (val(a) || Z(!a, b));"
                     "mu X0(a: Bool, b: Bool) = val(a && b);"
                     "init Z(false, true);";
  abstract_param_state final_state;
  BOOST_CHECK(!run_cegps(text, default_options(), final_state));
  BOOST_CHECK((abstracted_names(final_state, "Z") == std::set<std::string>{"b"}));
  BOOST_CHECK((abstracted_names(final_state, "X0") == std::set<std::string>{"b"}));
}

// --var-choice=ruling.
BOOST_AUTO_TEST_CASE(test_var_choice_ruling)
{
  std::string text = "pbes nu X(a: Bool, b: Bool) = (val(a) || X(!a, b));"
                     "init X(false, true);";
  auto opts = default_options();
  opts.var_choice = var_choice_strategy::ruling;
  std::set<std::string> abstracted;
  BOOST_CHECK(run_cegps(text, opts, "X", abstracted));
}

// ruling + rules_ideal.
BOOST_AUTO_TEST_CASE(test_ruling_with_rules_ideal)
{
  std::string text = "pbes nu X(a: Bool, b: Bool) = (val(a) || X(!a, b));"
                     "init X(false, true);";
  auto opts = default_options();
  opts.var_choice = var_choice_strategy::ruling;
  opts.rules_ideal = true;
  std::set<std::string> abstracted;
  BOOST_CHECK(run_cegps(text, opts, "X", abstracted));
}

// --var-choice=count.
BOOST_AUTO_TEST_CASE(test_var_choice_count)
{
  std::string text = "pbes nu X(a: Bool, b: Bool) = (val(a) || X(!a, b));"
                     "init X(false, true);";
  auto opts = default_options();
  opts.var_choice = var_choice_strategy::count;
  std::set<std::string> abstracted;
  BOOST_CHECK(run_cegps(text, opts, "X", abstracted));
}

// --var-choice=rhs: both params abstracted.
BOOST_AUTO_TEST_CASE(test_var_choice_rhs)
{
  std::string text = "pbes nu X(a: Bool, b: Bool) = (val(a) || X(!a, b));"
                     "init X(false, true);";
  auto opts = default_options();
  opts.var_choice = var_choice_strategy::rhs;
  std::set<std::string> abstracted;
  BOOST_CHECK(run_cegps(text, opts, "X", abstracted));
  BOOST_CHECK((abstracted == std::set<std::string>{"a", "b"}));
}

// --var-choice=all: both params abstracted.
BOOST_AUTO_TEST_CASE(test_var_choice_all)
{
  std::string text = "pbes nu X(a: Bool, b: Bool) = (val(a) || X(!a, b));"
                     "init X(false, true);";
  auto opts = default_options();
  opts.var_choice = var_choice_strategy::all;
  std::set<std::string> abstracted;
  BOOST_CHECK(run_cegps(text, opts, "X", abstracted));
  BOOST_CHECK((abstracted == std::set<std::string>{"a", "b"}));
}

// Larger system: nu Z with multiple guarded self-transitions.
// Z(false, red) = Z(true, green) = Z(true, red) = true.
BOOST_AUTO_TEST_CASE(test_multiple_guarded_transitions)
{
  std::string text = "sort Colour = struct red | green;"
                     ""
                     "pbes nu Z(a: Bool, c: Colour) ="
                     "(val(a) || Z(!a, if(a, green, c))) &&"
                     "(val(!(c == green)) || Z(a, red));"
                     "init Z(false, red);";
  std::set<std::string> abstracted;
  BOOST_CHECK(run_cegps(text, default_options(), "Z", abstracted));
  BOOST_CHECK((abstracted == std::set<std::string>{"a", "c"}));
}

// Ruling relation: guard(a) changes a and c, so a rules c.
BOOST_AUTO_TEST_CASE(test_ruling_relation_mutual)
{
  std::string text = "sort Colour = struct red | green;"
                     ""
                     "pbes nu Z(a: Bool, c: Colour) ="
                     "(val(a) || Z(!a, if(a, green, c)));"
                     "init Z(false, red);";
  auto opts = default_options();
  opts.var_choice = var_choice_strategy::ruling;
  std::set<std::string> abstracted;
  BOOST_CHECK(run_cegps(text, opts, "Z", abstracted));
  BOOST_CHECK((abstracted == std::set<std::string>{"a", "c"}));
}

// Two equations with overlapping parameters.
// Y(false, false) = false.
BOOST_AUTO_TEST_CASE(test_two_equations_shared_params)
{
  std::string text = "pbes nu Y(a: Bool, b: Bool) = X(a, b) && (val(a) || Y(!a, b));"
                     "mu X(a: Bool, b: Bool) = val(b);"
                     "init Y(false, false);";
  abstract_param_state final_state;
  BOOST_CHECK(!run_cegps(text, default_options(), final_state));
  BOOST_CHECK((abstracted_names(final_state, "Y") == std::set<std::string>{}));
  BOOST_CHECK((abstracted_names(final_state, "X") == std::set<std::string>{}));
}

// Regression: the under-approximation may contain a PBES quantifier whose body was
// simplified by the abstraction. Pruning the data specification dropped the
// system-defined constructors of Nat, so the quantifier could no longer be
// enumerated and the structure graph solver threw an exception.
BOOST_AUTO_TEST_CASE(test_quantifiers_after_abstraction)
{
  const std::string text = R"pbes(pbes
mu X0 = ((!((!X2) && ((exists u:Nat.((val(u < 3)) || (val(false)))) && (!X3(false, true))))) || (X0)) && ((!(forall u:Nat.((val(u < 3)) && ((val(false)) || (val(false)))))) && (val(true)));
mu X1(n:Nat) = (forall w:Nat.((val(w < 3)) && (((exists u:Nat.((val(u < 3)) || (val(u < 3)))) || ((!(X2)) => (X0))) || (!(((val(n < 3)) || (val(false))) || (!X1(0))))))) && (val(n > 1));
nu X2 = (val(false)) || ((((!(val(true))) && (X1(1))) => (!X3(true, true))) => (((!(X2)) || (val(true))) => (val(true))));
nu X3(c:Bool, b:Bool) = (!(val(false))) => (((X1(1)) || ((!X2) => (val(c)))) || (((val(c)) => (val(false))) || (X0)));
init X0;
)pbes";
  pbes p = txt2pbes(text, false);
  algorithms::normalize(p);
  pbescegps_iterator iterator;
  abstract_param_state final_state;
  BOOST_CHECK(iterator.run_cegps_algorithm(p, default_options(), final_state));
  BOOST_CHECK((abstracted_names(final_state, "X3") == std::set<std::string>{"b", "c"}));
  BOOST_CHECK((abstracted_names(final_state, "X1") == std::set<std::string>{"n"}));
}

// Regression: the candidate PVI comparison in select_variable advanced the
// successor iterator for abstracted parameters as well, misaligning it with
// the candidate iterator; the prematurely exhausted successor iterator was
// then treated as a match, so every candidate matched and the guard of the
// unrelated first transition (!val(p)) drove the refinement instead of the
// guard of the transition chosen by the strategy (val(q)).
//
// The abstraction state leaves only n concrete, and the over-approximation
// strategy chooses the transition with n=7, so select_variable must match
// only the candidate with argument 7 for n and un-abstract q; p (a red
// herring that never resolves the over-approximation) must stay abstracted.
BOOST_AUTO_TEST_CASE(test_select_variable_strategy_alignment)
{
  std::string text = "pbes nu X(p: Bool, q: Bool, n: Nat) ="
                     "(val(p) || X(true, !q, 5))"
                     " && (val(q) && (X(true, !q, 7) || (X(true, !q, 9) && val(n < 5))));"
                     "init X(false, false, 0);";
  pbes p = txt2pbes(text);
  pbescegps_options opts = default_options();
  pbescegps_iterator iterator;
  iterator.initialize(p, opts);

  // Abstract p and q; only n stays concrete.
  abstract_param_state state;
  const pbes_equation& eq = detail::find_equation_by_name(p, core::identifier_string("X"))->get();
  const data::variable_list params = eq.variable().parameters();
  state.add_abstracted_variable(p, core::identifier_string("X"), atermpp::down_cast<data::variable>(*params.begin()));
  state.add_abstracted_variable(p,
    core::identifier_string("X"),
    atermpp::down_cast<data::variable>(*std::next(params.begin())));

  // Solve both approximations: the under-approximation is FALSE, the
  // over-approximation TRUE, so the refinement machinery is required.
  structure_graph under_graph;
  structure_graph over_graph;
  BOOST_CHECK(!iterator.solve_approximation_cached(p, state, false, opts, under_graph).first);
  BOOST_CHECK(iterator.solve_approximation_cached(p, state, true, opts, over_graph).first);

  // The FALSE vertex in the under-approximation mismatches its counterpart in
  // the over-approximation, so select_variable is reached immediately.
  pbes under_pbes = iterator.apply_abstraction_to_pbes(p, state, false, opts);
  pbes over_pbes = iterator.apply_abstraction_to_pbes(p, state, true, opts);
  data::rewriter datar(p.data(), opts.rewrite_strategy);
  ruling_relation_type ruling;
  pbescegps_refine_strategies refine;
  detail::structure_graph_refinement_graph under_view(under_graph);
  detail::structure_graph_refinement_graph over_view(over_graph);
  BOOST_CHECK(
    refine.refine_using_strategies(p, under_pbes, over_pbes, state, opts, under_view, over_view, datar, ruling));
  BOOST_CHECK((abstracted_names(state, "X") == std::set<std::string>{"p"}));
}

// Regression: step_decorations must walk through an intermediate conjunction
// (Y(true) && Z) to reach Z and un-abstract c there, instead of casting the
// intermediate formula to a propositional variable instantiation.
BOOST_AUTO_TEST_CASE(test_step_decorations_intermediate_vertex)
{
  std::string text = "pbes nu X(b: Bool, c: Bool) = (Y(b) && Z(c)) || (Y(c) && Z(b));"
                     "mu Y(b: Bool) = val(b);"
                     "nu Z(c: Bool) = val(c);"
                     "init X(true, false);";
  pbes p = txt2pbes(text);
  pbescegps_options opts = default_options();
  pbescegps_iterator iterator;
  iterator.initialize(p, opts);

  // Every equation is concrete, except for parameter c of Z.
  abstract_param_state state;
  for (const pbes_equation& equation: p.equations())
  {
    state.I[equation.variable().name()] = std::set<std::size_t>();
    state.W[equation.variable().name()] = std::set<data::variable>();
  }
  const pbes_equation& eq = detail::find_equation_by_name(p, core::identifier_string("Z"))->get();
  state.add_abstracted_variable(p,
    core::identifier_string("Z"),
    atermpp::down_cast<data::variable>(eq.variable().parameters().front()));

  structure_graph under_graph;
  structure_graph over_graph;
  BOOST_CHECK(!iterator.solve_approximation_cached(p, state, false, opts, under_graph).first);
  BOOST_CHECK(iterator.solve_approximation_cached(p, state, true, opts, over_graph).first);

  pbes under_pbes = iterator.apply_abstraction_to_pbes(p, state, false, opts);
  pbes over_pbes = iterator.apply_abstraction_to_pbes(p, state, true, opts);
  data::rewriter datar(p.data(), opts.rewrite_strategy);
  ruling_relation_type ruling;
  pbescegps_refine_strategies refine;
  detail::structure_graph_refinement_graph under_view(under_graph);
  detail::structure_graph_refinement_graph over_view(over_graph);

  // The strategy of X goes through the intermediate conjunction Y(true) && Z.
  const structure_graph::vertex& initial_vertex = under_graph.find_vertex(under_graph.initial_vertex());
  BOOST_REQUIRE(initial_vertex.strategy != undefined_vertex());
  BOOST_CHECK(!is_propositional_variable_instantiation(under_graph.find_vertex(initial_vertex.strategy).formula()));

  BOOST_CHECK(
    refine.refine_using_strategies(p, under_pbes, over_pbes, state, opts, under_view, over_view, datar, ruling));
  // Reaching Z (and un-abstracting c) proves the walk did not stop at Y(true) && Z.
  BOOST_CHECK((abstracted_names(state, "Z") == std::set<std::string>{}));
}

// Regression: the edge phase must traverse an intermediate vertex and continue
// to the next transition. The under strategy path is X -> Y(true) && Z -> Z -> Y;
// the decorations match, so step_decorations does not refine, and step_edges
// must walk through the intermediate to compare the Z -> Y edge.
BOOST_AUTO_TEST_CASE(test_step_edges_intermediate_vertex)
{
  const std::string text = "pbes nu X(b: Bool, c: Bool) = (Y(b) && Z(c)) || (Y(c) && Z(b));"
                           "mu Y(b: Bool) = val(b);"
                           "nu Z(c: Bool) = val(c);"
                           "init X(true, false);";
  pbes p = txt2pbes(text);
  pbescegps_options opts = default_options();
  pbescegps_iterator iterator;
  iterator.initialize(p, opts);

  abstract_param_state state;
  for (const pbes_equation& equation: p.equations())
  {
    state.I[equation.variable().name()] = std::set<std::size_t>();
    state.W[equation.variable().name()] = std::set<data::variable>();
  }
  const pbes_equation& eq = detail::find_equation_by_name(p, core::identifier_string("Z"))->get();
  state.add_abstracted_variable(p,
    core::identifier_string("Z"),
    atermpp::down_cast<data::variable>(eq.variable().parameters().front()));

  const data::data_expression_list x_args = data::make_data_expression_list(
    std::vector<data::data_expression>{data::sort_bool::true_(), data::sort_bool::false_()});
  const data::data_expression_list y_args
    = data::make_data_expression_list(std::vector<data::data_expression>{data::sort_bool::true_()});
  const data::data_expression_list z_args;
  const propositional_variable_instantiation x("X", x_args);
  const propositional_variable_instantiation y("Y", y_args);
  const propositional_variable_instantiation z("Z", z_args);

  // Under: X -> (Y && Z) -> Z -> Y, with matching decorations in the over graph.
  structure_graph under_graph;
  detail::manual_structure_graph_builder under_builder(under_graph);
  under_builder.m_vertices.emplace_back(x,
    structure_graph::decoration_type::d_none,
    0,
    std::vector<structure_graph::index_type>{},
    std::vector<structure_graph::index_type>{1},
    1);
  under_builder.m_vertices.emplace_back(and_(x, z),
    structure_graph::decoration_type::d_conjunction,
    0,
    std::vector<structure_graph::index_type>{},
    std::vector<structure_graph::index_type>{2},
    2);
  under_builder.m_vertices.emplace_back(z,
    structure_graph::decoration_type::d_none,
    0,
    std::vector<structure_graph::index_type>{},
    std::vector<structure_graph::index_type>{3},
    3);
  under_builder.m_vertices.emplace_back(y,
    structure_graph::decoration_type::d_true,
    1,
    std::vector<structure_graph::index_type>{},
    std::vector<structure_graph::index_type>{},
    undefined_vertex());
  under_builder.set_initial_state(0);
  under_builder.finalize();

  // Over: X, Z and Y with the same decorations, but no Z -> Y edge.
  structure_graph over_graph;
  detail::manual_structure_graph_builder over_builder(over_graph);
  over_builder.m_vertices.emplace_back(x, structure_graph::decoration_type::d_none, 0);
  over_builder.m_vertices.emplace_back(z, structure_graph::decoration_type::d_none, 0);
  over_builder.m_vertices.emplace_back(y, structure_graph::decoration_type::d_true, 1);
  over_builder.set_initial_state(0);
  over_builder.finalize();

  pbes under_pbes = iterator.apply_abstraction_to_pbes(p, state, false, opts);
  pbes over_pbes = iterator.apply_abstraction_to_pbes(p, state, true, opts);
  data::rewriter datar(p.data(), opts.rewrite_strategy);
  ruling_relation_type ruling;
  pbescegps_refine_strategies refine;
  detail::structure_graph_refinement_graph under_view(under_graph);
  detail::structure_graph_refinement_graph over_view(over_graph);
  BOOST_CHECK(
    refine.refine_using_strategies(p, under_pbes, over_pbes, state, opts, under_view, over_view, datar, ruling));
  // Refining Z is only reachable by the edge phase after it followed the
  // intermediate vertex, since the decorations all match.
  BOOST_CHECK((abstracted_names(state, "Z") == std::set<std::string>{}));
}

// Regression (found by random testing): step_decorations and step_edges reached
// intermediate formulae such as X2 && X3 and cast them to propositional variable
// instantiations.
BOOST_AUTO_TEST_CASE(test_refinement_intermediate_vertices_random)
{
  std::string text
    = "pbes\n"
      "nu X0(c:Bool, b:Bool) = ((((val(true)) => ((X0(c, false)) => (val(c)))) => (X2(true, 1))) || ((val(b)) && "
      "(val(b)))) && (X1(b, 1));\n"
      "nu X1(c:Bool, m:Nat) = (((!X2(m < 3, 0)) => (val(m > 1))) && ((!X3(m < 3, m > 0)) => (val(m > 1)))) || "
      "(!(((val(c)) => (!X1(m > 1, 1))) || (val(false))));\n"
      "mu X2(b:Bool, n:Nat) = (((!(X2(n > 0, n + 1))) && (forall w:Nat.((val(w < 3)) && (val(n > 0))))) => "
      "((((!(val(false))) && (X3(false, n < 2))) && (val(n < 2))) || (val(false)))) || (X1(true, 0));\n"
      "mu X3(c:Bool, b:Bool) = (((val(false)) => ((exists t:Nat.((val(t < 3)) || (!X2(false, t + 1)))) && (!X3(b, "
      "false)))) => (val(c))) && ((exists w:Nat.((val(w < 3)) || (val(false)))) || (forall t:Nat.((val(t < 3)) && "
      "((val(c)) => (X0(t > 1, t < 3))))));\n"
      "init X0(true, true);\n";
  pbes p = txt2pbes(text);
  algorithms::normalize(p);
  pbescegps_iterator iterator;
  BOOST_CHECK(iterator.run_cegps_algorithm(p, default_options()));
}

// A refinement graph given by hand. find_matching_vertex always returns the
// configured index, so the matching vertex may belong to an equation that does
// not exist in the approximation PBES (as happens with symbolic structure graphs
// when simplification removes an equation).
class fixed_refinement_graph : public detail::refinement_graph
{
public:
  std::vector<detail::refinement_vertex> vertices;
  index_type matching_index = 0;
  mutable std::vector<detail::fixed_parameters> matching_calls;

  bool is_empty() const override
  {
    return vertices.empty();
  }

  void print(std::ostream& out, std::size_t) const override
  {
    out << "fixed refinement graph with " << vertices.size() << " vertices";
  }

  index_type initial_vertex() const override
  {
    return 0;
  }

  const detail::refinement_vertex& find_vertex(index_type u) const override
  {
    return vertices.at(u);
  }

  std::set<core::identifier_string> equation_names() const override
  {
    return {core::identifier_string("X")};
  }

  bool has_edge(index_type, index_type) const override
  {
    return false;
  }

  index_type find_matching_vertex(const core::identifier_string&,
    const detail::fixed_parameters& fixed_positions) const override
  {
    matching_calls.push_back(fixed_positions);
    return matching_index;
  }
};

// Regression: select_variable looked up the equation of the matching vertex with
// map::at, which throws std::out_of_range when that equation is not part of the
// over-approximation PBES. The lookup must tolerate this and refinement must still
// make progress.
BOOST_AUTO_TEST_CASE(test_select_variable_matching_equation_missing_from_approximation)
{
  std::string text = "pbes nu X(p: Bool, q: Bool, n: Nat) ="
                     "(val(p) || X(true, !q, 5))"
                     " && (val(q) && (X(true, !q, 7) || (X(true, !q, 9) && val(n < 5))));"
                     "init X(false, false, 0);";
  pbes p = txt2pbes(text);
  pbescegps_options opts = default_options();
  pbescegps_iterator iterator;
  iterator.initialize(p, opts);

  abstract_param_state state;
  const pbes_equation& eq = detail::find_equation_by_name(p, core::identifier_string("X"))->get();
  const data::variable_list params = eq.variable().parameters();
  state.add_abstracted_variable(p, core::identifier_string("X"), atermpp::down_cast<data::variable>(*params.begin()));
  state.add_abstracted_variable(p,
    core::identifier_string("X"),
    atermpp::down_cast<data::variable>(*std::next(params.begin())));

  // Under-approximation: a FALSE vertex for X. Over-approximation: its matching
  // vertex is an equation Z that is not in the approximation PBES.
  detail::refinement_vertex under_vertex;
  under_vertex.m_formula = p.initial_state();
  under_vertex.decoration = structure_graph::decoration_type::d_false;
  under_vertex.rank = 0;
  fixed_refinement_graph under_graph;
  under_graph.vertices.push_back(under_vertex);

  detail::refinement_vertex over_x_vertex;
  over_x_vertex.m_formula = p.initial_state();
  over_x_vertex.decoration = structure_graph::decoration_type::d_true;
  over_x_vertex.rank = 0;
  detail::refinement_vertex over_z_vertex;
  over_z_vertex.m_formula
    = propositional_variable_instantiation(core::identifier_string("Z"), data::data_expression_list());
  over_z_vertex.decoration = structure_graph::decoration_type::d_true;
  over_z_vertex.rank = 0;
  fixed_refinement_graph over_graph;
  over_graph.vertices = {over_x_vertex, over_z_vertex};
  over_graph.matching_index = 1;

  pbes under_pbes = iterator.apply_abstraction_to_pbes(p, state, false, opts);
  pbes over_pbes = iterator.apply_abstraction_to_pbes(p, state, true, opts);
  data::rewriter datar(p.data(), opts.rewrite_strategy);
  ruling_relation_type ruling;
  pbescegps_refine_strategies refine;
  BOOST_CHECK(
    refine.refine_using_strategies(p, under_pbes, over_pbes, state, opts, under_graph, over_graph, datar, ruling));
  BOOST_CHECK(abstracted_names(state, "X").size() < 2);
}

// Checks that two structure graphs have the same vertices and edges.
static void check_equal_structure_graph(const structure_graph& a, const structure_graph& b)
{
  BOOST_REQUIRE_EQUAL(a.extent(), b.extent());
  BOOST_CHECK_EQUAL(a.initial_vertex(), b.initial_vertex());
  BOOST_CHECK_EQUAL(a.exclude(), b.exclude());
  for (structure_graph::index_type i = 0; i < a.extent(); ++i)
  {
    const structure_graph::vertex& va = a.find_vertex(i);
    const structure_graph::vertex& vb = b.find_vertex(i);
    BOOST_CHECK(va.formula() == vb.formula());
    BOOST_CHECK_EQUAL(static_cast<int>(va.decoration), static_cast<int>(vb.decoration));
    BOOST_CHECK_EQUAL(va.rank, vb.rank);
    BOOST_CHECK_EQUAL(va.strategy, vb.strategy);
    BOOST_CHECK(va.successors == vb.successors);

    // The predecessor order is not preserved by the reconstruction, only the set.
    std::vector<structure_graph::index_type> pred_a = va.predecessors;
    std::vector<structure_graph::index_type> pred_b = vb.predecessors;
    std::sort(pred_a.begin(), pred_a.end());
    std::sort(pred_b.begin(), pred_b.end());
    BOOST_CHECK(pred_a == pred_b);
  }
}

// The binary format must round-trip the approximation structure graphs.
BOOST_AUTO_TEST_CASE(test_structure_graph_binary_round_trip)
{
  std::string text = "pbes nu X(p: Bool, q: Bool, n: Nat) ="
                     "(val(p) || X(true, !q, 5))"
                     " && (val(q) && (X(true, !q, 7) || (X(true, !q, 9) && val(n < 5))));"
                     "init X(false, false, 0);";
  pbes p = txt2pbes(text);
  pbescegps_options opts = default_options();
  pbescegps_iterator iterator;
  iterator.initialize(p, opts);

  // Abstract p and q so that both approximations contain a strategy.
  abstract_param_state state;
  const pbes_equation& eq = detail::find_equation_by_name(p, core::identifier_string("X"))->get();
  const data::variable_list params = eq.variable().parameters();
  state.add_abstracted_variable(p, core::identifier_string("X"), atermpp::down_cast<data::variable>(*params.begin()));
  state.add_abstracted_variable(p,
    core::identifier_string("X"),
    atermpp::down_cast<data::variable>(*std::next(params.begin())));

  structure_graph under_graph;
  structure_graph over_graph;
  BOOST_CHECK(!iterator.solve_approximation_cached(p, state, false, opts, under_graph).first);
  BOOST_CHECK(iterator.solve_approximation_cached(p, state, true, opts, over_graph).first);

  const std::string filename = (std::filesystem::temp_directory_path() / "pbescegps_sgraph_test.bin").string();

  save_structure_graph(under_graph, filename);
  check_equal_structure_graph(under_graph, load_structure_graph(filename));

  save_structure_graph(over_graph, filename);
  check_equal_structure_graph(over_graph, load_structure_graph(filename));

  std::filesystem::remove(filename);
}

// A data function symbol must keep its sort across the round trip, otherwise
// pp() prints encoded numbers such as Pos values in their internal form.
#ifdef MCRL2_ENABLE_MACHINENUMBERS
BOOST_AUTO_TEST_CASE(test_structure_graph_binary_keeps_function_symbol_sort)
{
  structure_graph G;
  detail::manual_structure_graph_builder builder(G);
  const data::data_expression pos_one = data::sort_pos::most_significant_digit(data::sort_machine_word::one_word());
  builder.m_vertices.emplace_back(propositional_variable_instantiation("X",
                                    data::make_data_expression_list(std::vector<data::data_expression>{pos_one})),
    structure_graph::decoration_type::d_none,
    0);
  builder.set_initial_state(0);
  builder.finalize();

  std::ostringstream before;
  before << G;

  const std::string filename = (std::filesystem::temp_directory_path() / "pbescegps_sgraph_symbol_test.bin").string();
  save_structure_graph(G, filename);
  structure_graph loaded = load_structure_graph(filename);
  std::filesystem::remove(filename);

  std::ostringstream after;
  after << loaded;
  BOOST_CHECK_EQUAL(before.str(), after.str());
}
#endif

#ifdef MCRL2_ENABLE_SYLVAN
BOOST_AUTO_TEST_CASE(test_lazy_symbolic_reachability_options)
{
  pbescegps_options opts;
  opts.solve_symbolic_lazy = true;
  opts.rewrite_strategy = data::rewrite_strategy::jitty_prover;

  symbolic_reachability_options reach = lazy_symbolic_reachability_options(opts);
  BOOST_CHECK(reach.rewrite_strategy == data::rewrite_strategy::jitty_prover);
  BOOST_CHECK(reach.compute_strategy);

  opts.solve_symbolic_args = "-rjitty --max-iterations=7 --solve-strategy=2 --cached";
  reach = lazy_symbolic_reachability_options(opts);
  BOOST_CHECK(reach.rewrite_strategy == data::rewrite_strategy::jitty);
  BOOST_CHECK_EQUAL(reach.max_iterations, 7u);
  BOOST_CHECK_EQUAL(reach.solve_strategy, 2u);
  BOOST_CHECK(reach.cached);
  BOOST_CHECK(reach.compute_strategy);

  opts.solve_symbolic_args = "--solve-strategy=5";
  reach = lazy_symbolic_reachability_options(opts);
  BOOST_CHECK_EQUAL(reach.solve_strategy, 0u);

  opts.solve_symbolic_args = "--file=example.lps";
  BOOST_CHECK_THROW(lazy_symbolic_reachability_options(opts), mcrl2::runtime_error);

  // The enumeration limit is process-global, so it must be set on pbescegps itself.
  opts.solve_symbolic_args = "-Q0";
  BOOST_CHECK_THROW(lazy_symbolic_reachability_options(opts), mcrl2::runtime_error);

  // The rewriter is shared in-process and built by pbescegps itself.
  opts.solve_symbolic_args = "-u";
  BOOST_CHECK_THROW(lazy_symbolic_reachability_options(opts), mcrl2::runtime_error);
}

BOOST_AUTO_TEST_CASE(test_lazy_shared_rewriter_data_specification)
{
  const std::string text = "pbes nu Y(a: Bool) = val(a) || Y(!a); init Y(false);";
  for (var_choice_strategy var_choice: {var_choice_strategy::lhs, var_choice_strategy::ruling})
  {
    pbes p = txt2pbes(text, false);
    pbescegps_options options = default_options();
    options.solve_symbolic_lazy = true;
    options.var_choice = var_choice;
    const symbolic_reachability_options reach_options = lazy_symbolic_reachability_options(options);
    const data::data_specification data_spec = make_lazy_symbolic_rewriter_setup(p, options, reach_options).data;
    const data::basic_sort propvar_sort("PropositionalVariable");
    const data::function_symbol y("Y", propvar_sort);
    const data::rewriter rewriter(data_spec, data::rewrite_strategy::jitty);

    for (const data::function_symbol& constructor: data_spec.constructors(propvar_sort))
    {
      const data::data_expression equality
        = data::parse_data_expression(data::pp(y) + " == " + data::pp(constructor), data_spec);
      BOOST_CHECK_EQUAL(rewriter(equality) == data::sort_bool::true_(), constructor == y);
    }
  }
}

// Refinement looks up vertices by positions into the solved graph's argument list.
// When pbes2srf introduces an auxiliary equation with a quantified parameter, that
// parameter participates in the unified parameter order and can shift the positions
// of data parameters. Verify that refinement uses positions in the actual post-SRF
// order instead of a reconstruction from the approximation PBES.
BOOST_AUTO_TEST_CASE(test_symbolic_refinement_uses_post_srf_parameter_positions)
{
  const std::string text = R"pbes(pbes
nu A(a: Bool) = B(true, a) && (exists q: Bool. (B(true, q) && B(true, !q)));
nu B(c: Bool, d: Bool) = val(d) || B(c, !d);
init A(true);
)pbes";
  pbes p = txt2pbes(text, false);
  algorithms::normalize(p);

  pbescegps_options options = default_options();
  options.solve_symbolic = true;
  pbescegps_iterator iterator;
  iterator.initialize(p, options);

  // Abstract everything except B.d, so B.d is a common parameter that
  // refinement has to match by position.
  abstract_param_state state;
  for (const pbes_equation& equation: p.equations())
  {
    for (const data::variable& parameter: equation.variable().parameters())
    {
      state.add_abstracted_variable(p, equation.variable().name(), parameter);
    }
  }
  const data::variable b_d = atermpp::as_vector(
    detail::find_equation_by_name(p, core::identifier_string("B"))->get().variable().parameters())[1];
  state.remove_abstracted_variable(p, core::identifier_string("B"), b_d);

  pbes under_pbes = iterator.apply_abstraction_to_pbes(p, state, false, options);
  pbes over_pbes = iterator.apply_abstraction_to_pbes(p, state, true, options);

  // The solved symbolic graph lists its arguments in the post-SRF unified order.
  const srf_pbes srf = detail::make_srf_pbes(under_pbes, lazy_symbolic_reachability_options(options));
  const std::vector<data::variable> actual_order = atermpp::as_vector(srf.equations().front().variable().parameters());
  const auto actual_d_it = std::find(actual_order.begin(), actual_order.end(), b_d);
  BOOST_REQUIRE(actual_d_it != actual_order.end());
  const std::size_t actual_d_index = static_cast<std::size_t>(std::distance(actual_order.begin(), actual_d_it));

  std::vector<data::data_expression> arguments;
  arguments.reserve(actual_order.size());
  for (std::size_t i = 0; i < actual_order.size(); ++i)
  {
    arguments.push_back(i % 2 == 0 ? data::sort_bool::true_() : data::sort_bool::false_());
  }
  const propositional_variable_instantiation b_pvi(core::identifier_string("B"),
    data::make_data_expression_list(arguments));

  detail::refinement_vertex under_vertex;
  under_vertex.m_formula = b_pvi;
  under_vertex.decoration = structure_graph::decoration_type::d_false;
  under_vertex.rank = 0;
  fixed_refinement_graph under_graph;
  under_graph.vertices.push_back(under_vertex);

  detail::refinement_vertex over_vertex = under_vertex;
  over_vertex.decoration = structure_graph::decoration_type::d_true;
  fixed_refinement_graph over_graph;
  over_graph.vertices.push_back(over_vertex);
  over_graph.matching_index = 0;

  data::rewriter datar(p.data(), options.rewrite_strategy);
  ruling_relation_type ruling;
  pbescegps_refine_strategies refine;
  refine.refine_using_strategies(p, under_pbes, over_pbes, state, options, under_graph, over_graph, datar, ruling);

  BOOST_REQUIRE(!over_graph.matching_calls.empty());
  bool saw_actual_position = false;
  for (const detail::fixed_parameters& call: over_graph.matching_calls)
  {
    for (const auto& [position, value]: call)
    {
      (void)value;
      saw_actual_position = saw_actual_position || position == actual_d_index;
    }
  }
  BOOST_CHECK_MESSAGE(saw_actual_position,
    "refinement did not query the actual post-SRF position " << actual_d_index << " of parameter " << b_d);
}

// Regression: a non-simple existential quantifier in a PBES body makes pbes2srf
// introduce an auxiliary equation whose parameters include the quantified
// variables. Refinement must still reach the same verdict and un-abstract the
// same parameters with the explicit and lazy symbolic backends.
TASK_DECL_0(bool, pbescegps_lazy_quantified_test_task);
#define pbescegps_lazy_quantified_test_task() RUN(pbescegps_lazy_quantified_test_task)

TASK_IMPL_0(bool, pbescegps_lazy_quantified_test_task)
{
  const std::string text = R"pbes(pbes
nu A(a: Bool, b: Bool) =
  B(a, b) && (val(a) || A(!a, b))
  && (exists c: Bool. (B(a, c) && B(a, !c)));
mu B(a: Bool, d: Bool) = val(a && d);
init A(false, true);
)pbes";

  auto run = [&text](pbescegps_options options, abstract_param_state& state)
  {
    pbes p = txt2pbes(text, false);
    algorithms::normalize(p);
    pbescegps_iterator iterator;
    return iterator.run_cegps_algorithm(p, options, state);
  };

  // Check that the quantifier really adds an auxiliary parameter `c` to the
  // post-SRF parameter lists, otherwise this test does not cover the intended
  // situation.
  {
    pbes p = txt2pbes(text, false);
    pbescegps_options options = default_options();
    options.solve_symbolic_lazy = true;
    const symbolic_reachability_options reach_options = lazy_symbolic_reachability_options(options);
    const srf_pbes srf = detail::make_srf_pbes(p, reach_options);
    bool found_quantified_parameter = false;
    for (const srf_equation& equation: srf.equations())
    {
      for (const data::variable& parameter: equation.variable().parameters())
      {
        found_quantified_parameter = found_quantified_parameter || std::string(parameter.name()) == "c";
      }
    }
    BOOST_CHECK(found_quantified_parameter);
  }

  abstract_param_state explicit_state;
  BOOST_CHECK(!run(default_options(), explicit_state));

  abstract_param_state lazy_state;
  pbescegps_options lazy_options = default_options();
  lazy_options.solve_symbolic_lazy = true;
  BOOST_CHECK(!run(lazy_options, lazy_state));

  for (const std::string& equation: {"A", "B"})
  {
    BOOST_TEST_CONTEXT("equation " << equation)
    {
      BOOST_CHECK(abstracted_names(explicit_state, equation) == abstracted_names(lazy_state, equation));
    }
  }
  return true;
}

BOOST_AUTO_TEST_CASE(test_lazy_refinement_with_quantified_parameters)
{
  lace_start(1, 0);
  sylvan::sylvan_set_limits(256 * 1024 * 1024, 1, 4);
  sylvan::sylvan_init_package();
  sylvan::sylvan_init_ldd();
  sylvan::ldds::initialise();

  pbescegps_lazy_quantified_test_task();

  sylvan::sylvan_quit();
  lace_stop();
}

// --solve-symbolic-args is tokenised like a shell, so quoted values keep their
// spaces but lose the quotes, and backslashes escape the next character.
BOOST_AUTO_TEST_CASE(test_tokenize_solve_symbolic_args)
{
  const std::vector<std::string> quoted = tokenize_solve_symbolic_args("--groups='0; 1' --reorder=\"0 1 2\"");
  BOOST_REQUIRE_EQUAL(quoted.size(), 2);
  BOOST_CHECK_EQUAL(quoted[0], "--groups=0; 1");
  BOOST_CHECK_EQUAL(quoted[1], "--reorder=0 1 2");

  const std::vector<std::string> escaped = tokenize_solve_symbolic_args("--groups=0\\ 1 --x=a\\ b");
  BOOST_REQUIRE_EQUAL(escaped.size(), 2);
  BOOST_CHECK_EQUAL(escaped[0], "--groups=0 1");
  BOOST_CHECK_EQUAL(escaped[1], "--x=a b");

  // Adjacent quoted and unquoted text form one token; empty quotes survive.
  const std::vector<std::string> adjacent = tokenize_solve_symbolic_args(R"(--x=a'b c'"d" "")");
  BOOST_REQUIRE_EQUAL(adjacent.size(), 2);
  BOOST_CHECK_EQUAL(adjacent[0], "--x=ab cd");
  BOOST_CHECK_EQUAL(adjacent[1], "");

  // A backslash-escaped quote is literal, as in a shell.
  const std::vector<std::string> literal = tokenize_solve_symbolic_args("--x=\\'a\\'");
  BOOST_REQUIRE_EQUAL(literal.size(), 1);
  BOOST_CHECK_EQUAL(literal[0], "--x='a'");
}
#endif

// Author(s): Jeroen Keiren, mCRL2 team
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file lts_test.cpp
/// \brief Add your file description here.

#ifndef MCRL2_WITH_GARBAGE_COLLECTION
#define MCRL2_WITH_GARBAGE_COLLECTION
#endif

#define BOOST_TEST_MODULE lps2lts_test
#include <boost/test/included/unit_test.hpp>

#include "mcrl2/data/detail/rewrite_strategies.h"
#include "mcrl2/lps/is_stochastic.h"
#include "mcrl2/lps/parse.h"
#include "mcrl2/lts/state_space_generator.h"
#include "mcrl2/lts/stochastic_lts_builder.h"
#include "mcrl2/utilities/configuration.h"
#include "mcrl2/utilities/logger.h"
#include "mcrl2/utilities/test_utilities.h"

#include <algorithm>
#include <regex>

using namespace mcrl2;
using namespace mcrl2::lps;

template <bool Stochastic, bool Timed, typename Specification, typename LTSBuilder>
void generate_state_space(const Specification& lpsspec, LTSBuilder& builder, const std::string& output_filename, const lps::explorer_options& options)
{
  data::rewriter rewr = lps::construct_rewriter(lpsspec, options.rewrite_strategy, options.remove_unused_rewrite_rules);
  lps::explorer<Stochastic, Timed, Specification> explorer(lpsspec, options, rewr);
  lts::state_space_generator<Stochastic, Timed, Specification> generator(lpsspec, options, explorer);
  generator.explore(builder);
  builder.save(output_filename);
}

std::string file_extension(lts::lts_type output_format)
{
  switch (output_format)
  {
    case lts::lts_type::lts_lts: return ".lts";
    case lts::lts_type::lts_aut: return ".aut";
    case lts::lts_type::lts_fsm: return ".fsm";
    case lts::lts_type::lts_dot: return ".dot";
    default: throw mcrl2::runtime_error("unsupported format");
  }
}

void run_generatelts(
  const lps::stochastic_specification& stochastic_lpsspec,
  data::rewrite_strategy rstrategy,
  lps::exploration_strategy estrategy,
  lts::lts_type output_format,
  const std::string& outputfile,
  const std::string& priority_action,
  bool use_projections,
  std::size_t number_of_threads
)
{
  lps::explorer_options options;
  options.use_projections = use_projections;
  options.number_of_threads = number_of_threads;
  options.trace_prefix = "lps2lts_test";
  // Leave the confluence options at their defaults when no priority action is given, as a caller that
  // does not ask for confluence reduction would.
  if (!priority_action.empty())
  {
    options.confluence = true;
    options.confluence_action = priority_action;
  }
  options.rewrite_strategy = rstrategy;
  options.search_strategy = estrategy;
  options.save_at_end = true;

  bool is_timed = stochastic_lpsspec.process().has_time();

  if (lps::is_stochastic(stochastic_lpsspec))
  {
    auto builder = create_stochastic_lts_builder(stochastic_lpsspec, options, output_format);
    if (is_timed)
    {
      generate_state_space<true, true>(stochastic_lpsspec, *builder, outputfile, options);
    }
    else
    {
      generate_state_space<true, false>(stochastic_lpsspec, *builder, outputfile, options);
    }
  }
  else
  {
    lps::specification lpsspec = lps::remove_stochastic_operators(stochastic_lpsspec);
    auto builder = create_lts_builder(lpsspec, options, output_format);
    if (is_timed)
    {
      generate_state_space<false, true>(lpsspec, *builder, outputfile, options);
    }
    else
    {
      generate_state_space<false, false>(lpsspec, *builder, outputfile, options);
    }
  }
}

template <typename LTSType>
void check_lts(
  const std::string& format,
  const lps::stochastic_specification& stochastic_lpsspec,
  data::rewrite_strategy rstrategy,
  lps::exploration_strategy estrategy,
  std::size_t expected_states,
  std::size_t expected_transitions,
  std::size_t expected_labels,
  const std::string& priority_action = "",
  bool use_projections = false,
  std::size_t number_of_threads = 1
)
{
  std::cerr << "Translating LPS to LTS with exploration strategy " << estrategy << ", rewrite strategy " << rstrategy << ", " << number_of_threads << " thread(s)." << std::endl;
  std::cerr << format << " FORMAT\n";
  LTSType result;
  lts::lts_type output_format = result.type();
  std::string outputfile = static_cast<std::string>(boost::unit_test::framework::current_test_case().p_name) + ".generatelts" + file_extension(output_format);
  run_generatelts(stochastic_lpsspec, rstrategy, estrategy, output_format, outputfile, priority_action, use_projections, number_of_threads);
  result.load(outputfile);

  BOOST_CHECK_EQUAL(result.num_states(), expected_states);
  BOOST_CHECK_EQUAL(result.num_transitions(), expected_transitions);
  BOOST_CHECK_EQUAL(result.num_action_labels(), expected_labels);

  std::remove(outputfile.c_str());
}

static void check_lps2lts_specification(const std::string& specification,
                                        const std::size_t expected_states,
                                        const std::size_t expected_transitions,
                                        const std::size_t expected_labels,
                                        const std::string& priority_action = "",
                                        bool use_projections = false)
{
  std::cerr << "CHECK STATE SPACE GENERATION FOR:\n" << specification << "\n";
  lps::stochastic_specification lpsspec;
  parse_lps(specification, lpsspec);
  bool contains_probabilities = lps::is_stochastic(lpsspec);

  for (data::rewrite_strategy rstrategy: data::detail::get_test_rewrite_strategies(false))
  {
    for (lps::exploration_strategy estrategy: { lps::exploration_strategy::es_breadth, lps::exploration_strategy::es_depth })
    {
      if (contains_probabilities)
      {
        check_lts<lts::probabilistic_lts_aut_t>("PROBABILISTIC AUT", lpsspec, rstrategy, estrategy, expected_states, expected_transitions, expected_labels, priority_action, use_projections);
        check_lts<lts::probabilistic_lts_lts_t>("PROBABILISTIC LTS", lpsspec, rstrategy, estrategy, expected_states, expected_transitions, expected_labels, priority_action, use_projections);
        check_lts<lts::probabilistic_lts_fsm_t>("PROBABILISTIC FSM", lpsspec, rstrategy, estrategy, expected_states, expected_transitions, expected_labels, priority_action, use_projections);
      }
      else
      {
        check_lts<lts::lts_aut_t>("AUT", lpsspec, rstrategy, estrategy, expected_states, expected_transitions, expected_labels, priority_action, use_projections);
        check_lts<lts::lts_lts_t>("LTS", lpsspec, rstrategy, estrategy, expected_states, expected_transitions, expected_labels, priority_action, use_projections);
        check_lts<lts::lts_fsm_t>("FSM", lpsspec, rstrategy, estrategy, expected_states, expected_transitions, expected_labels, priority_action, use_projections);
      }
    }

    // Multiple threads are only supported for breadth-first search. The output format is irrelevant here.
    if constexpr (mcrl2::utilities::detail::GlobalThreadSafe)
    {
      for (std::size_t number_of_threads: {2, 4})
      {
        if (contains_probabilities)
        {
          check_lts<lts::probabilistic_lts_aut_t>("PROBABILISTIC AUT", lpsspec, rstrategy, lps::exploration_strategy::es_breadth, expected_states, expected_transitions, expected_labels, priority_action, use_projections, number_of_threads);
        }
        else
        {
          check_lts<lts::lts_aut_t>("AUT", lpsspec, rstrategy, lps::exploration_strategy::es_breadth, expected_states, expected_transitions, expected_labels, priority_action, use_projections, number_of_threads);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(test_a_delta)
{
  std::string lps(
    "act a;\n"
    "proc P(b:Bool) = (b) -> a.P(!b)\n"
    "               + delta;\n"
    "init P(true);\n"
  );
  check_lps2lts_specification(lps, 2, 1, 2);
}

BOOST_AUTO_TEST_CASE(test_abp)
{
  std::string abp(
    "sort Error = struct e;\n"
    "     D = struct d1 | d2;\n"
    "\n"
    "act  i;\n"
    "     c6,r6,s6: Error;\n"
    "     c6,r6,s6,c5,r5,s5: Bool;\n"
    "     c3,r3,s3: Error;\n"
    "     c3,r3,s3,c2,r2,s2: D # Bool;\n"
    "     s4,r1: D;\n"
    "\n"
    "glob dc,dc0,dc1,dc3,dc5,dc7,dc13,dc14,dc15,dc16,dc17,dc18: D;\n"
    "     dc2,dc4,dc6,dc8,dc9,dc10,dc11,dc12: Bool;\n"
    "\n"
    "proc P(s30_S: Pos, d_S: D, b_S: Bool, s31_K: Pos, d_K: D, b_K: Bool, s32_L: Pos, b_L: Bool, s33_R: Pos, d_R: D, b_R: Bool) =\n"
    "       sum d0_S: D.\n"
    "         (s30_S == 1) ->\n"
    "         r1(d0_S) .\n"
    "         P(s30_S = 2, d_S = d0_S)\n"
    "     + sum e0_K: Bool.\n"
    "         (s31_K == 2) ->\n"
    "         i .\n"
    "         P(s31_K = if(e0_K, 4, 3), d_K = if(e0_K, dc3, d_K), b_K = if(e0_K, dc4, b_K))\n"
    "     + sum e1_L: Bool.\n"
    "         (s32_L == 2) ->\n"
    "         i .\n"
    "         P(s32_L = if(e1_L, 4, 3), b_L = if(e1_L, dc10, b_L))\n"
    "     + (s33_R == 2) ->\n"
    "         s4(d_R) .\n"
    "         P(s33_R = 3, d_R = dc16)\n"
    "     + sum e2_R: Bool.\n"
    "         (s32_L == 1 && if(e2_R, s33_R == 4, s33_R == 3)) ->\n"
    "         c5(if(e2_R, !b_R, b_R)) .\n"
    "         P(s32_L = 2, b_L = if(e2_R, !b_R, b_R), s33_R = 1, d_R = if(e2_R, dc18, dc17), b_R = if(e2_R, b_R, !b_R))\n"
    "     + (s31_K == 4 && s33_R == 1) ->\n"
    "         c3(e) .\n"
    "         P(s31_K = 1, d_K = dc7, b_K = dc8, s33_R = 4, d_R = dc15)\n"
    "     + sum e3_R: Bool.\n"
    "         ((s31_K == 3 && s33_R == 1) && if(e3_R, !b_R, b_R) == b_K) ->\n"
    "         c3(d_K, if(e3_R, !b_R, b_R)) .\n"
    "         P(s31_K = 1, d_K = dc5, b_K = dc6, s33_R = if(e3_R, 4, 2), d_R = if(e3_R, dc14, d_K))\n"
    "     + (s30_S == 2 && s31_K == 1) ->\n"
    "         c2(d_S, b_S) .\n"
    "         P(s30_S = 3, s31_K = 2, d_K = d_S, b_K = b_S)\n"
    "     + (s30_S == 3 && s32_L == 4) ->\n"
    "         c6(e) .\n"
    "         P(s30_S = 2, s32_L = 1, b_L = dc12)\n"
    "     + sum e_S: Bool.\n"
    "         ((s30_S == 3 && s32_L == 3) && if(e_S, b_S, !b_S) == b_L) ->\n"
    "         c6(if(e_S, b_S, !b_S)) .\n"
    "         P(s30_S = if(e_S, 1, 2), d_S = if(e_S, dc0, d_S), b_S = if(e_S, !b_S, b_S), s32_L = 1, b_L = dc11)\n"
    "     + delta;\n"
    "\n"
    "init P(1, dc, true, 1, dc1, dc2, 1, dc9, 1, dc13, true);\n"
  );
  check_lps2lts_specification(abp, 74, 92, 20);
  check_lps2lts_specification(abp, 74, 92, 20, "tau");
}

// Issue #2021: the read/write projections must be assigned to the right summands when a confluent summand
// precedes a regular one. Otherwise a(y) gets the projections of the ctau summand, and its update of y is lost.
BOOST_AUTO_TEST_CASE(test_confluence_with_projections)
{
  std::string spec(
    "act  ctau;\n"
    "     a: Bool;\n"
    "\n"
    "proc P(x: Bool, y: Bool) =\n"
    "       x ->\n"
    "         ctau .\n"
    "         P(x = false)\n"
    "     + a(y) .\n"
    "         P(y = !y)\n"
    "     + delta;\n"
    "\n"
    "init P(true, false);\n"
  );
  check_lps2lts_specification(spec, 2, 2, 3, "ctau");
  check_lps2lts_specification(spec, 2, 2, 3, "ctau", true);
}

BOOST_AUTO_TEST_CASE(test_confluence)
{
  std::string spec(
    "sort State = struct S_FSM_UNINITIALIZED?isS_FSM_UNINITIALIZED | S_OFF?isS_OFF;\n"
    "     IdList = List(Nat);\n"
    "\n"
    "act  rs: State;\n"
    "\n"
    "proc P(s3_P: Pos, s1_P: State, ActPhaseArgs_pp2_P: IdList) =\n"
    "       (s3_P == 1 && ActPhaseArgs_pp2_P == []) ->\n"
    "         tau .\n"
    "         P(s3_P = 1, s1_P = S_FSM_UNINITIALIZED, ActPhaseArgs_pp2_P = [12, 9])\n"
    "     + sum s11_P: State.\n"
    "         (s3_P == 1 && !(ActPhaseArgs_pp2_P == [])) ->\n"
    "         rs(s11_P) .\n"
    "         P(s3_P = 2, s1_P = s11_P)\n"
    "     + delta;\n"
    "\n"
    "init P(1, S_FSM_UNINITIALIZED, []);\n"
  );
  check_lps2lts_specification(spec, 4, 3, 3);
  check_lps2lts_specification(spec, 3, 2, 3, "tau");
}

// Every state has a tau-closure of 8 states (c1, c2, c3 in 0..1). With confluence reduction only the states with
// c1 = c2 = c3 = 1 remain. Representatives are computed during the enumeration of the summation variable e.
BOOST_AUTO_TEST_CASE(test_confluence_grid)
{
  std::string spec =
    "act ctau; a, b: Nat;\n"
    "proc P(x, y: Nat, c1, c2, c3: Nat) =\n"
    "    (c1 < 2) -> ctau . P(c1 = c1 + 1)\n"
    "  + (c2 < 2) -> ctau . P(c2 = c2 + 1)\n"
    "  + (c3 < 2) -> ctau . P(c3 = c3 + 1)\n"
    "  + sum e: Nat. (e < 3 && x < 4) -> a(e) . P(x = x + 1, c1 = 0, c2 = 0, c3 = 0)\n"
    "  + sum e: Nat. (e < 3 && y < 4) -> b(e) . P(y = y + 1, c1 = 0, c2 = 0, c3 = 0);\n"
    "init P(0, 0, 0, 0, 0);\n";
  check_lps2lts_specification(spec, 25, 120, 7, "ctau");
}

// Issue #2018: an action called ctau must only be prioritised when confluence reduction is requested.
// The ctau summand below is not confluent, so prioritising it loses the transition read(false).
BOOST_AUTO_TEST_CASE(test_ctau_without_confluence)
{
  std::string spec(
    "act  ctau;\n"
    "     read: Bool;\n"
    "\n"
    "proc P(b: Bool, v: Bool) =\n"
    "       b ->\n"
    "         ctau .\n"
    "         P(b = false, v = true)\n"
    "     + read(v) .\n"
    "         P()\n"
    "     + delta;\n"
    "\n"
    "init P(true, false);\n"
  );
  check_lps2lts_specification(spec, 2, 3, 4);
  check_lps2lts_specification(spec, 1, 1, 2, "ctau");
}

BOOST_AUTO_TEST_CASE(test_function_updates)
{
  std::string spec(
    "act  set,s: Pos;\n"
    "map  f:Pos->Bool;\n"
    "var  n:Pos;\n"
    "eqn  f(n)=false;\n"
    "\n"
    "proc P(b_Sensor: Pos -> Bool) =\n"
    "       sum n_Sensor: Pos.\n"
    "         (n_Sensor <= 2) ->\n"
    "         s(n_Sensor) .\n"
    "         P(b_Sensor = b_Sensor[n_Sensor -> true])\n"
    "     + sum n_Sensor0: Pos.\n"
    "         (b_Sensor(n_Sensor0) && n_Sensor0 <= 2) ->\n"
    "         set(n_Sensor0) .\n"
    "         P(b_Sensor = b_Sensor[n_Sensor0 -> false])\n"
    "     + delta;\n"
    "\n"
    "init P(f);\n"
  );
  check_lps2lts_specification(spec, 4, 12, 5);
}

// Issue #2024: a regular summand and a confluent summand that use a summation variable with the same name must
// not influence each other. The value of e in a(e) must not be visible in the condition of the ctau summand, and
// computing the representative must not unbind the e in a(e) before the action is rewritten.
BOOST_AUTO_TEST_CASE(test_confluence_shared_summation_variable)
{
  std::string spec(
    "act  ctau;\n"
    "     a: Bool;\n"
    "\n"
    "proc P(x: Bool) =\n"
    "       sum e: Bool.\n"
    "         (x && e) ->\n"
    "         ctau .\n"
    "         P(x = false)\n"
    "     + sum e: Bool.\n"
    "         a(e) .\n"
    "         P(x = true)\n"
    "     + delta;\n"
    "\n"
    "init P(false);\n"
  );
  check_lps2lts_specification(spec, 1, 2, 3, "ctau");
}

BOOST_AUTO_TEST_CASE(test_timed) // For bug #756
{
  std::string spec(
    "act  a,Terminate;\n"
    "\n"
    "proc P(s3: Pos) =\n"
    "       (s3 == 1) ->\n"
    "         a @ 3 .\n"
    "         P(s3 = 2)\n"
    "     + (s3 == 2) ->\n"
    "         Terminate .\n"
    "         P(s3 = 3)\n"
    "     + (s3 == 3) ->\n"
    "         delta;\n"
    "\n"
    "init P(1);\n"
  );
  check_lps2lts_specification(spec, 3, 2, 3);
}

BOOST_AUTO_TEST_CASE(test_struct)
{
  std::string spec(
    "sort Bits = struct b0 | b1;\n"
    "     t_sys_regset_fsm_state = Bits;\n"
    "     t_timer_counter_fsm_state = Bits;\n"
    "map  timer_counter_fsm_state_idle: Bits;\n"
    "act  a: t_sys_regset_fsm_state;\n"
    "glob globd: t_sys_regset_fsm_state;\n"
    "proc P(s3_P: Pos) =\n"
    "       (s3_P == 1) ->\n"
    "         a(globd) .\n"
    "         P(s3_P = 2)\n"
    "     + delta;\n"
    "init P(1);\n"
  );
  check_lps2lts_specification(spec, 2, 1, 2);
} 

BOOST_AUTO_TEST_CASE(test_alias_complex)
{
  std::string spec(
    "sort Bits = struct singleBit(bit: Bool)?isSingleBit | bitVector(bitVec: List(Bool))?isBitVector;\n"
    "     t_sys_regset_fsm_state = Bits;\n"
    "     t_timer_counter_fsm_state = Bits;\n"
    "\n"
    "map  repeat_rec: Bool # Nat -> List(Bool);\n"
    "     repeat: Bool # Nat -> Bits;\n"
    "\n"
    "var  b: Bool;\n"
    "     n: Nat;\n"
    "eqn  repeat(b, n)  =  if(n <= 1, singleBit(b), bitVector(repeat_rec(b, n)));\n"
    "\n"
    "act  a: t_sys_regset_fsm_state;\n"
    "\n"
    "proc P(s3: Pos) =\n"
    "       (s3 == 1) ->\n"
    "         a(repeat(true, 32)) .\n"
    "         P(s3 = 2)\n"
    "     + delta;\n"
    "\n"
    "init P(1);\n"
  );
  check_lps2lts_specification(spec, 2, 1, 2);
}

BOOST_AUTO_TEST_CASE(test_equality_with_empty_set)
{
  std::string spec(
    "map  emptyset:Set(Bool);\n"
    "eqn  emptyset={};\n"
    "proc P=({ b: Bool | false }  == emptyset) -> tau.P;\n"
    "init P;"
  );
  check_lps2lts_specification(spec, 1, 1, 1);
}

BOOST_AUTO_TEST_CASE(test_equality_of_finite_sets)
{
  std::string spec(
    "sort R = struct r2 | r1 ;\n"
    "map All: Set(R);\n"
    "eqn All = {  r: R | true };\n"
    "proc P=({r1, r2} == All) -> tau.P;\n"
    "init P;"
  );
  check_lps2lts_specification(spec, 1, 1, 1);
}

// Example from bug #832
BOOST_AUTO_TEST_CASE(test_plus)
{
  // This example provides two identical transitions between a state.
  // There is a discussion on whether this is desirable. Currently, for
  // efficiency reasons such extra transitions are not removed by lps2lts.
  std::string spec(
    "act a;\n"
    "proc P = a.P + a.P;\n"
    "init P;\n"
  );
  check_lps2lts_specification(spec, 1, 2, 2);
}

// The example below fails if #[0,1] does not have a decent
// type. The tricky thing is that the type of the list can be List(Nat),
// List(Int) or List(Real). Toolset version 10180 resolved this by
// delivering the type List({Nat, Int, Real}), i.e. a set of possible
// options. But this was not expected and understood by the other tools.
// This is related to bug report #949.
BOOST_AUTO_TEST_CASE(test_well_typedness_of_length_of_list_of_numbers)
{
  std::string spec(
    "proc B (i:Int) = (i >= 2) -> tau. B();\n"
    "init B(#[0,1]);\n"
  );
  check_lps2lts_specification(spec, 1, 1, 1);
}

#if 0 // This test has been disabled; it was decided not to fix this issue.
// The following example illustrates that enumeration can sometimes need
// a large stack depth.
// The example was attached to bug #1019, and fails with limited stack,
// succeeds with unlimited stack.
BOOST_AUTO_TEST_CASE(test_deep_stack)
{
  std::string spec(
    "sort Packet = struct packet(d0: Bool, Bool, Bool, Bool, Bool, Bool, Bool, Bool, Bool, Bool, Bool, Bool, Bool, Bool, Bool, Bool, Bool, Bool, Bool);\n"
    "act  Terminate;\n"
    "proc P(s3: Pos) =\n"
    "   (s3 == 2) ->\n"
    "     Terminate .\n"
    "     P(s3 = 3)\n"
    " + sum p: Packet.\n"
    "     (s3 == 1) ->\n"
    "     tau .\n"
    "     P(s3 = 2)\n"
    " + delta;\n"
    "init P(1);\n"
  );
  check_lps2lts_specification(spec, 3, 524289, 2);
}
#endif // false


BOOST_AUTO_TEST_CASE(test_interaction_sum_and_assignment_notation1)
{
  std::string spec(
    "proc B (i:Bool) = sum i:Bool.tau. B();\n"
    "init B(true);\n"
  );
  check_lps2lts_specification(spec, 1, 2, 1);
}

BOOST_AUTO_TEST_CASE(test_interaction_sum_and_assignment_notation2)
{
  std::string spec(
    "proc B (i:Bool) = sum i:Bool.tau. B(i=i);\n"
    "init B(true);\n"
  );
  check_lps2lts_specification(spec, 2, 4, 1);
}

BOOST_AUTO_TEST_CASE(test_whether_function_update_is_declared)
{
  std::string spec(
    "sort  T = struct a|b;\n"
    "act int;\n"
    "map g: Bool -> T;\n"
    "var y: Bool;\n"
    "eqn g(y) = a;\n"
    "act d: Bool -> T;\n"
    "proc P(f: Bool -> T) = int . P(f[true->b]);\n"
    "init P(g) ;\n"
  );
  check_lps2lts_specification(spec, 2, 2, 2);
}

BOOST_AUTO_TEST_CASE(test_whether_bag_enumeration_with_similar_elements_is_allowed)
{
  std::string spec(
    "sort S = struct s1 | s2;\n"
    "act int;\n"
    "proc P(b: Bag(S)) = (count(s1, b) < 3) -> int.P();\n"
    "init P({s1: 1, s1: 1});\n"
  );
  check_lps2lts_specification(spec, 1, 1, 2);
}

BOOST_AUTO_TEST_CASE(test_whether_functions_to_functions_are_causing_problems)
{
  std::string spec(
    "map f:Nat->Nat->Nat->Nat;\n"
    "    g:Nat->Nat;\n"
    "var x,y,z:Nat;"
    "eqn f(x)(y)(z)=x+y+z;\n"
    "    f(x)(y)=g;\n"
    "act int:Nat;\n"
    "proc P = int(f(1)(2)(3)).P();\n"
    "init P;\n"
  );
  check_lps2lts_specification(spec, 1, 1, 2);
}

BOOST_AUTO_TEST_CASE(test_whether_functions_can_be_enumerated)
{
  std::string spec(
    "act int:Bool->Bool;\n"
    "proc P = sum f:Bool->Bool.int(f).P;\n"
    "init P;\n"
  );
  check_lps2lts_specification(spec, 1, 4, 5);
}

BOOST_AUTO_TEST_CASE(test_whether_functions_with_more_arguments_can_be_enumerated)
{
  std::string spec(
    "act int:Bool#Bool#Bool->Bool;\n"
    "proc P = sum f:Bool#Bool#Bool->Bool.f(true,true,true)->int(f).P;\n"
    "init P;\n"
  );
  check_lps2lts_specification(spec, 1, 128, 129);
}

BOOST_AUTO_TEST_CASE(test_whether_finite_sets_can_be_enumerated)
{
  std::string spec(
    "act int:FSet(Bool);\n"
    "proc P = sum f:FSet(Bool).int(f).P;\n"
    "init P;\n"
  );
  check_lps2lts_specification(spec, 1, 4, 5);
}

BOOST_AUTO_TEST_CASE(test_whether_sets_can_be_enumerated)
{
  std::string spec(
    "act int:FSet(Bool);\n"
    "proc P = sum f:FSet(Bool).int(f).P;\n"
    "init P;\n"
  );
  check_lps2lts_specification(spec, 1, 4, 5);
}

BOOST_AUTO_TEST_CASE(test_whether_finite_sets_with_conditions_can_be_enumerated)
{
  std::string spec(
    "act int:FSet(Bool);\n"
    "proc P = sum f:FSet(Bool).(true in f) -> int(f).P;\n"
    "init P;\n"
  );
  check_lps2lts_specification(spec, 1, 2, 3);
}

BOOST_AUTO_TEST_CASE(test_whether_sets_with_conditions_can_be_enumerated)
{
  std::string spec(
    "act int:Set(Bool);\n"
    "proc P = sum f:Set(Bool).(true in f) -> int(f).P;\n"
    "init P;\n"
  );
  check_lps2lts_specification(spec, 1, 2, 3);
}

BOOST_AUTO_TEST_CASE(test_whether_finite_sets_of_functions_can_be_enumerated)
{
  std::string spec(
    "act int:FSet(Bool->Bool);\n"
    "proc P = sum f:FSet(Bool->Bool).((lambda x:Bool.true) in f) -> int(f).P;\n"
    "init P;\n"
  );
  check_lps2lts_specification(spec, 1, 8, 9);
}

BOOST_AUTO_TEST_CASE(test_whether_sets_of_functions_can_be_enumerated)
{
  std::string spec(
    "act int:Set(Bool->Bool);\n"
    "proc P = sum f:Set(Bool->Bool).((lambda x:Bool.true) in f) -> int(f).P;\n"
    "init P;\n"
  );
  check_lps2lts_specification(spec, 1, 8, 9);
}

BOOST_AUTO_TEST_CASE(test_whether_probabilistic_state_spaces_are_generated_correctly)   // Related to #1542
{
  std::string spec(
    "act a;\n"
    "proc P(b:Bool) = b->a.P(false);\n"
    "init dist b: Bool[if(b, 1 / 4, 3 / 4)] . P(b);\n"
  );
  check_lps2lts_specification(spec, 2, 1, 2);
}

BOOST_AUTO_TEST_CASE(coins_simulate_dice)   // Example from the probabilistic examples directory. 
{
    std::string spec(
    "act  flip: Bool;\n"
    "     dice: Nat;\n"
    "\n"
    "glob dc,dc3,dc4,dc5,dc6,dc7,dc8,dc9,dc10,dc11,dc12,dc13,dc14,dc15,dc16,dc17,dc18,dc19: Bool;\n"
    "     dc1,dc2: Nat;\n"
    "\n"
    "proc P(s1: Pos, b3,b2: Bool, s,d: Nat) =\n"
    "       (s1 == 1 && b2 && s == 0) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc3, b2 = b2, s = 1, d = 0)\n"
    "     + (s1 == 1 && !b2 && s == 0) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc4, b2 = b2, s = 2, d = 0)\n"
    "     + (s1 == 1 && b2 && s == 1 && !(s == 0)) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc5, b2 = b2, s = 3, d = 0)\n"
    "     + (s1 == 1 && !b2 && s == 1 && !(s == 0)) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc6, b2 = b2, s = 4, d = 0)\n"
    "     + (s1 == 1 && b2 && s == 2 && !(s == 1) && !(s == 0)) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc7, b2 = b2, s = 5, d = 0)\n"
    "     + (s1 == 1 && !b2 && s == 2 && !(s == 1) && !(s == 0)) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc8, b2 = b2, s = 6, d = 0)\n"
    "     + (s1 == 1 && b2 && s == 3 && !(s == 2) && !(s == 1) && !(s == 0)) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc9, b2 = b2, s = 1, d = 0)\n"
    "     + (s1 == 1 && !b2 && s == 3 && !(s == 2) && !(s == 1) && !(s == 0)) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc10, b2 = b2, s = 7, d = 1)\n"
    "     + (s1 == 1 && b2 && s == 4 && !(s == 3) && !(s == 2) && !(s == 1) && !(s == 0)) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc11, b2 = b2, s = 7, d = 2)\n"
    "     + (s1 == 1 && !b2 && s == 4 && !(s == 3) && !(s == 2) && !(s == 1) && !(s == 0)) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc12, b2 = b2, s = 7, d = 3)\n"
    "     + (s1 == 1 && b2 && s == 5 && !(s == 4) && !(s == 3) && !(s == 2) && !(s == 1) && !(s == 0)) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc13, b2 = b2, s = 7, d = 4)\n"
    "     + (s1 == 1 && !b2 && s == 5 && !(s == 4) && !(s == 3) && !(s == 2) && !(s == 1) && !(s == 0)) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc14, b2 = b2, s = 7, d = 5)\n"
    "     + (s1 == 1 && b2 && s == 6 && !(s == 5) && !(s == 4) && !(s == 3) && !(s == 2) && !(s == 1) && !(s == 0)) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc15, b2 = b2, s = 7, d = 6)\n"
    "     + (s1 == 1 && !b2 && s == 6 && !(s == 5) && !(s == 4) && !(s == 3) && !(s == 2) && !(s == 1) && !(s == 0)) ->\n"
    "         flip(b2) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc16, b2 = b2, s = 2, d = 0)\n"
    "     + (s1 == 1 && s == 7) ->\n"
    "         dice(d) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc17, b2 = b2)\n"
    "     + (s1 == 2 && b3) ->\n"
    "         flip(b3) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc18, b2 = b2, s = 1, d = 0)\n"
    "     + (s1 == 2 && !b3) ->\n"
    "         flip(b3) .\n"
    "         dist b2: Bool[1 / 2] .\n"
    "         P(s1 = 1, b3 = dc19, b2 = b2, s = 2, d = 0)\n"
    "     + delta;\n"
    "\n"
    "init dist b3: Bool[1 / 2] . P(2, b3, dc, dc1, dc2);\n"
  );
  check_lps2lts_specification(spec, 26, 26, 9);
} 

// Issue #2025: confluence reduction is not supported for stochastic specifications. Requesting it must not
// silently drop the confluent summands, which would leave only the deadlocked initial state here.
BOOST_AUTO_TEST_CASE(test_confluence_stochastic)
{
  std::string spec(
    "act  ctau, a;\n"
    "\n"
    "proc P(n: Nat) =\n"
    "       (n == 0) ->\n"
    "         ctau .\n"
    "         P(n = 1)\n"
    "     + (n == 1) ->\n"
    "         a .\n"
    "         dist c: Bool[1 / 2] .\n"
    "         P(n = if(c, 2, 3))\n"
    "     + delta;\n"
    "\n"
    "init P(0);\n"
  );
  check_lps2lts_specification(spec, 4, 2, 3);

  lps::stochastic_specification lpsspec;
  parse_lps(spec, lpsspec);
  BOOST_CHECK_THROW(run_generatelts(lpsspec, data::rewrite_strategy::jitty, lps::exploration_strategy::es_breadth,
                                    lts::lts_type::lts_aut, "test_confluence_stochastic.aut", "ctau", false, 1),
                    mcrl2::runtime_error);
  std::remove("test_confluence_stochastic.aut");
}

BOOST_AUTO_TEST_CASE(test_whether_action_a_b_and_b_a_are_the_same)   // Related to #1595
{
  std::string spec(
    "act a,b;\n"
    "proc P = a|b.P+\n"
    "         b|a.P;\n"
    "init P;\n"
  );
  check_lps2lts_specification(spec, 1, 2, 2);
}

// The tests below check that divergence detection does not interfere with aborting the state space generation.
// Divergence detection runs a separate depth-first search from every discovered state, and stops that search when it
// finds a tau loop. That search used to stop by aborting the explorer, and then reset the abort flag. See #2031.

static lps::explorer_options divergence_test_options(bool dfs_recursive)
{
  lps::explorer_options options;
  options.rewrite_strategy = data::rewrite_strategy::jitty;
  options.search_strategy = lps::exploration_strategy::es_breadth;
  options.trace_prefix = "lps2lts_test_divergence";
  options.save_at_end = true;
  options.detect_divergence = true;
  options.dfs_recursive = dfs_recursive;
  return options;
}

static lts::lts_aut_t generate_aut(const std::string& lps_text, const lps::explorer_options& options)
{
  lps::stochastic_specification stochastic_lpsspec;
  parse_lps(lps_text, stochastic_lpsspec);
  lps::specification lpsspec = lps::remove_stochastic_operators(stochastic_lpsspec);
  lts::lts_aut_t result;
  std::string outputfile = "lps2lts_test_divergence.aut";
  std::unique_ptr<lts::lts_builder> builder = create_lts_builder(lpsspec, options, result.type());
  generate_state_space<false, false>(lpsspec, *builder, outputfile, options);
  result.load(outputfile);
  std::remove(outputfile.c_str());
  return result;
}

// Finding a divergence must not end the generation of the state space. With the recursive search, only the first
// divergent state was found and the LTS was truncated.
BOOST_AUTO_TEST_CASE(test_divergence_detection_does_not_truncate_the_lts)
{
  std::string spec("act  a, b;\n"
                   "proc P(n: Nat) =\n"
                   "       (n < 3) -> a . P(n = n + 1)\n"
                   "     + (n == 3) -> tau . P(n = 4)\n"
                   "     + (n == 4) -> tau . P(n = 3)\n"
                   "     + (n == 4) -> b . P(n = 0);\n"
                   "init P(0);\n");
  for (bool dfs_recursive: {false, true})
  {
    lts::lts_aut_t result = generate_aut(spec, divergence_test_options(dfs_recursive));
    BOOST_CHECK_EQUAL(result.num_states(), 5u);
    BOOST_CHECK_EQUAL(result.num_transitions(), 6u);
  }
}

// An abort requested while the transitions of a state are generated must survive the divergence checks of the states
// that are discovered after it. Here action c is found on the first transition of the initial state, and with
// max_traces = 1 the generation is aborted. The states 2, 3 and 4 are discovered after that, and their divergence
// checks used to undo the abort, so that the generation continued.
BOOST_AUTO_TEST_CASE(test_divergence_detection_keeps_an_earlier_abort)
{
  std::string spec("act  a, b, c;\n"
                   "proc P(n: Nat) =\n"
                   "       (n < 40) -> c . P(n = n + 1)\n"
                   "     + (n < 40) -> b . P(n = n + 2)\n"
                   "     + (n < 40) -> a . P(n = n + 3)\n"
                   "     + (n < 40) -> a . P(n = n + 4);\n"
                   "init P(0);\n");
  for (bool dfs_recursive: {false, true})
  {
    lps::explorer_options options = divergence_test_options(dfs_recursive);
    options.action_names_to_detect.insert(core::identifier_string("c"));
    options.generate_traces = true;
    options.max_traces = 1;
    lts::lts_aut_t result = generate_aut(spec, options);
    std::remove("lps2lts_test_divergence_act_0_c.trc");
    BOOST_CHECK_EQUAL(result.num_states(), 5u);
    BOOST_CHECK_EQUAL(result.num_transitions(), 4u);
  }
}

// A depth-first search must not clear an abort that was requested before or during it, for example by the user
// pressing Ctrl-C while the divergence detector is searching.
BOOST_AUTO_TEST_CASE(test_depth_first_search_keeps_an_abort)
{
  std::string spec("act  a;\n"
                   "proc P(n: Nat) =\n"
                   "       (n < 3) -> a . P(n = n + 1)\n"
                   "     + (n < 3) -> tau . P(n = n + 1);\n"
                   "init P(0);\n");
  lps::stochastic_specification stochastic_lpsspec;
  parse_lps(spec, stochastic_lpsspec);
  lps::specification lpsspec = lps::remove_stochastic_operators(stochastic_lpsspec);
  for (bool dfs_recursive: {false, true})
  {
    lps::explorer_options options = divergence_test_options(dfs_recursive);
    data::rewriter rewr
      = lps::construct_rewriter(lpsspec, options.rewrite_strategy, options.remove_unused_rewrite_rules);
    lps::explorer<false, false, lps::specification> explorer(lpsspec, options, rewr);

    explorer.abort();
    if (dfs_recursive)
    {
      explorer.generate_state_space_dfs_recursive(false);
    }
    else
    {
      explorer.generate_state_space_dfs_iterative(false);
    }

    // The exploration is still aborted, so only the initial state is discovered.
    std::size_t number_of_states = 0;
    explorer.generate_state_space(false,
      [&](std::size_t /* thread_index */, const lps::state& /* s */, std::size_t /* s_index */)
      { ++number_of_states; });
    BOOST_CHECK_EQUAL(number_of_states, 1u);
  }
}

// Records the actions that the state space generator reports as detected, i.e. its messages
// "Action '<multi-action>' found".
class detected_actions_recorder : public log::output_policy
{
public:
  std::vector<std::string> actions;

  detected_actions_recorder()
  {
    log::logger::register_output_policy(*this);
  }

  detected_actions_recorder(const detected_actions_recorder&) = delete;
  detected_actions_recorder& operator=(const detected_actions_recorder&) = delete;

  ~detected_actions_recorder() override
  {
    log::logger::unregister_output_policy(*this);
  }

  void output(log::log_level_t /* level */,
    time_t /* timestamp */,
    const std::string& msg,
    bool /* print_time_information */) override
  {
    static const std::regex detected("Action '(.*)' found");
    std::smatch match;
    if (std::regex_search(msg, match, detected))
    {
      actions.push_back(match.str(1));
    }
  }
};

// Generates the state space of the LPS without saving it, as lps2lts does without output file.
template<bool Timed>
void explore(const lps::specification& lpsspec, const lps::explorer_options& options)
{
  data::rewriter rewr = lps::construct_rewriter(lpsspec,
    options.rewrite_strategy,
    options.remove_unused_rewrite_rules,
    lps::find_function_symbols(options.multiactions_to_detect));
  lps::explorer<false, Timed, lps::specification> explorer(lpsspec, options, rewr);
  lts::state_space_generator<false, Timed, lps::specification> generator(lpsspec, options, explorer);
  std::unique_ptr<lts::lts_builder> builder = lts::create_lts_builder(lpsspec, options, lts::lts_type::lts_none);
  BOOST_CHECK(generator.explore(*builder));
}

// Returns the actions of the trace saved in the file, and removes the file.
std::vector<std::string> load_trace_actions(const std::string& filename)
{
  std::ifstream file(filename);
  BOOST_REQUIRE_MESSAGE(file.good(), "No trace saved to " + filename);
  file.close();
  lts::trace tr(filename);
  std::vector<std::string> actions;
  for (std::size_t i = 0; i < tr.number_of_actions(); ++i)
  {
    tr.set_position(i);
    actions.push_back(lps::pp(tr.current_action()));
  }
  std::remove(filename.c_str());
  return actions;
}

// Explores the LPS text with the options that lps2lts sets for --action=actions,
// --multiaction=multiactions and --tau=hidden, and returns the reported actions, sorted. With
// max_traces > 0, as with --trace, traces are saved to files starting with trace_prefix.
template<bool Timed>
std::vector<std::string> detect_actions(std::string_view text,
  const std::set<std::string>& actions,
  const std::set<std::string>& multiactions,
  const std::set<std::string>& hidden = {},
  const std::string& trace_prefix = "lps2lts_test",
  std::size_t max_traces = 0)
{
  const lps::specification lpsspec = lps::parse_linear_process_specification(std::string(text));
  BOOST_REQUIRE_EQUAL(lpsspec.process().has_time(), Timed);

  lps::explorer_options options;
  options.search_strategy = lps::exploration_strategy::es_breadth;
  options.remove_unused_rewrite_rules = true;
  options.rewrite_actions = true;
  options.trace_prefix = trace_prefix;
  options.max_traces = max_traces;
  options.generate_traces = max_traces > 0;
  for (const std::string& a: actions)
  {
    options.action_names_to_detect.insert(core::identifier_string(a));
  }
  for (const std::string& a: multiactions)
  {
    options.multiactions_to_detect.insert(lps::parse_multi_action(a, lpsspec.action_labels(), lpsspec.data()));
  }
  for (const std::string& a: hidden)
  {
    options.actions_internal_for_divergencies.insert(core::identifier_string(a));
  }

  detected_actions_recorder recorder;
  explore<Timed>(lpsspec, options);

  std::vector<std::string> result = recorder.actions;
  std::sort(result.begin(), result.end());
  return result;
}

constexpr std::string_view detect_actions_spec("act a: Nat;\n"
                                               "    b;\n"
                                               "    c: Nat;\n"
                                               "proc P(n: Nat) = (n < 3) -> a(n) . P(n + 1)\n"
                                               "               + (n == 1) -> b|c(n) . P(n)\n"
                                               "               + (n == 3) -> tau . P(0);\n"
                                               "init P(0);\n");

BOOST_AUTO_TEST_CASE(test_detect_action)
{
  BOOST_CHECK(
    detect_actions<false>(detect_actions_spec, {"a"}, {}) == std::vector<std::string>({"a(0)", "a(1)", "a(2)"}));
  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {"c"}, {}) == std::vector<std::string>({"b|c(1)"}));
}

BOOST_AUTO_TEST_CASE(test_detect_action_tau)
{
  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {"tau"}, {}) == std::vector<std::string>({"tau"}));
  BOOST_CHECK(
    detect_actions<false>(detect_actions_spec, {"tau", "b"}, {}) == std::vector<std::string>({"b|c(1)", "tau"}));
}

// A multi-action is matched exactly, including its data parameters.
BOOST_AUTO_TEST_CASE(test_detect_multiaction)
{
  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {}, {"a(1)"}) == std::vector<std::string>({"a(1)"}));
  BOOST_CHECK(
    detect_actions<false>(detect_actions_spec, {}, {"a(0)", "a(2)"}) == std::vector<std::string>({"a(0)", "a(2)"}));
  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {}, {"a(7)"}).empty());
}

// The data of a multi-action are rewritten before they are compared, also if they contain functions that do not
// occur in the specification.
BOOST_AUTO_TEST_CASE(test_detect_multiaction_rewritten)
{
  constexpr std::string_view text("act a: Nat;\n"
                                  "    r: Real;\n"
                                  "proc P(n: Nat) = (n == 0) -> a(2) . P(1)\n"
                                  "               + (n == 1) -> r(n) . P(2);\n"
                                  "init P(0);\n");
  BOOST_CHECK(detect_actions<false>(text, {}, {"a(1 + 1)"}) == std::vector<std::string>({"a(2)"}));
  BOOST_CHECK(detect_actions<false>(text, {}, {"r(2 / 2)"}) == std::vector<std::string>({"r(1)"}));
}

// The data of a multi-action can contain sorts that do not occur in the specification.
BOOST_AUTO_TEST_CASE(test_detect_multiaction_with_sort_not_in_specification)
{
  const lps::specification lpsspec
    = lps::parse_linear_process_specification("act a: Nat;\n"
                                              "proc P(n: Nat) = (n == 0) -> a(2) . P(1);\n"
                                              "init P(0);\n");
  for (bool remove_unused_rewrite_rules: {false, true})
  {
    lps::explorer_options options;
    options.search_strategy = lps::exploration_strategy::es_breadth;
    options.remove_unused_rewrite_rules = remove_unused_rewrite_rules;
    options.rewrite_actions = true;
    options.multiactions_to_detect.insert(
      lps::parse_multi_action("a(#[true, false])", lpsspec.action_labels(), lpsspec.data()));

    detected_actions_recorder recorder;
    explore<false>(lpsspec, options);
    BOOST_CHECK_MESSAGE(recorder.actions == std::vector<std::string>({"a(2)"}),
      "remove_unused_rewrite_rules = " << remove_unused_rewrite_rules);
  }
}

// Only the multi-action as a whole matches, regardless of the order of its actions.
BOOST_AUTO_TEST_CASE(test_detect_multiaction_with_several_actions)
{
  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {}, {"b|c(1)"}) == std::vector<std::string>({"b|c(1)"}));
  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {}, {"c(1)|b"}) == std::vector<std::string>({"b|c(1)"}));
  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {}, {"b"}).empty());
  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {}, {"c(1)"}).empty());
}

BOOST_AUTO_TEST_CASE(test_detect_multiaction_tau)
{
  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {}, {"tau"}) == std::vector<std::string>({"tau"}));
}

// With --tau, actions are hidden before they are compared, but the actual multi-action is reported.
BOOST_AUTO_TEST_CASE(test_detect_actions_with_hidden_actions)
{
  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {"c"}, {}, {"b"}) == std::vector<std::string>({"b|c(1)"}));
  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {}, {"c(1)"}, {"b"}) == std::vector<std::string>({"b|c(1)"}));
  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {"tau"}, {}, {"b"}) == std::vector<std::string>({"tau"}));
  BOOST_CHECK(
    detect_actions<false>(detect_actions_spec, {"tau"}, {}, {"b", "c"}) == std::vector<std::string>({"b|c(1)", "tau"}));
  BOOST_CHECK(
    detect_actions<false>(detect_actions_spec, {}, {"tau"}, {"b", "c"}) == std::vector<std::string>({"b|c(1)", "tau"}));
}

// A transition that matches both an action and a multi-action is reported once.
BOOST_AUTO_TEST_CASE(test_detect_action_and_multiaction)
{
  BOOST_CHECK(
    detect_actions<false>(detect_actions_spec, {"b"}, {"a(1)"}) == std::vector<std::string>({"a(1)", "b|c(1)"}));
  BOOST_CHECK(
    detect_actions<false>(detect_actions_spec, {"a"}, {"a(1)"}) == std::vector<std::string>({"a(0)", "a(1)", "a(2)"}));
}

constexpr std::string_view detect_actions_timed_spec("act a: Nat;\n"
                                                     "proc P(n: Nat) = (n == 0) -> a(0) @ 1 . P(1)\n"
                                                     "               + (n == 1) -> a(1) @ 2 . P(2);\n"
                                                     "init P(0);\n");

// The time of a transition is not part of the match.
BOOST_AUTO_TEST_CASE(test_detect_multiaction_timed)
{
  BOOST_CHECK(detect_actions<true>(detect_actions_timed_spec, {}, {"a(1)"}) == std::vector<std::string>({"a(1) @ 2"}));
}

// The successors of a timed state given by its parameter values start at time 0.
BOOST_AUTO_TEST_CASE(test_generate_transitions_timed_from_parameter_values)
{
  const lps::specification lpsspec = lps::parse_linear_process_specification(std::string(detect_actions_timed_spec));
  lps::explorer_options options;
  data::rewriter rewr = lps::construct_rewriter(lpsspec, options.rewrite_strategy, options.remove_unused_rewrite_rules);
  lps::explorer<false, true, lps::specification> explorer(lpsspec, options, rewr);
  data::mutable_indexed_substitution<> sigma;
  const std::vector<std::pair<lps::multi_action, lps::state>> transitions
    = explorer.generate_transitions(lpsspec.initial_process().expressions(), sigma, rewr);
  BOOST_REQUIRE_EQUAL(transitions.size(), 1u);
  BOOST_CHECK_EQUAL(lps::pp(transitions[0].first), "a(0) @ 1");
  BOOST_CHECK_EQUAL(transitions[0].second.size(), 2u);
  BOOST_CHECK_EQUAL(transitions[0].second[1], data::sort_real::real_one());
}

// Checks that detecting the multi-action in the LPS text saves one trace, with the expected actions.
template<bool Timed>
void check_multiaction_trace(std::string_view text,
  const std::string& multiaction,
  const std::string& prefix,
  const std::vector<std::string>& expected_actions)
{
  const std::string filename = prefix + "_act_0_" + multiaction + ".trc";
  std::remove(filename.c_str());

  BOOST_CHECK(detect_actions<Timed>(text, {}, {multiaction}, {}, prefix, 10).size() == 1);
  BOOST_CHECK(load_trace_actions(filename) == expected_actions);
}

BOOST_AUTO_TEST_CASE(test_detect_multiaction_trace)
{
  check_multiaction_trace<false>(detect_actions_spec, "a(1)", "test_detect_multiaction_trace", {"a(0)", "a(1)"});
}

BOOST_AUTO_TEST_CASE(test_detect_multiaction_timed_trace)
{
  check_multiaction_trace<true>(detect_actions_timed_spec,
    "a(1)",
    "test_detect_multiaction_timed_trace",
    {"a(0) @ 1", "a(1) @ 2"});
}

// The multi-action in the name of a trace file only contains characters that can be used in file names.
BOOST_AUTO_TEST_CASE(test_detect_multiaction_trace_filename)
{
  const std::string prefix = "test_detect_multiaction_trace_filename";
  const std::string filename = prefix + "_act_0_b_c(1).trc";
  std::remove(filename.c_str());

  BOOST_CHECK(detect_actions<false>(detect_actions_spec, {}, {"b|c(1)"}, {}, prefix, 10).size() == 1);
  BOOST_CHECK(load_trace_actions(filename) == std::vector<std::string>({"a(0)", "b|c(1)"}));
}

// The loop trace of a divergence runs from the divergent state through the loop of internal transitions, also
// if there is a visible transition between two of its states.
BOOST_AUTO_TEST_CASE(test_divergence_traces)
{
  const std::string prefix = "test_divergence_traces";
  const std::string filename = prefix + "_divergence_0.trc";
  const std::string loop_filename = prefix + "_divergence_loop0.trc";
  std::remove(filename.c_str());
  std::remove(loop_filename.c_str());

  const lps::specification lpsspec
    = lps::parse_linear_process_specification("act a, b, c;\n"
                                              "proc P(n: Nat) = (n < 2) -> a . P(n = n + 1)\n"
                                              "               + (n == 2) -> a . P(n = 3)\n"
                                              "               + (n == 2) -> b . P(n = 3)\n"
                                              "               + (n == 3) -> b|c . P(n = 2)\n"
                                              "               + (n == 3) -> a . P(n = 0);\n"
                                              "init P(0);\n");
  lps::explorer_options options;
  options.search_strategy = lps::exploration_strategy::es_breadth;
  options.detect_divergence = true;
  options.actions_internal_for_divergencies = {core::identifier_string("b"), core::identifier_string("c")};
  options.trace_prefix = prefix;
  options.generate_traces = true;
  options.max_traces = 1;
  explore<false>(lpsspec, options);

  BOOST_CHECK(load_trace_actions(filename) == std::vector<std::string>({"a", "a"}));
  BOOST_CHECK(load_trace_actions(loop_filename) == std::vector<std::string>({"b", "b|c"}));
}

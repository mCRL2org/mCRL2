// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file pbesreach_test.cpp
/// \brief Tests that the modes of symbolic PBES exploration and solving give the same answer and the same number of
///        vertices as the default breadth-first exploration, and that both strategy representations give the same
///        strategy.

#define BOOST_TEST_MODULE pbesreach_test
#include <boost/test/included/unit_test.hpp>

BOOST_AUTO_TEST_CASE(dummy_test)
{
  // This is an empty test since at least one test is required.
}

#ifdef MCRL2_ENABLE_SYLVAN

#include "mcrl2/pbes/pbesreach.h"
#include "mcrl2/pbes/pbesreach_partial.h"
#include "mcrl2/pbes/symbolic_parity_game.h"
#include "mcrl2/pbes/symbolic_pbessolve.h"
#include "mcrl2/pbes/txt2pbes.h"

#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace mcrl2;

// Small PBESs with alternation, quantifiers over bounded ranges, and both answers.
static const std::vector<std::string> pbess = {
  // every recursive call is guarded by a condition that bounds the parameters, so that the parity games are finite
  "pbes nu X(n: Nat) = (val(n < 3) && X(n + 1)) || (val(n >= 3) && Y(0));"
  "     mu Y(m: Nat) = val(m >= 2) || (val(m < 2) && Y(m + 1));"
  "init X(0);",

  "pbes mu X(n: Nat) = val(n < 5) && X(n + 1);"
  "init X(0);",

  "pbes nu X(b: Bool, n: Nat) = forall m: Nat . val(m < 2 && n < 4) => X(!b, n + m);"
  "init X(true, 0);",

  "pbes mu Y(n: Nat) = (val(n < 4) && X(n + 1)) || val(n == 4);"
  "     nu X(n: Nat) = Y(n) && (val(n > 2) || (val(n < 6) && Y(n + 1)));"
  "init Y(0);",

  "pbes nu X(n: Nat) = exists m: Nat . val(m < 3 && n < 6) && Y(n + m);"
  "     mu Y(n: Nat) = val(n >= 6) || (val(n < 6) && (X(n) || Y(n + 1)));"
  "init X(0);",

  // four priorities
  "pbes nu X(n: Nat) = (val(n < 5) && Y(n + 1)) || Z(n);"
  "     mu Y(n: Nat) = X(n) && Z((n + 1) mod 6);"
  "     nu Z(n: Nat) = W(n) || X((n + 2) mod 6);"
  "     mu W(n: Nat) = val(n > 3) || Z((n + 1) mod 6);"
  "init X(0);"};

using option_setter = std::function<void(pbes_system::symbolic_reachability_options&)>;

// The modes to test, each compared with the default breadth-first exploration. With several threads, the default
// applies the groups in parallel, whereas --chaining and --saturation apply them one after another.
static const std::vector<std::pair<std::string, option_setter>> variants = {
  {"--cached", [](pbes_system::symbolic_reachability_options& o) { o.cached = true; }},
  {"--chaining", [](pbes_system::symbolic_reachability_options& o) { o.chaining = true; }},
  {"--saturation", [](pbes_system::symbolic_reachability_options& o) { o.saturation = true; }},
  {"--recursive-saturation --cached", [](pbes_system::symbolic_reachability_options& o) { o.recursive_saturation = true; o.cached = true; }},
  {"--recursive-saturation --cached --deadlock", [](pbes_system::symbolic_reachability_options& o) { o.recursive_saturation = true; o.cached = true; o.detect_deadlocks = true; }},
  {"--reach --cached", [](pbes_system::symbolic_reachability_options& o) { o.reach = true; o.cached = true; }},
  {"--reach --cached --deadlock", [](pbes_system::symbolic_reachability_options& o) { o.reach = true; o.cached = true; o.detect_deadlocks = true; }},
  {"--reorder=random", [](pbes_system::symbolic_reachability_options& o) { o.variable_order = "random"; }},
  {"--reorder=random --saturation", [](pbes_system::symbolic_reachability_options& o) { o.variable_order = "random"; o.saturation = true; }},
};

/// \returns The variable order '1 2 ... n-1 0', which stores the propositional variable (position 0 of the state
///          vector) at the last level and keeps the parameters in their order.
static std::string propvar_last_order(const pbes_system::pbes& p)
{
  const pbes_system::srf_pbes srf = pbes_system::preprocess<false>(p, pbes_system::symbolic_reachability_options());
  const std::size_t n = srf.equations().front().variable().parameters().size() + 1;
  std::string result;
  for (std::size_t i = 1; i < n; i++)
  {
    result += std::to_string(i) + " ";
  }
  return result + "0";
}

/// \returns The answer, and the number of reachable vertices.
static std::pair<bool, double> solve(const pbes_system::pbes& p, const pbes_system::symbolic_reachability_options& options)
{
  pbes_system::srf_pbes srf = pbes_system::preprocess<false>(p, options);
  pbes_system::pbesreach_algorithm reach(srf, options);
  reach.run();
  if (reach.solution_found())
  {
    return {sylvan::ldds::includes(reach.partial_solution().winning[0], reach.initial_state()), sylvan::ldds::satcount(reach.V())};
  }
  pbes_system::symbolic_parity_game G(reach.pbes(),
    reach.summand_groups(),
    reach.data_index(),
    reach.propvar_level(),
    reach.V(),
    options.no_relprod,
    options.chaining,
    options.compute_strategy,
    options.strategy_repr);
  pbes_system::symbolic_pbessolve_algorithm solver(G, options.check_strategy, options.compute_strategy);
  auto [result, solution] = solver.solve(reach.initial_state(), reach.V(), reach.deadlocks(), reach.partial_solution());
  return {result, sylvan::ldds::satcount(reach.V())};
}

/// \brief Checks that the lookup allows every move of the strategy. For layers, also checks that the S_i are disjoint
///        and that the lookup finds layer i for every vertex in S_i.
static void check_lookup(const pbes_system::symbolic_strategy& strategy)
{
  BOOST_CHECK(strategy.has_disjoint_layers());
  const pbes_system::symbolic_strategy_lookup lookup(strategy);
  for (std::size_t i = 0; i < strategy.layers().size(); ++i)
  {
    for (const std::vector<std::uint32_t>& x: sylvan::ldds::ldd_solutions(strategy.layers()[i].first))
    {
      BOOST_CHECK(lookup.find_layer(x) == std::optional<std::size_t>(i));
    }
  }
  for (const std::vector<std::uint32_t>& pair: sylvan::ldds::ldd_solutions(strategy.relation()))
  {
    std::vector<std::uint32_t> x;
    std::vector<std::uint32_t> y;
    for (std::size_t i = 0; i < pair.size(); i += 2)
    {
      x.push_back(pair[i]);
      y.push_back(pair[i + 1]);
    }
    BOOST_CHECK(lookup.successors(x).contains(y));
  }
}

/// \returns The strategy as the second instantiation reads it: every vertex in a set S_i may move to the successors
///          in the T of the layer that the lookup finds for it.
static sylvan::ldds::ldd lookup_relation(const pbes_system::symbolic_strategy& strategy)
{
  using namespace sylvan::ldds;
  if (strategy.representation() == pbes_system::strategy_representation::relation)
  {
    return strategy.relation();
  }
  const pbes_system::symbolic_strategy_lookup lookup(strategy);
  ldd domain = empty_set();
  for (const pbes_system::symbolic_strategy::layer& l: strategy.layers())
  {
    domain = union_(domain, l.first);
  }
  ldd result = empty_set();
  for (const std::vector<std::uint32_t>& x: ldd_solutions(domain))
  {
    const std::optional<std::size_t> i = lookup.find_layer(x);
    BOOST_CHECK(i.has_value());
    if (i)
    {
      result = union_(result, merge(cube(x), strategy.layers()[*i].second));
    }
  }
  return result;
}

/// A strategy as a set of (vertex, successor) pairs, each the interleaved values of the levels.
using decoded_strategy = std::set<std::vector<data::data_expression>>;

/// \returns The strategy relation R with every LDD value replaced by its data expression. The parallel exploration
///          numbers the values in a nondeterministic order, so only decoded strategies can be compared between runs.
static decoded_strategy decode(const sylvan::ldds::ldd& R,
  const std::vector<symbolic::data_expression_index>& data_index)
{
  decoded_strategy result;
  for (const std::vector<std::uint32_t>& pair: sylvan::ldds::ldd_solutions(R))
  {
    std::vector<data::data_expression> values;
    for (std::size_t i = 0; i < pair.size(); ++i)
    {
      values.push_back(data_index[i / 2][pair[i]]);
    }
    result.insert(values);
  }
  return result;
}

/// \returns The answer and the strategies of both players, computed as pbessolvesymbolic does when evidence is
///          requested, with --check-strategy. With aggressive exploration, the game may be solved partially.
template<typename PbesReachAlgorithm>
static std::pair<bool, std::array<decoded_strategy, 2>> solve_with_strategy(const pbes_system::pbes& p,
  const pbes_system::symbolic_reachability_options& options)
{
  using namespace sylvan::ldds;
  pbes_system::srf_pbes srf = pbes_system::preprocess<false>(p, options);
  PbesReachAlgorithm reach(srf, options);
  reach.run();
  const ldd V = union_(reach.V(), reach.I());
  pbes_system::symbolic_parity_game G(reach.pbes(),
    reach.summand_groups(),
    reach.data_index(),
    reach.propvar_level(),
    V,
    options.no_relprod,
    options.chaining,
    true,
    options.strategy_repr);
  pbes_system::symbolic_pbessolve_algorithm solver(G, options.check_strategy, true);
  pbes_system::symbolic_solution_t solution(true, options.strategy_repr);
  if (reach.I() == empty_set())
  {
    solution = std::get<1>(solver.solve(reach.initial_state(), V, reach.deadlocks(), reach.partial_solution()));
  }
  else
  {
    solution = solver.partial_solve(reach.initial_state(), V, reach.I(), reach.deadlocks(), reach.partial_solution());
  }
  BOOST_CHECK(solution.solution_found(reach.initial_state()));
  std::array<decoded_strategy, 2> decoded;
  for (std::size_t player = 0; player < 2; ++player)
  {
    const std::optional<pbes_system::symbolic_strategy>& strategy = solution.strategy[player];
    BOOST_CHECK(strategy.has_value());
    if (strategy)
    {
      check_lookup(*strategy);
      decoded[player] = decode(lookup_relation(*strategy), reach.data_index());
    }
  }
  return {includes(solution.winning[0], reach.initial_state()), decoded};
}

/// \brief Checks that the second instantiation reads the same strategy from the layers as from the relation
///        representation, for all solve strategies that compute strategies.
static void check_strategy_representations(const pbes_system::pbes& p, bool expected_answer)
{
  for (const std::size_t solve_strategy: {0, 1, 2, 3, 4, 7})
  {
    for (const bool chaining: {false, true})
    {
      std::array<std::pair<bool, std::array<decoded_strategy, 2>>, 2> results;
      for (const pbes_system::strategy_representation r:
        {pbes_system::strategy_representation::relation, pbes_system::strategy_representation::layers})
      {
        pbes_system::symbolic_reachability_options options;
        options.solve_strategy = solve_strategy;
        options.aggressive = true;
        options.chaining = chaining;
        options.detect_deadlocks = true; // as pbessolvesymbolic does without --total
        options.compute_strategy = true;
        options.check_strategy = true;
        options.strategy_repr = r;
        results[static_cast<std::size_t>(r)]
          = solve_strategy == 0 ? solve_with_strategy<pbes_system::pbesreach_algorithm>(p, options)
                                : solve_with_strategy<pbes_system::pbesreach_algorithm_partial>(p, options);
      }
      BOOST_TEST_CONTEXT("-s" << solve_strategy << (chaining ? " --chaining" : "") << " on " << p)
      {
        BOOST_CHECK_EQUAL(results[0].first, expected_answer);
        BOOST_CHECK_EQUAL(results[1].first, expected_answer);
        BOOST_CHECK(results[0].second == results[1].second);
      }
    }
  }
}

/// \brief Checks the lookup on n layers (S_i, T_i) with S_i = {[i, 0], [i, 1]} and T_i = {[10 + i, i]}, in both
///        representations.
static void check_lookup_edge_cases(std::size_t n)
{
  using namespace sylvan::ldds;
  for (const pbes_system::strategy_representation r:
    {pbes_system::strategy_representation::relation, pbes_system::strategy_representation::layers})
  {
    BOOST_TEST_CONTEXT(n << " layers as " << r)
    {
      pbes_system::symbolic_strategy strategy(r);
      for (std::uint32_t i = 0; i < n; ++i)
      {
        strategy.add(union_(cube({i, 0}), cube({i, 1})), cube({10 + i, i}));
      }
      BOOST_CHECK(strategy.has_disjoint_layers());
      const pbes_system::symbolic_strategy_lookup lookup(strategy);
      for (std::uint32_t i = 0; i < n; ++i)
      {
        for (const std::vector<std::uint32_t>& x: {std::vector<std::uint32_t>{i, 0}, std::vector<std::uint32_t>{i, 1}})
        {
          if (r == pbes_system::strategy_representation::layers)
          {
            BOOST_CHECK(lookup.find_layer(x) == std::optional<std::size_t>(i));
          }
          const pbes_system::strategy_successors successors = lookup.successors(x);
          for (std::uint32_t j = 0; j < n; ++j)
          {
            BOOST_CHECK_EQUAL(successors.contains({10 + j, j}), i == j);
          }
          BOOST_CHECK(!successors.contains(x));
        }
      }
      const std::vector<std::uint32_t> outside{99, 0};
      BOOST_CHECK(!lookup.find_layer(outside).has_value());
      BOOST_CHECK(!lookup.successors(outside).contains({10, 0}));
    }
  }
}

// NOLINTNEXTLINE(cppcoreguidelines-pro-type-cstyle-cast)
TASK_DECL_0(bool, strategy_lookup_test_task);
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define strategy_lookup_test_task() RUN(strategy_lookup_test_task)

// NOLINTNEXTLINE(cppcoreguidelines-pro-type-cstyle-cast)
TASK_IMPL_0(bool, strategy_lookup_test_task)
{
  using namespace sylvan::ldds;
  for (const std::size_t n: {0, 1, 2, 3, 5})
  {
    check_lookup_edge_cases(n);
  }

  pbes_system::symbolic_strategy relation(pbes_system::strategy_representation::relation);
  pbes_system::symbolic_strategy layers(pbes_system::strategy_representation::layers);
  layers.add(cube({0, 0}), cube({1, 0}));
  BOOST_CHECK_THROW(relation.add(layers), mcrl2::runtime_error);

#ifdef NDEBUG // add asserts that the layers are disjoint
  layers.add(union_(cube({0, 0}), cube({2, 0})), cube({3, 0}));
  BOOST_CHECK(!layers.has_disjoint_layers());
#endif
  return true;
}

// Sylvan operations must be executed by a Lace worker, so the test body runs as a Lace task.
// NOLINTNEXTLINE(cppcoreguidelines-pro-type-cstyle-cast)
TASK_DECL_0(bool, pbesreach_test_task);
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define pbesreach_test_task() RUN(pbesreach_test_task)

// NOLINTNEXTLINE(cppcoreguidelines-pro-type-cstyle-cast)
TASK_IMPL_0(bool, pbesreach_test_task)
{
  for (const std::string& text: pbess)
  {
    const pbes_system::pbes p = pbes_system::txt2pbes(text);
    const auto [expected_answer, expected_vertices] = solve(p, pbes_system::symbolic_reachability_options());
    BOOST_CHECK(expected_vertices > 0);
    check_strategy_representations(p, expected_answer);
    for (const auto& [name, set_options]: variants)
    {
      pbes_system::symbolic_reachability_options options;
      set_options(options);
      BOOST_TEST_CONTEXT("variant " << name << " on " << text)
      {
        const auto [answer, vertices] = solve(p, options);
        BOOST_CHECK_EQUAL(answer, expected_answer);
        BOOST_CHECK_EQUAL(vertices, expected_vertices);
      }
    }

    // A user defined order that stores the propositional variable at the last level.
    const std::string order = propvar_last_order(p);
    for (bool saturation: {false, true})
    {
      pbes_system::symbolic_reachability_options options;
      options.variable_order = order;
      options.saturation = saturation;
      BOOST_TEST_CONTEXT("variant --reorder='" << order << "'" << (saturation ? " --saturation" : "") << " on " << text)
      {
        const auto [answer, vertices] = solve(p, options);
        BOOST_CHECK_EQUAL(answer, expected_answer);
        BOOST_CHECK_EQUAL(vertices, expected_vertices);
      }
    }
  }
  return true;
}

BOOST_AUTO_TEST_CASE(modes_agree)
{
  lace_start(4, 0); // several workers, so that the parallel code paths run
  sylvan::sylvan_set_limits(256 * 1024 * 1024, 1, 4);
  sylvan::sylvan_init_package();
  sylvan::sylvan_init_ldd();
  sylvan::ldds::initialise();

  strategy_lookup_test_task();
  pbesreach_test_task();

  sylvan::sylvan_quit();
  lace_stop();
}

#endif // MCRL2_ENABLE_SYLVAN

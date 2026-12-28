// Author(s): Jeroen Keiren, Wieger Wesselink
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file rewriter_test.cpp
/// \brief Add your file description here.

#define BOOST_TEST_MODULE rewriter_test
#include "mcrl2/data/detail/one_point_rule_preprocessor.h"
#include "mcrl2/data/detail/parse_substitution.h"
#include "mcrl2/data/detail/rewrite_strategies.h"
#include "mcrl2/data/detail/test_rewriters.h"
#include "mcrl2/data/print.h"
#include "mcrl2/data/replace.h"
#include "mcrl2/data/rewriter.h"
#include "mcrl2/data/rewriters/simplify_rewriter.h"
#include "mcrl2/data/substitutions/mutable_map_substitution.h"

#include <random>

#include <boost/test/included/unit_test.hpp>

using namespace mcrl2;
using namespace mcrl2::core;
using namespace mcrl2::data;

data::rewriter make_data_rewriter(const data_specification& data_spec)
{
  data::rewriter datar(data_spec);
  return datar;
}

struct A
{
  data::rewriter& r_;

  A(data::rewriter& r)
    : r_(r)
  { }
};

A make_A(data::rewriter& d)
{
  A result(d);
  return result;
}

BOOST_AUTO_TEST_CASE(test1)
{
  using namespace mcrl2::data::sort_nat;

  std::string DATA_SPEC1 =
    "sort D = struct d1(Nat)?is_d1 | d2(arg2:Nat)?is_d2;\n"
    ;
  data_specification data = parse_data_specification(DATA_SPEC1);
  rewriter datar(data);
  variable x("x", sort_nat::nat());
  variable y("y", sort_nat::nat());
  variable z("z", sort_nat::nat());
  data_expression t = datar(greater(minimum(x,y), z));

  BOOST_CHECK(datar(plus(parse_data_expression("1"),
                         parse_data_expression("2"))) == datar(parse_data_expression("3")));

  // copy a rewriter
  data::rewriter datar1 = datar;
  t = datar1(greater(minimum(x,y), z));

  // rewriter as return value
  data::rewriter datar2 = make_data_rewriter(data);
  t = datar2(greater(minimum(x,y), z));

  A a(datar);
  data_expression qa = a.r_(t);

  A b = a;
  data_expression qb = b.r_(t);

  A c = make_A(datar);
  data_expression qc = c.r_(t);
}

BOOST_AUTO_TEST_CASE(test2)
{
  using namespace mcrl2::data::sort_nat;

  data_specification data_spec;

  data_spec.add_context_sort(nat());

  rewriter r(data_spec);
  data_expression d1 = parse_data_expression("2+7");
  data_expression d2 = parse_data_expression("4+5");
  BOOST_CHECK(r(d1) == r(d2));

  data::variable_list variables = parse_variables("m, n: Pos;");
  data::rewriter::substitution_type sigma;
  sigma[atermpp::down_cast<variable>(parse_data_expression("m", variables))] = r(parse_data_expression("3"));
  sigma[atermpp::down_cast<variable>(parse_data_expression("n", variables))] = r(parse_data_expression("4"));

  // Rewrite two data expressions, and check if they are the same
  d1 = parse_data_expression("m+n", variables);
  d2 = parse_data_expression("7");
  BOOST_CHECK(r(d1, sigma) == r(d2));
}

template <typename Rewriter>
void test_expressions(Rewriter R, std::string const& expr1, std::string const& expr2, std::string const& declarations, const data_specification& data_spec, const std::string& substitution_text)
{
  data::rewriter::substitution_type sigma;
  data::detail::parse_substitution(substitution_text, sigma, data_spec);
  data_expression d1 = parse_data_expression(expr1, parse_variables(declarations), data_spec);
  data_expression d2 = parse_data_expression(expr2, parse_variables(declarations), data_spec);
  data_expression rd1 = R(d1, sigma);
  data_expression rd2 = R(d2);
  if (rd1 != rd2)
  {
    BOOST_CHECK(rd1 == rd2);
    std::cout << "--- failed test --- " << expr1 << " -> " << expr2 << std::endl;
    std::cout << "d1           " << atermpp::aterm(d1) << std::endl;
    std::cout << "d2           " << atermpp::aterm(d2) << std::endl;
    std::cout << "sigma\n      " << sigma << std::endl;
    std::cout << "R(d1, sigma) " << rd1 << std::endl;
    std::cout << "R(d2)        " << rd2 << std::endl;
  }
}

BOOST_AUTO_TEST_CASE(test4)
{
  data_specification data_spec;

  data::rewriter R(data_spec);

  std::string expr1 = "exists b: Bool. if(c, c, b)";
  std::string expr2 = "exists b: Bool. if(true, true, b)";
  std::string sigma = "[c: Bool := true]";
  test_expressions(R, expr1, expr2, "c: Bool;", data_spec, sigma);
}

BOOST_AUTO_TEST_CASE(test5) // Test set difference for finite sets.
{
  std::string DATA_SPEC1 =
    "map f,g:FSet(Bool);\n"
    "eqn f=({false}-{true})-{false};\n"
    "    g={};\n"
    ;
  data_specification data_spec = parse_data_specification(DATA_SPEC1);
  data::rewriter R(data_spec);

  std::string expr1 = "f";
  std::string expr2 = "g";
  std::string sigma = "[c: Bool := true]";
  test_expressions(R, expr1, expr2, "c: Bool;", data_spec, sigma);
}

BOOST_AUTO_TEST_CASE(allocation_test)
{
  data_specification data_spec;
  std::shared_ptr< data::rewriter > R_heap(new data::rewriter(data_spec));
  data::rewriter                    R_stack(data_spec);

  R_stack(parse_data_expression("1 == 2"));
  R_stack(parse_data_expression("1 == 2"));

  (*R_heap)(parse_data_expression("1 == 2"));
  (*R_heap)(parse_data_expression("1 == 2"));
}

BOOST_AUTO_TEST_CASE(one_point_rule_preprocessor_test)
{
  using namespace data::detail;

  test_rewriters(N(one_point_rule_preprocessor()), N(I), "!(true && false)", "!(true) || !(false)");
  test_rewriters(N(one_point_rule_preprocessor()), N(I), "!!b", "b");
  test_rewriters(N(one_point_rule_preprocessor()), N(I), "!!!!b", "b");
  test_rewriters(N(one_point_rule_preprocessor()), N(I), "!(b1 && b2 && b3)", "!b1 || !b2 || !b3");
  test_rewriters(N(one_point_rule_preprocessor()), N(I), "!(b1 || b2 || b3)", "!b1 && !b2 && !b3");
  test_rewriters(N(one_point_rule_preprocessor()), N(I), "!(b1 == b2)", "b1 != b2");
  test_rewriters(N(one_point_rule_preprocessor()), N(I), "!(b1 != b2)", "b1 == b2");
  test_rewriters(N(one_point_rule_preprocessor()), N(I), "!(b1 == b2 && b1 == b3)", "b1 != b2 || b1 != b3");
  test_rewriters(N(one_point_rule_preprocessor()), N(I), "!(b1 != b2 || b1 != b3)", "b1 == b2 && b1 == b3");
  test_rewriters(N(one_point_rule_preprocessor()), N(I), "!(n1 != n2 || n1 != n2 + 1)", "n1 == n2 && n1 == n2 + 1");
}

BOOST_AUTO_TEST_CASE(simplify_rewriter_test)
{
  using data::detail::N;
  using data::detail::I;

  data::simplify_rewriter R;
  test_rewriters(N(R), N(I), "!(true && false)", "true");
  test_rewriters(N(R), N(I), "exists n:Nat, b:Bool. b", "exists b:Bool. b");
  test_rewriters(N(R), N(I), "forall b:Bool. !!b", "forall b:Bool. b");
}

// The testcase below corresponds to ticket #1426. 
BOOST_AUTO_TEST_CASE(test_lambda_expression)
{
  data_specification data_spec;
  data::rewriter R(data_spec);

  std::string expr1 = "(lambda t: Real. true)(t) && (lambda s1: Pos, t: Real. 1 == s1)(2, u)";
  std::string expr2 = "false";
  std::string sigma = "[]";
  test_expressions(R, expr1, expr2, "t,u: Real;", data_spec, sigma);
}

// The testcase below corresponds to ticket #1428 which indicated
// that the generated rules for equality were erroneous. Their bound variables were equal
// f == g = forall x0,x0: Nat. f(x0, x0) == g(x0, x0)
BOOST_AUTO_TEST_CASE(test_equality_on_functions)
{
  std::string DATA_SPEC1 =
    "map f,g:Nat#Nat->Nat;\n"
    "var x,y:Nat; \n"
    "eqn f(x,y) = x+y;\n"
    "    g(x,y) = x+x;\n"
    ;

  data_specification data_spec = parse_data_specification(DATA_SPEC1);
  data::rewriter R(data_spec);

  std::string expr1 = "f==g";
  std::string expr2 = "false";
  std::string sigma = "[]";
  test_expressions(R, expr1, expr2, "", data_spec, sigma);
}

// The testcase below corresponds to ticket #1461 which indicated
// that rewriting enumerated functions failed as the if function would be removed
// from the rewriters if it does not occur explicitly in the specification. 
BOOST_AUTO_TEST_CASE(test_enumeration_of_functions)
{
  std::string DATA_SPEC1 =
    "sort Hat = struct black | white;"
    ;

  data_specification data_spec = parse_data_specification(DATA_SPEC1);
  // For this test it is essential that unnecessary equations are removed. 
  data::rewriter R(data_spec,used_data_equation_selector(data_spec,std::set<function_symbol>()));

  std::string expr1 = "exists f:Hat->Hat.f(black)!=f(white)";
  std::string expr2 = "true";
  std::string sigma = "[]";
  test_expressions(R, expr1, expr2, "", data_spec, sigma);
}

// The testcase checks whether the function @gtesubtb(b, p, q) is correctly
// define. In September 2026 Claude found that it was not, as a rule of
// the shape igtesubtb(b, @c1, @cDub(c, q))=@c0 was missing. 
BOOST_AUTO_TEST_CASE(test_subtraction_of_bags)
{
  std::string DATA_SPEC1 =
    "sort Hat = Bag(Nat);"
    ;

  data_specification data_spec = parse_data_specification(DATA_SPEC1);
  // For this test it is essential that unnecessary equations are removed. 
  data::rewriter R(data_spec); // Do not remove rewrite rules. 

  std::string expr1 = "count(0, {n: Nat | 1} - {n: Nat | 2})";
  std::string expr2 = "0";
  std::string sigma = "[]";
  test_expressions(R, expr1, expr2, "", data_spec, sigma);
}

#ifdef MCRL2_ENABLE_MACHINENUMBERS
namespace
{

const std::string machine_number_variables = "x, y: Nat; p, q: Pos; i, j: Int;";

std::vector<variable> machine_number_variable_vector(const data_specification& spec)
{
  std::vector<variable> result;
  parse_variables(machine_number_variables, std::back_inserter(result), spec);
  return result;
}

// A data specification with Pos, Nat and Int.
data_specification machine_number_specification()
{
  data_specification result;
  result.add_context_sort(sort_int::int_());
  return result;
}

std::string rewrite_and_print(const std::string& text, const rewriter& R, const data_specification& spec)
{
  const std::vector<variable> variables = machine_number_variable_vector(spec);
  return pp(R(parse_data_expression(text, variables, spec)));
}

// Open terms: every user mapping of Pos, Nat and Int applied to variables only, and to one variable and one
// constant around the word boundary, in both orders. exp with an open base and an exponent of at least 2^64 - 1 is
// left out, as its normal form is a huge product.
std::vector<std::string> machine_number_open_terms()
{
  const std::vector<std::string> variables = {"x", "y", "p", "q", "i", "j"};
  const std::vector<std::string> constants
    = {"0", "1", "2", "18446744073709551615", "18446744073709551616", "18446744073709551617"};
  const std::vector<std::string> unary
    = {"succ", "pred", "abs", "sqrt", "Pos2Nat", "Nat2Pos", "Nat2Int", "Int2Nat", "Pos2Int", "Int2Pos"};
  const std::vector<std::string> infix = {"+", "-", "*", "div", "mod", "==", "<", "<=", ">", ">="};
  const std::vector<std::string> prefix = {"max", "min", "exp"};
  const auto binary = [&](const std::string& a, const std::string& b, bool with_exp, std::vector<std::string>& out)
  {
    for (const std::string& op: infix)
    {
      out.push_back(a + " " + op + " " + b);
    }
    for (const std::string& f: prefix)
    {
      if (f != "exp" || with_exp)
      {
        out.push_back(f + "(" + a + ", " + b + ")");
      }
    }
  };

  std::vector<std::string> result;
  for (const std::string& v: variables)
  {
    for (const std::string& f: unary)
    {
      result.push_back(f + "(" + v + ")");
    }
    result.push_back("-" + v);
  }
  for (const std::string& a: variables)
  {
    for (const std::string& b: variables)
    {
      binary(a, b, true, result);
    }
  }
  for (const std::string& v: variables)
  {
    for (const std::string& c: constants)
    {
      binary(v, c, c.size() < 4, result);
      binary(c, v, true, result);
    }
  }
  // A sum as an operand of an operator that binds more strongly: its normal form may be wrapped in @cInt or a numeric
  // cast, which must keep the parentheses.
  const std::vector<std::string> sums = {"x + 1", "p + 1", "x + p", "x + y", "x - y", "i + 1"};
  const std::vector<std::string> stronger = {"*", "div", "mod"};
  for (const std::string& s: sums)
  {
    for (const std::string& v: variables)
    {
      for (const std::string& op: stronger)
      {
        result.push_back("(" + s + ") " + op + " " + v);
        result.push_back(v + " " + op + " (" + s + ")");
      }
    }
  }
  return result;
}

// Check that s1 is s2 or one of its subsorts in Pos, Nat, Int.
bool is_numeric_subsort(const sort_expression& s1, const sort_expression& s2)
{
  const std::vector<sort_expression> order = {sort_pos::pos(), sort_nat::nat(), sort_int::int_()};
  const std::vector<sort_expression>::const_iterator i1 = std::find(order.begin(), order.end(), s1);
  const std::vector<sort_expression>::const_iterator i2 = std::find(order.begin(), order.end(), s2);
  return s1 == s2 || (i1 != order.end() && i2 != order.end() && i1 <= i2);
}

// A closed value of sort s: a word boundary or a small random number, or only a small one if small is true.
data_expression random_value(const sort_expression& s, std::mt19937_64& generator, bool small)
{
  const std::vector<std::string> boundaries
    = {"0", "1", "2", "18446744073709551615", "18446744073709551616", "18446744073709551617"};
  const std::size_t k = generator() % (2 * boundaries.size());
  std::string value = small || k >= boundaries.size() ? std::to_string(generator() % (small ? 4 : 20)) : boundaries[k];
  if (s == sort_pos::pos())
  {
    return sort_pos::pos(value == "0" ? "1" : value);
  }
  if (s == sort_nat::nat())
  {
    return sort_nat::nat(value);
  }
  assert(s == sort_int::int_());
  return sort_int::int_(generator() % 2 == 0 && value != "0" ? "-" + value : value);
}

} // namespace

// The normal forms of open terms are printed in user syntax, with the operands in the order of the internal term.
BOOST_AUTO_TEST_CASE(machine_number_open_normal_forms)
{
  const data_specification spec = machine_number_specification();
  const std::vector<std::pair<std::string, std::string>> cases = {
    {"x div 2", "x div 2"},
    {"x mod 2", "x mod 2"},
    {"x div p", "x div p"},
    {"x mod p", "x mod p"},
    {"x + 1", "x + 1"},
    {"x + 2", "x + 2"},
    {"x + p", "x + p"},
    {"p + x", "x + p"},
    {"p + 0", "0 + p"},
    {"p * 1", "p * 1"},
    {"p * 2", "p * 2"},
    {"p * 18446744073709551616", "p * 18446744073709551616"},
    {"succ(p)", "p + 1"},
    {"pred(x)", "if(x == 0, -1, max(0, x - 1))"},
    {"p - 1", "max(0, p - 1)"},
    {"x - y", "x - y"},
    {"max(p, x)", "max(p, x)"},
    {"max(x, p)", "max(p, x)"},
    {"max(x, 1)", "max(1, x)"},
  };
  for (const data::rewrite_strategy strategy: data::detail::get_test_rewrite_strategies(false))
  {
    const rewriter R(spec, strategy);
    for (const auto& [text, expected]: cases)
    {
      const std::string printed = rewrite_and_print(text, R, spec);
      BOOST_CHECK_MESSAGE(printed == expected,
        "strategy " << strategy << ": " << text << " is printed as " << printed << ", expected " << expected);
    }
  }
}

// For every open term t, the printed normal form s of t contains no internal mapping, s can be parsed back into a
// term t' of the same sort or a subsort, and t and t' have the same value for closed substitutions.
BOOST_AUTO_TEST_CASE(machine_number_printed_normal_forms_have_the_same_value)
{
  const data_specification spec = machine_number_specification();
  const std::vector<variable> variables = machine_number_variable_vector(spec);
  for (const data::rewrite_strategy strategy: data::detail::get_test_rewrite_strategies(false))
  {
    const rewriter R(spec, strategy);
    std::mt19937_64 generator(20261205);
    std::size_t number_of_terms = 0;
    for (const std::string& text: machine_number_open_terms())
    {
      data_expression t;
      try
      {
        t = parse_data_expression(text, variables, spec);
      }
      catch (const mcrl2::runtime_error&)
      {
        continue; // The operands do not fit the mapping, such as x div y with y: Nat.
      }
      ++number_of_terms;
      const std::string printed = pp(R(t));
      BOOST_CHECK_MESSAGE(printed.find('@') == std::string::npos,
        "strategy " << strategy << ": " << text << " is printed as " << printed);
      data_expression t_printed;
      try
      {
        t_printed = parse_data_expression(printed, variables, spec);
      }
      catch (const mcrl2::runtime_error& e)
      {
        BOOST_ERROR("strategy " << strategy << ": " << text << " is printed as " << printed
                                << ", which cannot be parsed: " << e.what());
        continue;
      }
      // Numeric casts such as Pos2Nat are not printed, so the parsed term may have a smaller sort.
      BOOST_CHECK_MESSAGE(is_numeric_subsort(t_printed.sort(), t.sort()),
        "strategy " << strategy << ": " << text << " of sort " << t.sort() << " is printed as " << printed
                    << ", which is parsed with sort " << t_printed.sort());
      // exp gets small arguments, as its value grows quickly.
      const bool small = text.starts_with("exp(");
      for (int k = 0; k < 3; ++k)
      {
        mutable_map_substitution<> sigma;
        for (const variable& v: variables)
        {
          sigma[v] = random_value(v.sort(), generator, small);
        }
        const std::string value = pp(R(t, sigma));
        const std::string value_printed = pp(R(t_printed, sigma));
        BOOST_CHECK_MESSAGE(value == value_printed,
          "strategy " << strategy << ": " << text << " is printed as " << printed << "; with " << sigma
                      << " the values are " << value << " and " << value_printed);
      }
    }
    BOOST_TEST_MESSAGE("strategy " << strategy << ": " << number_of_terms << " terms");
    BOOST_CHECK(number_of_terms > 1000);
  }
}
// Each printing case for an internal term preserves the value: the printed form of an internal term t, built directly,
// is parsed back into t', and t and t' have the same value for closed substitutions.
BOOST_AUTO_TEST_CASE(machine_number_printed_internal_terms_have_the_same_value)
{
  const data_specification spec = machine_number_specification();
  const variable p("p", sort_pos::pos());
  const variable q("q", sort_pos::pos());
  const variable n("n", sort_nat::nat());
  const variable m("m", sort_nat::nat());
  const std::vector<variable> variables = {p, q, n, m};
  const machine_number zero(0);
  const machine_number four(4);
  const machine_number max(std::numeric_limits<std::size_t>::max());
  const std::vector<data_expression> terms = {
    sort_pos::concat_digit_pos(p, zero),
    sort_pos::concat_digit_pos(p, max),
    sort_nat::concat_digit_nat(p, zero),
    sort_nat::concat_digit_nat(p, max),
    sort_nat::concat_digit_nat(sort_pos::succpos(p), zero),
    sort_nat::concat_digit_nat(sort_pos::times_digit(p, four), max),
    sort_nat::times(sort_nat::pos2nat(sort_pos::succpos(p)), m),
    sort_pos::times(sort_pos::concat_digit_pos(p, zero), q),
    sort_pos::succpos(p),
    sort_nat::succ_nat(n),
    sort_nat::equals_zero(n),
    sort_pos::times_digit(p, four),
    sort_pos::times_digit(p, max),
    sort_pos::times_base(p),
    sort_pos::plus_shift(p, q),
    sort_pos::times_overflow(p, four, zero),
    sort_pos::times_overflow(p, four, machine_number(3)),
    sort_pos::times_overflow(p, max, max),
    if_(sort_pos::equals_one(p),
      sort_pos::most_significant_digit_pos(max),
      sort_pos::concat_digit_pos(sort_pos::pos_predecessor(p), max)),
    sort_nat::div_nat(sort_nat::nat(17), sort_nat::nat(0)),
    sort_nat::div_nat(n, sort_nat::pos2nat(p)),
    sort_nat::div_nat(n, sort_nat::nat(2)),
    sort_nat::div_nat(n, m),
    sort_nat::mod_nat(sort_nat::nat(17), sort_nat::nat(0)),
    sort_nat::mod_nat(n, sort_nat::pos2nat(p)),
    sort_nat::mod_nat(n, sort_nat::nat(2)),
    sort_nat::mod_nat(n, m),
    sort_nat::times(sort_nat::div_nat(n, sort_nat::nat(2)), m),
    sort_nat::monus_pos(p, q),
    sort_nat::monus_pos(sort_nat::succ(n), sort_nat::succ(m)),
    sort_nat::monus_pos(sort_nat::succ(n), sort_pos::pos(3)),
    sort_nat::monus_pos(sort_pos::pos(3), sort_nat::succ(n)),
    sort_nat::succ(sort_nat::plus(n, sort_nat::pred(p))),
    sort_nat::succ(sort_nat::plus(n, sort_nat::nat(0))),
    sort_nat::succ(sort_nat::plus(n, sort_nat::most_significant_digit_nat(max))),
    if_(less(sort_nat::pred(p), n), sort_nat::nat2pos(n), p),
    if_(less(sort_nat::nat(2), n), sort_nat::nat2pos(n), sort_pos::pos(3)),
  };
  for (const data::rewrite_strategy strategy: data::detail::get_test_rewrite_strategies(false))
  {
    const rewriter R(spec, strategy);
    std::mt19937_64 generator(20261206);
    for (const data_expression& t: terms)
    {
      const std::string printed = pp(t);
      data_expression t_printed;
      try
      {
        t_printed = parse_data_expression(printed, variables, spec);
      }
      catch (const mcrl2::runtime_error& e)
      {
        BOOST_ERROR(printed << " cannot be parsed: " << e.what());
        continue;
      }
      BOOST_CHECK_MESSAGE(is_numeric_subsort(t_printed.sort(), t.sort()),
        printed << " is parsed with sort " << t_printed.sort() << " instead of " << t.sort());
      for (int k = 0; k < 20; ++k)
      {
        mutable_map_substitution<> sigma;
        for (const variable& v: variables)
        {
          sigma[v] = R(random_value(v.sort(), generator, false));
        }
        // The internal term is not a normal form, so its value is that of the term with the substitution applied.
        const data_expression value = R(replace_variables(t, sigma));
        const std::string value_printed = pp(R(t_printed, sigma));
        BOOST_CHECK_MESSAGE(pp(value) == value_printed,
          "strategy " << strategy << ": " << printed << " with " << sigma << " has value " << value_printed
                      << " instead of " << value);
      }
    }
  }
}
#endif // MCRL2_ENABLE_MACHINENUMBERS

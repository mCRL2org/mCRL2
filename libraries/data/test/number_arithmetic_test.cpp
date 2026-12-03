// Author(s): Jeroen Keiren
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file number_arithmetic_test.cpp
/// \brief Differential tests of the arithmetic on Pos, Nat, Int and Real.
///
/// Every user operation is applied to boundary values (around powers of 2^64) and to random values
/// of up to six machine words. The expected value is computed with arbitrary precision arithmetic
/// (boost::multiprecision), and enters the rewriter as a decimal numeral. The arithmetic tests
/// therefore only depend on the values of terms, not on how numbers are represented internally.

#define BOOST_TEST_MODULE number_arithmetic_test
#include <boost/test/included/unit_test.hpp>

#include <boost/multiprecision/cpp_int.hpp>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iterator>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "mcrl2/data/detail/rewrite_strategies.h"
#include "mcrl2/data/real.h"
#include "mcrl2/data/rewriter.h"
#include "mcrl2/data/standard_utility.h"

using namespace mcrl2;
using namespace mcrl2::data;

using big_integer = boost::multiprecision::cpp_int;
using big_rational = boost::multiprecision::cpp_rational;

namespace
{

/// \brief The number of bits of a word, and the largest number of words of an operand. The operands
/// lie around powers of the number of values of a word. Without machine numbers, numbers are
/// represented in binary, and in a debug build the compiling rewriter needs seconds for a number of
/// 16 bits and a minute for one of 20 bits. The operands are then scaled down to at most two words
/// of 4 bits.
#ifdef MCRL2_ENABLE_MACHINENUMBERS
constexpr unsigned word_bits = 64;
constexpr unsigned max_operand_words = 9;
#else
constexpr unsigned word_bits = 4;
constexpr unsigned max_operand_words = 2;
#endif

/// \brief The number of values of a word; 2^64 with machine numbers.
const big_integer& word_base()
{
  static const big_integer base = big_integer(1) << word_bits;
  return base;
}

bool fits(const big_integer& v)
{
  return boost::multiprecision::abs(v) < boost::multiprecision::pow(word_base(), max_operand_words);
}

bool fits(const big_rational& q)
{
  return fits(boost::multiprecision::numerator(q)) && fits(boost::multiprecision::denominator(q));
}

std::vector<big_integer> keep_fitting(const std::vector<big_integer>& values)
{
  std::vector<big_integer> result;
  std::copy_if(values.begin(), values.end(), std::back_inserter(result), [](const big_integer& v) { return fits(v); });
  return result;
}

/// \brief Floor division, as div on Int: the quotient is rounded towards minus infinity.
big_integer floor_div(const big_integer& a, const big_integer& b)
{
  assert(b > 0);
  big_integer q = a / b;
  if (a % b != 0 && a < 0)
  {
    q -= 1;
  }
  return q;
}

/// \brief The remainder of floor division, as mod on Int; it is never negative.
big_integer floor_mod(const big_integer& a, const big_integer& b)
{
  return a - b * floor_div(a, b);
}

big_integer rational_floor(const big_rational& q)
{
  return floor_div(boost::multiprecision::numerator(q), boost::multiprecision::denominator(q));
}

big_integer rational_ceil(const big_rational& q)
{
  return -rational_floor(-q);
}

bool is_integral(const big_rational& q)
{
  return boost::multiprecision::denominator(q) == 1;
}

/// \brief q^k for an integer k; q must not be 0 if k is negative.
big_rational power(const big_rational& q, const long k)
{
  const unsigned e = static_cast<unsigned>(k < 0 ? -k : k);
  const big_rational p(boost::multiprecision::pow(boost::multiprecision::numerator(q), e),
    boost::multiprecision::pow(boost::multiprecision::denominator(q), e));
  return k < 0 ? big_rational(1) / p : p;
}

/// \brief b^e, where e may be too large for pow if b is 0 or 1.
big_integer power(const big_integer& b, const big_integer& e)
{
  if (b == 0)
  {
    return e == 0 ? big_integer(1) : big_integer(0);
  }
  if (b == 1)
  {
    return 1;
  }
  return boost::multiprecision::pow(b, static_cast<unsigned>(e));
}

data_expression pos_numeral(const big_integer& v)
{
  assert(v > 0);
  return sort_pos::pos(v.str());
}

data_expression nat_numeral(const big_integer& v)
{
  assert(v >= 0);
  return sort_nat::nat(v.str());
}

data_expression int_numeral(const big_integer& v)
{
  return sort_int::int_(v.str());
}

data_expression real_numeral(const big_rational& q)
{
  return sort_real::creal(int_numeral(boost::multiprecision::numerator(q)),
    pos_numeral(boost::multiprecision::denominator(q)));
}

std::string real_text(const big_rational& q)
{
  if (is_integral(q))
  {
    return boost::multiprecision::numerator(q).str();
  }
  return boost::multiprecision::numerator(q).str() + " / " + boost::multiprecision::denominator(q).str();
}

/// \brief An expression and its expected value, as a numeral and as printed text.
struct arithmetic_case
{
  data_expression input;
  data_expression expected;
  std::string expected_text;
  bool expected_is_numeral; // False for Bool results, whose terms are not numbers.
};

class case_list
{
protected:
  std::vector<arithmetic_case> m_cases;

public:
  void pos(const data_expression& input, const big_integer& v)
  {
    m_cases.push_back({input, pos_numeral(v), v.str(), true});
  }

  void nat(const data_expression& input, const big_integer& v)
  {
    m_cases.push_back({input, nat_numeral(v), v.str(), true});
  }

  void integer(const data_expression& input, const big_integer& v)
  {
    m_cases.push_back({input, int_numeral(v), v.str(), true});
  }

  void real(const data_expression& input, const big_rational& q)
  {
    m_cases.push_back({input, real_numeral(q), real_text(q), true});
  }

  void boolean(const data_expression& input, const bool b)
  {
    m_cases.push_back({input, b ? sort_bool::true_() : sort_bool::false_(), b ? "true" : "false", false});
  }

  const std::vector<arithmetic_case>& cases() const
  {
    return m_cases;
  }
};

/// \brief Positive boundary values, around powers of 2^64.
std::vector<big_integer> boundary_values()
{
  const big_integer& n = word_base();
  return keep_fitting({1,
    2,
    3,
    n - 1,
    n,
    n + 1,
    n + 2,
    2 * n,
    2 * n + 1,
    n * n - 1,
    n * n,
    n * n + 1,
    n * n + n,
    n * n + n + 1,
    n * n * n + n * n + n + 1,
    n * n * n + n * n + n + 2});
}

/// \brief Two random positive values with each number of words from 1 to 6 (fixed seed).
std::vector<big_integer> random_values()
{
  std::mt19937_64 generator(20261203);
  std::vector<big_integer> result;
  for (unsigned words = 1; words <= 6; ++words)
  {
    for (unsigned k = 0; k < 2; ++k)
    {
      big_integer v = 0;
      for (unsigned i = 0; i < words; ++i)
      {
        std::size_t w = generator() >> (64 - word_bits);
        if (i == 0 && w == 0)
        {
          w = 1; // The most significant word is not zero, so that v has exactly the given number of words.
        }
        v = v * word_base() + w;
      }
      result.push_back(v);
    }
  }
  return keep_fitting(result);
}

std::vector<big_integer> positive_operands()
{
  std::vector<big_integer> result = boundary_values();
  const std::vector<big_integer> random = random_values();
  result.insert(result.end(), random.begin(), random.end());
  return result;
}

std::vector<big_integer> natural_operands()
{
  std::vector<big_integer> result{0};
  const std::vector<big_integer> positive = positive_operands();
  result.insert(result.end(), positive.begin(), positive.end());
  return result;
}

std::vector<big_integer> integer_operands()
{
  const big_integer& n = word_base();
  const std::vector<big_integer> random = random_values();
  std::vector<big_integer> magnitudes = keep_fitting({1, 2, n - 1, n, n + 1, n * n + n + 1});
  magnitudes.push_back(random[2]); // two words
  magnitudes.push_back(random[random.size() - 1]); // the largest number of words
  std::vector<big_integer> result{0};
  for (const big_integer& m: magnitudes)
  {
    result.push_back(m);
    result.push_back(-m);
  }
  return result;
}

std::vector<big_rational> real_operands()
{
  const big_integer& n = word_base();
  std::vector<big_rational> candidates{big_rational(0),
    big_rational(1),
    big_rational(-1),
    big_rational(3, 2),
    big_rational(-3, 2),
    big_rational(n + 1, 3),
    big_rational(-(n + 1), 3),
    big_rational(n * n, 7),
    big_rational(-5, n - 1),
    big_rational(n * n + n + 1, n + 2)};
  std::vector<big_rational> result;
  std::copy_if(candidates.begin(),
    candidates.end(),
    std::back_inserter(result),
    [](const big_rational& q) { return fits(q); });
  return result;
}

void add_pos_cases(case_list& cases)
{
  const std::vector<big_integer> operands = positive_operands();
  for (const big_integer& x: operands)
  {
    const data_expression px = pos_numeral(x);
    cases.pos(sort_pos::succ(px), x + 1);
    cases.nat(sort_nat::pred(px), x - 1);
    cases.nat(sort_nat::pos2nat(px), x);
    cases.integer(sort_int::pos2int(px), x);
    cases.real(sort_real::pos2real(px), big_rational(x));
    cases.integer(sort_int::negate(px), -x);
    for (const big_integer& y: operands)
    {
      const data_expression py = pos_numeral(y);
      cases.pos(sort_pos::plus(px, py), x + y);
      cases.pos(sort_pos::times(px, py), x * y);
      cases.pos(sort_pos::maximum(px, py), x < y ? y : x);
      cases.pos(sort_pos::minimum(px, py), x < y ? x : y);
      cases.integer(sort_int::minus(px, py), x - y);
      cases.boolean(equal_to(px, py), x == y);
      cases.boolean(less(px, py), x < y);
      cases.boolean(less_equal(px, py), x <= y);
    }
  }
}

void add_nat_cases(case_list& cases)
{
  const std::vector<big_integer> operands = natural_operands();
  for (const big_integer& x: operands)
  {
    const data_expression nx = nat_numeral(x);
    cases.pos(sort_nat::succ(nx), x + 1);
    cases.integer(sort_int::pred(nx), x - 1);
    cases.nat(sort_nat::sqrt(nx), boost::multiprecision::sqrt(x));
    cases.integer(sort_int::nat2int(nx), x);
    cases.real(sort_real::nat2real(nx), big_rational(x));
    cases.integer(sort_int::negate(nx), -x);
    if (x > 0)
    {
      cases.pos(sort_nat::nat2pos(nx), x);
    }
    for (const big_integer& y: operands)
    {
      const data_expression ny = nat_numeral(y);
      cases.nat(sort_nat::plus(nx, ny), x + y);
      cases.nat(sort_nat::times(nx, ny), x * y);
      cases.nat(sort_nat::maximum(nx, ny), x < y ? y : x);
      cases.nat(sort_nat::minimum(nx, ny), x < y ? x : y);
      cases.integer(sort_int::minus(nx, ny), x - y);
      cases.boolean(equal_to(nx, ny), x == y);
      cases.boolean(less(nx, ny), x < y);
      cases.boolean(less_equal(nx, ny), x <= y);
      if (y > 0)
      {
        const data_expression py = pos_numeral(y);
        cases.nat(sort_nat::div(nx, py), x / y);
        cases.nat(sort_nat::mod(nx, py), x % y);
        // Mixed Pos and Nat arguments.
        cases.pos(sort_nat::plus(nx, py), x + y);
        cases.pos(sort_nat::plus(py, nx), x + y);
        cases.pos(sort_nat::maximum(nx, py), x < y ? y : x);
        cases.pos(sort_nat::maximum(py, nx), x < y ? y : x);
      }
    }
  }

  // Square roots of two, three, four and more words, and around squares.
  const big_integer& n = word_base();
  const big_integer s = n * n * n + 5;
  for (const big_integer& x: keep_fitting({n * n - 1,
         n * n,
         n * n * n * n - 1,
         n * n * n * n,
         n * n * n * n * n * n + 5,
         s * s - 1,
         s * s,
         s * s + 1,
         n * n * n * n * n * n * n * n + 12345}))
  {
    cases.nat(sort_nat::sqrt(nat_numeral(x)), boost::multiprecision::sqrt(x));
  }

  // Division by divisors of one, two and three words, with dividends of up to six words.
  const std::vector<big_integer> divisors = keep_fitting({1, n - 1, n, n + 1, 2 * n, n * n, n * n + n + 1, n * n * n});
  const std::vector<big_integer> dividends
    = keep_fitting({n * n * n * n * n + 3, n * n * n * n * n * n - 1, n * n * n * n * n * n + n * n * n + 7});
  for (const big_integer& x: dividends)
  {
    for (const big_integer& y: divisors)
    {
      cases.nat(sort_nat::div(nat_numeral(x), pos_numeral(y)), x / y);
      cases.nat(sort_nat::mod(nat_numeral(x), pos_numeral(y)), x % y);
    }
  }
}

void add_int_cases(case_list& cases)
{
  const std::vector<big_integer> operands = integer_operands();
  for (const big_integer& a: operands)
  {
    const data_expression ia = int_numeral(a);
    cases.nat(sort_int::abs(ia), boost::multiprecision::abs(a));
    cases.integer(sort_int::negate(ia), -a);
    cases.integer(sort_int::succ(ia), a + 1);
    cases.integer(sort_int::pred(ia), a - 1);
    cases.real(sort_real::int2real(ia), big_rational(a));
    if (a >= 0)
    {
      cases.nat(sort_int::int2nat(ia), a);
    }
    if (a > 0)
    {
      cases.pos(sort_int::int2pos(ia), a);
    }
    for (const big_integer& b: operands)
    {
      const data_expression ib = int_numeral(b);
      cases.integer(sort_int::plus(ia, ib), a + b);
      cases.integer(sort_int::minus(ia, ib), a - b);
      cases.integer(sort_int::times(ia, ib), a * b);
      cases.integer(sort_int::maximum(ia, ib), a < b ? b : a);
      cases.integer(sort_int::minimum(ia, ib), a < b ? a : b);
      cases.boolean(equal_to(ia, ib), a == b);
      cases.boolean(less(ia, ib), a < b);
      cases.boolean(less_equal(ia, ib), a <= b);
      if (b > 0)
      {
        const data_expression pb = pos_numeral(b);
        cases.integer(sort_int::div(ia, pb), floor_div(a, b));
        cases.nat(sort_int::mod(ia, pb), floor_mod(a, b));
        // Mixed arguments of max.
        cases.pos(sort_int::maximum(pb, ia), a < b ? b : a);
        cases.pos(sort_int::maximum(ia, pb), a < b ? b : a);
      }
      if (b >= 0)
      {
        const data_expression nb = nat_numeral(b);
        cases.nat(sort_int::maximum(nb, ia), a < b ? b : a);
        cases.nat(sort_int::maximum(ia, nb), a < b ? b : a);
      }
    }
  }
}

void add_real_cases(case_list& cases)
{
  const std::vector<big_rational> operands = real_operands();
  for (const big_rational& q: operands)
  {
    const data_expression rq = real_numeral(q);
    cases.real(sort_real::abs(rq), q < 0 ? big_rational(-q) : q);
    cases.real(sort_real::negate(rq), -q);
    cases.real(sort_real::succ(rq), q + 1);
    cases.real(sort_real::pred(rq), q - 1);
    cases.integer(sort_real::floor(rq), rational_floor(q));
    cases.integer(sort_real::ceil(rq), rational_ceil(q));
    cases.integer(sort_real::round(rq), rational_floor(q + big_rational(1, 2)));
    if (is_integral(q))
    {
      const big_integer v = boost::multiprecision::numerator(q);
      cases.integer(sort_real::real2int(rq), v);
      if (v >= 0)
      {
        cases.nat(sort_real::real2nat(rq), v);
      }
      if (v > 0)
      {
        cases.pos(sort_real::real2pos(rq), v);
      }
    }
    for (const big_rational& r: operands)
    {
      const data_expression rr = real_numeral(r);
      cases.real(sort_real::plus(rq, rr), q + r);
      cases.real(sort_real::minus(rq, rr), q - r);
      cases.real(sort_real::times(rq, rr), q * r);
      cases.real(sort_real::maximum(rq, rr), q < r ? r : q);
      cases.real(sort_real::minimum(rq, rr), q < r ? q : r);
      cases.boolean(equal_to(rq, rr), q == r);
      cases.boolean(less(rq, rr), q < r);
      cases.boolean(less_equal(rq, rr), q <= r);
      if (r != 0)
      {
        cases.real(sort_real::divides(rq, rr), q / r);
      }
    }
  }
}

/// \brief Operands for /, which normalises the fraction with a gcd computed by rewriting. That is
/// slow for large numbers, in particular with jitty, so it gets fewer and smaller operands: one,
/// two and three words.
std::vector<big_integer> division_operands()
{
  const big_integer& n = word_base();
  const std::vector<big_integer> random = random_values();
  std::vector<big_integer> result = keep_fitting({1, 2, 3, n - 1, n, n + 1, 2 * n + 1});
  result.push_back(random[2]); // two words
  if (random.size() > 4)
  {
    result.push_back(random[4]); // three words
  }
  return result;
}

void add_division_cases(case_list& cases)
{
  const std::vector<big_integer> operands = division_operands();
  for (const big_integer& x: operands)
  {
    cases.real(sort_real::divides(nat_numeral(0), nat_numeral(x)), big_rational(0));
    cases.real(sort_real::divides(int_numeral(0), int_numeral(-x)), big_rational(0));
    for (const big_integer& y: operands)
    {
      cases.real(sort_real::divides(pos_numeral(x), pos_numeral(y)), big_rational(x, y));
      cases.real(sort_real::divides(nat_numeral(x), nat_numeral(y)), big_rational(x, y));
      cases.real(sort_real::divides(int_numeral(-x), int_numeral(y)), big_rational(-x, y));
      cases.real(sort_real::divides(int_numeral(x), int_numeral(-y)), big_rational(x, -y));
      cases.real(sort_real::divides(int_numeral(-x), int_numeral(-y)), big_rational(x, y));
    }
  }
}

void add_exp_cases(case_list& cases)
{
  const big_integer& n = word_base();
  std::vector<std::pair<std::vector<big_integer>, std::vector<big_integer>>> base_exponent_sets{
    {keep_fitting({0, 1, 2, 3, n - 1, n, n + 1}), {0, 1, 2, 3}},
    {{2, 3}, {63, 64, 65, 127, 128, 129}},
    {{0, 1}, keep_fitting({n + 1, n * n + 1})}};
  for (const std::pair<std::vector<big_integer>, std::vector<big_integer>>& p: base_exponent_sets)
  {
    for (const big_integer& b: p.first)
    {
      for (const big_integer& e: p.second)
      {
        if (!fits(power(b, std::min(e, big_integer(1000)))))
        {
          continue;
        }
        cases.nat(sort_nat::exp(nat_numeral(b), nat_numeral(e)), power(b, e));
        if (b > 0)
        {
          cases.pos(sort_nat::exp(pos_numeral(b), nat_numeral(e)), power(b, e));
        }
        if (b > 0 && e < 1000)
        {
          cases.integer(sort_int::exp(int_numeral(-b), nat_numeral(e)), power(big_integer(-b), e));
        }
      }
    }
  }
  for (const big_integer& e: keep_fitting({0, 1, n + 1, n * n + 1}))
  {
    cases.integer(sort_int::exp(int_numeral(-1), nat_numeral(e)), e % 2 == 0 ? 1 : -1);
  }
  for (const big_rational& q: real_operands())
  {
    for (const long k: {-3L, -1L, 0L, 1L, 2L, 64L})
    {
      if ((q == 0 && k < 0) || !fits(power(q, k)))
      {
        continue;
      }
      cases.real(sort_real::exp(real_numeral(q), sort_int::int_(k)), power(q, k));
    }
  }
}

const std::vector<arithmetic_case>& all_cases()
{
  static const std::vector<arithmetic_case> result = []()
  {
    case_list cases;
    add_pos_cases(cases);
    add_nat_cases(cases);
    add_int_cases(cases);
    add_real_cases(cases);
    add_division_cases(cases);
    add_exp_cases(cases);
    return cases.cases();
  }();
  return result;
}

const data_specification& specification()
{
  static const data_specification result = []()
  {
    data_specification spec;
    spec.add_context_sort(sort_real::real_());
    return spec;
  }();
  return result;
}

/// \brief Rewriting time per operation (the head symbol of the input, with its sort), to see where
/// the time of this test goes.
class operation_timer
{
  std::map<std::string, std::pair<std::size_t, std::chrono::duration<double>>> m_times;

public:
  void add(const data_expression& input, const std::chrono::duration<double> time)
  {
    const function_symbol& f = atermpp::down_cast<function_symbol>(atermpp::down_cast<application>(input).head());
    std::pair<std::size_t, std::chrono::duration<double>>& entry = m_times[data::pp(f) + ": " + data::pp(f.sort())];
    entry.first++;
    entry.second += time;
  }

  void report(std::ostream& out) const
  {
    std::vector<std::pair<double, std::string>> sorted;
    for (const std::pair<const std::string, std::pair<std::size_t, std::chrono::duration<double>>>& t: m_times)
    {
      sorted.emplace_back(t.second.second.count(), t.first + " (" + std::to_string(t.second.first) + " cases)");
    }
    std::sort(sorted.rbegin(), sorted.rend());
    out << "  rewriting time per operation:\n";
    for (const std::pair<double, std::string>& t: sorted)
    {
      out << "    " << std::fixed << std::setprecision(2) << t.first << " s  " << t.second << "\n";
    }
  }
};

std::string describe(const arithmetic_case& c, const data_expression& output)
{
  std::ostringstream out;
  out << "input    " << data::pp(c.input) << "\n"
      << "expected " << c.expected_text << "\n"
      << "output   " << data::pp(output) << "\n"
      << "output term " << atermpp::aterm(output);
  return out.str();
}

} // namespace

/// The value of the normal form of every case is the expected value, and the
/// normal form is printed as the expected value in decimal notation.
BOOST_AUTO_TEST_CASE(differential_arithmetic_test)
{
  const std::vector<arithmetic_case>& cases = all_cases();
  for (const rewrite_strategy strategy: data::detail::get_test_rewrite_strategies(false))
  {
    std::cerr << "Differential arithmetic test, " << cases.size() << " cases, strategy " << strategy << std::endl;
    data::rewriter R(specification(), strategy);
    std::size_t wrong_values = 0;
    std::size_t wrong_texts = 0;
    operation_timer timer;
    for (const arithmetic_case& c: cases)
    {
      const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
      const data_expression output = R(c.input);
      timer.add(c.input, std::chrono::steady_clock::now() - start);
      if (R(equal_to(output, c.expected)) != sort_bool::true_())
      {
        ++wrong_values;
        BOOST_ERROR("wrong value (" << strategy << ")\n" << describe(c, output));
      }
      if (data::pp(output) != c.expected_text)
      {
        ++wrong_texts;
        BOOST_ERROR("wrong printed value (" << strategy << ")\n" << describe(c, output));
      }
    }
    std::cerr << "  wrong values: " << wrong_values << ", wrong printed values: " << wrong_texts << std::endl;
    timer.report(std::cerr);
  }
}

#ifdef MCRL2_ENABLE_MACHINENUMBERS

namespace
{

/// \brief A value and its digit terms in bijective base 2^64, as words, most significant first.
struct digit_vector
{
  std::string value;
  std::vector<std::size_t> pos_words; // the Pos term; empty for 0
  std::vector<std::size_t> nat_high_words; // the Pos high part of the Nat term; empty for one word
  std::size_t nat_low_word;
};

// clang-format off
const std::vector<digit_vector> digit_vectors{
  {"0", {}, {}, 0U},
  {"1", {0U}, {}, 1U},
  {"2", {1U}, {}, 2U},
  {"3", {2U}, {}, 3U},
  {"18446744073709551615", {18446744073709551614U}, {}, 18446744073709551615U},
  {"18446744073709551616", {18446744073709551615U}, {0U}, 0U},
  {"18446744073709551617", {0U, 0U}, {0U}, 1U},
  {"18446744073709551618", {0U, 1U}, {0U}, 2U},
  {"36893488147419103232", {0U, 18446744073709551615U}, {1U}, 0U},
  {"36893488147419103233", {1U, 0U}, {1U}, 1U},
  {"340282366920938463463374607431768211455", {18446744073709551614U, 18446744073709551614U}, {18446744073709551614U}, 18446744073709551615U},
  {"340282366920938463463374607431768211456", {18446744073709551614U, 18446744073709551615U}, {18446744073709551615U}, 0U},
  {"340282366920938463463374607431768211457", {18446744073709551615U, 0U}, {18446744073709551615U}, 1U},
  {"340282366920938463481821351505477763072", {18446744073709551615U, 18446744073709551615U}, {0U, 0U}, 0U},
  {"340282366920938463481821351505477763073", {0U, 0U, 0U}, {0U, 0U}, 1U},
  {"6277101735386680764176071790128604879584176795969512275969", {0U, 0U, 0U, 0U}, {0U, 0U, 0U}, 1U},
  {"6277101735386680764176071790128604879584176795969512275970", {0U, 0U, 0U, 1U}, {0U, 0U, 0U}, 2U},
};
// clang-format on

/// \brief The digit function @name: Pos # @word -> codomain in bijective base 2^64. It is constructed by
/// name, so that this test also compiles before the specifications declare it.
function_symbol concat_digit_symbol(const std::string& name, const sort_expression& codomain)
{
  return function_symbol(core::identifier_string(name),
    function_sort(sort_expression_list({sort_pos::pos(), sort_machine_word::machine_word()}), codomain));
}

data_expression pos_digit_term(const std::vector<std::size_t>& words)
{
  assert(!words.empty());
  const function_symbol concat_digit_pos = concat_digit_symbol("@concat_digit_pos", sort_pos::pos());
  data_expression result = sort_pos::most_significant_digit(machine_number(words.front()));
  for (std::size_t i = 1; i < words.size(); ++i)
  {
    result = application(concat_digit_pos, result, machine_number(words[i]));
  }
  return result;
}

data_expression nat_digit_term(const digit_vector& v)
{
  if (v.nat_high_words.empty())
  {
    return sort_nat::most_significant_digit_nat(machine_number(v.nat_low_word));
  }
  return application(concat_digit_symbol("@concat_digit_nat", sort_nat::nat()),
    pos_digit_term(v.nat_high_words),
    machine_number(v.nat_low_word));
}

} // namespace

/// Numerals are the unique digit terms of the values in digit_vectors, and digit terms are printed
/// and converted as the numbers they denote. Fails with the base 2^64 representation by design.
BOOST_AUTO_TEST_CASE(numerals_are_bijective_digit_terms, *boost::unit_test::disabled())
{
  for (const digit_vector& v: digit_vectors)
  {
    const data_expression nat_term = nat_digit_term(v);
    BOOST_CHECK_MESSAGE(sort_nat::nat(v.value) == nat_term, "Nat numeral " << v.value);
    BOOST_CHECK_MESSAGE(sort_int::int_(v.value) == sort_int::cint(nat_term), "Int numeral " << v.value);
    BOOST_CHECK_MESSAGE(sort_nat::is_natural_constant(nat_term), "Nat constant " << v.value);
    BOOST_CHECK_MESSAGE(sort_nat::natural_constant_as_string(nat_term) == v.value, "Nat as string " << v.value);
    BOOST_CHECK_MESSAGE(data::pp(nat_term) == v.value, "Nat printed " << v.value);
    if (big_integer(v.value.c_str()) < word_base())
    {
      const std::size_t s = std::stoull(v.value);
      BOOST_CHECK_MESSAGE(sort_nat::nat(s) == nat_term, "Nat numeral from size_t " << v.value);
      BOOST_CHECK_MESSAGE(sort_nat::natural_constant_to_value<std::size_t>(nat_term) == s, "Nat value " << v.value);
    }
    if (v.value == "0")
    {
      continue;
    }
    const data_expression pos_term = pos_digit_term(v.pos_words);
    BOOST_CHECK_MESSAGE(sort_pos::pos(v.value) == pos_term, "Pos numeral " << v.value);
    BOOST_CHECK_MESSAGE(sort_int::int_("-" + v.value) == sort_int::cneg(pos_term), "Int numeral -" << v.value);
    BOOST_CHECK_MESSAGE(sort_pos::is_positive_constant(pos_term), "Pos constant " << v.value);
    BOOST_CHECK_MESSAGE(sort_pos::positive_constant_as_string(pos_term) == v.value, "Pos as string " << v.value);
    BOOST_CHECK_MESSAGE(data::pp(pos_term) == v.value, "Pos printed " << v.value);
    BOOST_CHECK_MESSAGE(sort_nat::transform_positive_constant_to_nat(pos_term) == nat_term,
      "Pos to Nat constant " << v.value);
    if (big_integer(v.value.c_str()) < word_base())
    {
      const std::size_t s = std::stoull(v.value);
      BOOST_CHECK_MESSAGE(sort_pos::pos(s) == pos_term, "Pos numeral from size_t " << v.value);
      BOOST_CHECK_MESSAGE(sort_pos::positive_constant_to_value<std::size_t>(pos_term) == s, "Pos value " << v.value);
    }
    const double expected_double = big_integer(v.value.c_str()).convert_to<double>();
    BOOST_CHECK_MESSAGE(std::abs(sort_pos::positive_constant_to_value<double>(pos_term) - expected_double)
                          <= 1e-12 * expected_double,
      "Pos value as double " << v.value);
  }
}

/// Every number has exactly one digit term, so the normal form of every arithmetic case
/// is structurally equal to the numeral of its value. Fails with the base 2^64 representation by
/// design (it allows leading zeros in Nat and the zero digit in Pos).
BOOST_AUTO_TEST_CASE(normal_forms_are_numerals, *boost::unit_test::disabled())
{
  const std::vector<arithmetic_case>& cases = all_cases();
  for (const rewrite_strategy strategy: data::detail::get_test_rewrite_strategies(false))
  {
    std::cerr << "Normal forms are numerals, strategy " << strategy << std::endl;
    data::rewriter R(specification(), strategy);
    std::size_t different = 0;
    for (const arithmetic_case& c: cases)
    {
      const data_expression output = R(c.input);
      if (c.expected_is_numeral && output != c.expected)
      {
        ++different;
        BOOST_ERROR("normal form is not the numeral (" << strategy << ")\n"
                                                       << describe(c, output) << "\nnumeral term "
                                                       << atermpp::aterm(c.expected));
      }
    }
    std::cerr << "  normal forms different from the numeral: " << different << std::endl;
  }
}

namespace
{

/// \brief w, v, c and the expected low and high word of (w+1)*v + c - 1.
struct times_bij_vector
{
  std::size_t w;
  std::size_t v;
  std::size_t c;
  std::size_t low;
  std::size_t high;
};

const std::size_t max_word = std::numeric_limits<std::size_t>::max();

const std::vector<times_bij_vector> times_bij_vectors{
  {0, 1, 0, 0, 0},
  {max_word, 1, 0, max_word, 0},
  {max_word, max_word, 0, max_word, max_word - 1},
  {max_word, max_word, max_word, max_word - 1, max_word},
  {0, 0, 0, 0, 0}, // (w+1)*v + c - 1 is truncated at 0; the specifications never use v = 0.
};

/// \brief The low and high word of (w+1)*v + c - 1, truncated at 0, computed with cpp_int.
times_bij_vector expected_times_bij(const std::size_t w, const std::size_t v, const std::size_t c)
{
  big_integer x = (big_integer(w) + 1) * v + c;
  if (x > 0)
  {
    x -= 1;
  }
  return {w, v, c, static_cast<std::size_t>(x % word_base()), static_cast<std::size_t>(x / word_base())};
}

std::vector<times_bij_vector> random_times_bij_vectors()
{
  std::mt19937_64 generator(20261204);
  std::vector<times_bij_vector> result = times_bij_vectors;
  for (std::size_t i = 0; i < 1000; ++i)
  {
    const std::size_t w = generator();
    const std::size_t v = generator();
    const std::size_t c = generator();
    result.push_back(expected_times_bij(w, v, c));
    result.push_back(expected_times_bij(w, 1 + (v % 4), c % 3)); // small factors and carries
  }
  return result;
}

} // namespace

/// The code functions @times_bij_word and @times_bij_overflow_word.
BOOST_AUTO_TEST_CASE(times_bij_code_functions)
{
  for (const times_bij_vector& t: times_bij_vectors)
  {
    const times_bij_vector e = expected_times_bij(t.w, t.v, t.c);
    BOOST_CHECK_MESSAGE(e.low == t.low && e.high == t.high, "test vector " << t.w << " " << t.v << " " << t.c);
  }

  const std::vector<times_bij_vector> vectors = random_times_bij_vectors();
  for (const times_bij_vector& t: vectors)
  {
    const std::size_t low = sort_machine_word::detail::times_bij_word(t.w, t.v, t.c);
    const std::size_t high = sort_machine_word::detail::times_bij_overflow_word(t.w, t.v, t.c);
    BOOST_CHECK_MESSAGE(low == t.low && high == t.high,
      "times_bij(" << t.w << ", " << t.v << ", " << t.c << ") = (" << low << ", " << high << "), expected (" << t.low
                   << ", " << t.high << ")");
    if (t.v >= 1)
    {
      BOOST_CHECK((big_integer(t.w) + 1) * t.v + t.c == big_integer(high) * word_base() + low + 1);
    }
  }

  // The same functions through the rewriter, which calls their C++ implementation (jitty) or the
  // compiled code (jittyc). The application is compared with == instead of rewritten on its own:
  // jittyc fails an assertion when the term to rewrite is an application of a code function, also
  // for existing ones such as @add_word (in the rules they only occur inside other terms).
  for (const rewrite_strategy strategy: data::detail::get_test_rewrite_strategies(false))
  {
    data::rewriter R(specification(), strategy);
    for (std::size_t i = 0; i < 40 && i < vectors.size(); ++i)
    {
      const times_bij_vector& t = vectors[i];
      const machine_number w(t.w);
      const machine_number v(t.v);
      const machine_number c(t.c);
      BOOST_CHECK_MESSAGE(R(equal_to(sort_machine_word::times_bij_word(w, v, c), machine_number(t.low)))
                            == sort_bool::true_(),
        "@times_bij_word(" << t.w << ", " << t.v << ", " << t.c << ") with " << strategy);
      BOOST_CHECK_MESSAGE(R(equal_to(sort_machine_word::times_bij_overflow_word(w, v, c), machine_number(t.high)))
                            == sort_bool::true_(),
        "@times_bij_overflow_word(" << t.w << ", " << t.v << ", " << t.c << ") with " << strategy);
    }
  }
}

#endif // MCRL2_ENABLE_MACHINENUMBERS

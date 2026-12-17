// Author(s): Jan Friso Groote, Jeroen Keiren
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file mcrl2/data/source/machine_word.cpp
/// \brief This file implements all functions that rely on the boost
///        multiprecision library, such that this library does not need
///        to be in the include path.

#include <boost/multiprecision/cpp_int.hpp>
#include "mcrl2/data/detail/machine_word.h"

namespace mcrl2::data::sort_machine_word::detail
{

/* Below standard operations on machine numbers are implemented.  */

std::size_t times_overflow_word(const std::size_t n1, const std::size_t n2)
{
  boost::multiprecision::uint128_t m1=n1;
  boost::multiprecision::uint128_t m2=n2;
  return static_cast<std::size_t>((m1*m2) >> std::numeric_limits<std::size_t>::digits);
}

std::size_t times_with_carry_overflow_word(const std::size_t n1, const std::size_t n2, const std::size_t n3)
{
  boost::multiprecision::uint128_t m1=n1;
  boost::multiprecision::uint128_t m2=n2;
  boost::multiprecision::uint128_t m3=n3;
  return static_cast<std::size_t>((m1*m2+m3) >> std::numeric_limits<std::size_t>::digits);
}

// (w+1)*v + c - 1, truncated at 0. It is at most 2^128 - 2, so it fits in 128 bits.
static boost::multiprecision::uint128_t times_bij_value(const std::size_t w, const std::size_t v, const std::size_t c)
{
  const boost::multiprecision::uint128_t x = (boost::multiprecision::uint128_t(w) + 1) * v + c;
  return x == 0 ? x : x - 1;
}

std::size_t times_bij_word(const std::size_t w, const std::size_t v, const std::size_t c)
{
  return static_cast<std::size_t>(times_bij_value(w, v, c) & std::numeric_limits<std::size_t>::max());
}

std::size_t times_bij_overflow_word(const std::size_t w, const std::size_t v, const std::size_t c)
{
  return static_cast<std::size_t>(times_bij_value(w, v, c) >> std::numeric_limits<std::size_t>::digits);
}

std::size_t times_digits_overflow_word(const std::size_t n1, const std::size_t n2)
{
  const boost::multiprecision::uint128_t x
      = (boost::multiprecision::uint128_t(n1) + 1) * (boost::multiprecision::uint128_t(n2) + 1) - 1;
  return static_cast<std::size_t>(x >> std::numeric_limits<std::size_t>::digits);
}

// With D = d+1 and v+1 = a*D + r, (v+1)*2^64+w = a*D*2^64 + t with t = r*2^64+w < D*2^64 <= 2^128. Hence the
// quotient by D is a*2^64 + t div D, with t div D < 2^64, and the remainder is t mod D.
static boost::multiprecision::uint128_t pos_doubleword_rest(const std::size_t v, const std::size_t w, const std::size_t d)
{
  const boost::multiprecision::uint128_t divisor = boost::multiprecision::uint128_t(d) + 1;
  const boost::multiprecision::uint128_t r = (boost::multiprecision::uint128_t(v) + 1) % divisor;
  return (r << std::numeric_limits<std::size_t>::digits) + w;
}

std::size_t mod_pos_doubleword(const std::size_t v, const std::size_t w, const std::size_t d)
{
  return static_cast<std::size_t>(pos_doubleword_rest(v, w, d) % (boost::multiprecision::uint128_t(d) + 1));
}

std::size_t div_pos_doubleword(const std::size_t v, const std::size_t w, const std::size_t d)
{
  return static_cast<std::size_t>(pos_doubleword_rest(v, w, d) / (boost::multiprecision::uint128_t(d) + 1));
}

std::size_t div_pos_doubleword_overflow(const std::size_t v, const std::size_t w, const std::size_t d)
{
  static_cast<void>(w); // The high word of the quotient does not depend on the low word of the dividend.
  const boost::multiprecision::uint128_t a = (boost::multiprecision::uint128_t(v) + 1) / (boost::multiprecision::uint128_t(d) + 1);
  return static_cast<std::size_t>(a - 1);
}

std::size_t sqrt_pos_doubleword(const std::size_t v, const std::size_t w)
{
  if (v == std::numeric_limits<std::size_t>::max())
  {
    return 0;
  }
  const boost::multiprecision::uint128_t x = ((boost::multiprecision::uint128_t(v) + 1) << std::numeric_limits<std::size_t>::digits) + w;
  return static_cast<std::size_t>(sqrt(x));
}

std::size_t div_doubleword(const std::size_t n1, const std::size_t n2, const std::size_t n3)
{
  boost::multiprecision::uint128_t m1=n1;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n2;
  boost::multiprecision::uint128_t m2=n3;
  return static_cast<std::size_t>(m1 / m2);
}

std::size_t mod_doubleword(const std::size_t n1, const std::size_t n2, const std::size_t n3)
{
  boost::multiprecision::uint128_t m1=n1;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n2;
  boost::multiprecision::uint128_t m2=n3;
  return static_cast<std::size_t>(m1 % m2);
}

std::size_t div_double_doubleword(const std::size_t n1, const std::size_t n2, const std::size_t n3, const std::size_t n4)
{
  boost::multiprecision::uint128_t m1=n1;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n2;
  boost::multiprecision::uint128_t m2=n3;
  m2 = (m2 << std::numeric_limits<std::size_t>::digits)+n4;
  return static_cast<std::size_t>(m1 / m2);
}

std::size_t mod_double_doubleword(const std::size_t n1, const std::size_t n2, const std::size_t n3, const std::size_t n4)
{
  boost::multiprecision::uint128_t m1=n1;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n2;
  boost::multiprecision::uint128_t m2=n3;
  m2 = (m2 << std::numeric_limits<std::size_t>::digits)+n4;
  return static_cast<std::size_t>(m1 % m2);
}

std::size_t div_triple_doubleword(const std::size_t n1, const std::size_t n2, const std::size_t n3, const std::size_t n4, const std::size_t n5)
{
  boost::multiprecision::uint256_t m1=n1;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n2;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n3;
  boost::multiprecision::uint256_t m2=n4;
  m2 = (m2 << std::numeric_limits<std::size_t>::digits)+n5;
  return static_cast<std::size_t>(m1 / m2);
}

std::size_t sqrt_word(const std::size_t n)
{ 
  return boost::multiprecision::sqrt(n);
}

std::size_t sqrt_doubleword(const std::size_t n1, const std::size_t n2)
{
  boost::multiprecision::uint128_t m1=n1;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n2;
  return static_cast<std::size_t>(sqrt(m1));
}

std::size_t sqrt_tripleword(const std::size_t n1, const std::size_t n2, const std::size_t n3)
{
  boost::multiprecision::uint256_t m1=n1;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n2;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n3;
  return static_cast<std::size_t>(sqrt(m1));
}

std::size_t sqrt_tripleword_overflow(const std::size_t n1, const std::size_t n2, const std::size_t n3)
{
  boost::multiprecision::uint256_t m1=n1;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n2;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n3;
  return static_cast<std::size_t>(sqrt(m1)>>std::numeric_limits<std::size_t>::digits);
}

std::size_t sqrt_quadrupleword(const std::size_t n1, const std::size_t n2, const std::size_t n3, const std::size_t n4)
{
  boost::multiprecision::uint256_t m1=n1;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n2;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n3;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n4;
  return static_cast<std::size_t>(sqrt(m1));
}

std::size_t sqrt_quadrupleword_overflow(const std::size_t n1, const std::size_t n2, const std::size_t n3, const std::size_t n4)
{
  boost::multiprecision::uint256_t m1=n1;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n2;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n3;
  m1 = (m1 << std::numeric_limits<std::size_t>::digits)+n4;
  return static_cast<std::size_t>(sqrt(m1)>>std::numeric_limits<std::size_t>::digits);
}


} // end namespace detail

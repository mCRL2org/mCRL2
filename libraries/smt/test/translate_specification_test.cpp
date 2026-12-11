// Author(s): Maurice Laveaux
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file translate_specification_test.cpp
/// \brief Tests for the translation of data specifications to SMT-LIB.

#define BOOST_TEST_MODULE translate_specification_test
#include <boost/test/included/unit_test.hpp>

#include "mcrl2/data/parse.h"
#include "mcrl2/smt/solver.h"
#include "mcrl2/smt/translate_specification.h"

#include <regex>

using namespace mcrl2;

static std::string translate(const data::data_specification& dataspec)
{
  smt::native_translations nt = smt::initialise_native_translation(dataspec);
  std::unordered_map<data::data_expression, std::string> cache;
  std::ostringstream out;
  smt::translate_data_specification(dataspec, out, cache, nt);
  return out.str();
}

// Returns every declare-fun line, without the trailing newline.
static std::vector<std::string> declarations(const std::string& smt)
{
  std::vector<std::string> result;
  std::istringstream in(smt);
  std::string line;
  while (std::getline(in, line))
  {
    if (line.starts_with("(declare-fun "))
    {
      result.push_back(line);
    }
  }
  return result;
}

// Regression test: less_total is a standard mapping for every sort, and Pos, Nat and Int are all translated to the
// SMT sort Int. Previously this resulted in three identical declarations of less_total (Int Int), which Z3 rejects.
BOOST_AUTO_TEST_CASE(test_no_duplicate_declarations)
{
  const data::data_specification dataspec = data::parse_data_specification(
    "sort S = struct s1 | s2;\n"
    "map f: Bool # Pos # Nat # Int # Real # S -> Bool;\n");

  const std::string smt = translate(dataspec);
  BOOST_TEST_MESSAGE(smt);

  std::set<std::string> seen;
  for (const std::string& declaration: declarations(smt))
  {
    BOOST_CHECK_MESSAGE(seen.insert(declaration).second, "Duplicate declaration: " << declaration);
  }

  // On the number sorts less_total is translated to the native <, so it is never declared on Int or Real.
  BOOST_CHECK(!std::regex_search(smt, std::regex(R"(\(declare-fun \S*less_total \((Int|Real) )")));

  // On the other sorts less_total must be declared under an alternative name, like the other comparison operators.
  BOOST_CHECK(smt.find("(declare-fun @less_total (Bool Bool ) Bool)") != std::string::npos);
  BOOST_CHECK(smt.find("(declare-fun less_total ") == std::string::npos);
}

// Author(s): Jan Friso Groote
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//

#ifndef MCRL2_DATA_CONCEPTS_H
#define MCRL2_DATA_CONCEPTS_H

#include <concepts>
#include <mcrl2/atermpp/concepts.h>
#include <mcrl2/data/variable.h>

namespace mcrl2::data
{

/// Concept that indicates that T is a substitution with an operator () on
/// variables, and a static constant is_identity_substitution that indicates
/// whether the substitution applied to a variable only delivers that variable.
template <typename T>
concept IsSubstitution = requires(T sigma, variable v)
{
  T::is_identity_substitution;
  sigma(variable());
  requires atermpp::IsATerm<std::remove_cvref_t<decltype(sigma(v))>>;
};

/// Concept that indicates that T is a substitution in which the value of a
/// variable v can be changed by means of an assignment sigma[v] = e.
template <typename T>
concept IsMutableSubstitution = IsSubstitution<T> && requires(T& sigma, const variable& v, const data_expression& e)
{
  sigma[v] = e;
};

/// Concept that indicates that T can rewrite expressions under a substitution,
/// where the result is either returned or stored in the first argument. The
/// rewriters for PBESs and PRESs operate on their own type of expressions.
template <typename T, typename Substitution, typename Expression = data_expression>
concept IsRewriter = requires(T& r, Expression& result, const Expression& x, Substitution& sigma)
{
  { r(x, sigma) } -> std::convertible_to<Expression>;
  r(result, x, sigma);
};

} // namespace mcrl2::data

#endif // MCRL2_DATA_CONCEPTS_H

// Author(s): Jeroen Keiren
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file mcrl2/utilities/concepts.h
/// \brief General concepts.

#ifndef MCRL2_UTILITIES_CONCEPTS_H
#define MCRL2_UTILITIES_CONCEPTS_H

#include <concepts>
#include <cstddef>

namespace mcrl2::utilities
{

/// \brief A type with a member function size() that returns a number of elements.
template<typename T>
concept HasSize = requires(const T& t) {
  { t.size() } -> std::convertible_to<std::size_t>;
};

/// \brief A type with a member function clear() that removes all elements.
template<typename T>
concept IsClearable = requires(T& t) { t.clear(); };

} // namespace mcrl2::utilities

#endif // MCRL2_UTILITIES_CONCEPTS_H

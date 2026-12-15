// Author(s): Jeroen Keiren
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file mcrl2/pbes/symbolic_strategy.h
/// \brief Strategies of the symbolic parity game solver.

#ifndef MCRL2_PBES_SYMBOLIC_STRATEGY_H
#define MCRL2_PBES_SYMBOLIC_STRATEGY_H

#ifdef MCRL2_ENABLE_SYLVAN

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <sylvan_ldd.hpp>

#include "mcrl2/utilities/exception.h"

namespace mcrl2::pbes_system
{

/// \brief How a symbolic_strategy is stored. See symbolic_strategy.
enum class strategy_representation
{
  relation,
  layers
};

inline std::string print_strategy_representation(strategy_representation r)
{
  return r == strategy_representation::relation ? "relation" : "layers";
}

inline std::ostream& operator<<(std::ostream& out, strategy_representation r)
{
  return out << print_strategy_representation(r);
}

inline strategy_representation parse_strategy_representation(const std::string& text)
{
  if (text == "relation")
  {
    return strategy_representation::relation;
  }
  if (text == "layers")
  {
    return strategy_representation::layers;
  }
  throw mcrl2::runtime_error("unknown strategy representation '" + text + "'");
}

inline std::istream& operator>>(std::istream& is, strategy_representation& r)
{
  std::string text;
  is >> text;
  r = parse_strategy_representation(text);
  return is;
}

namespace detail
{

/// \brief Interleaves the cubes of two vertices into the cube of the edge between them, i.e.
///        [X_cube[0], Y_cube[0], X_cube[1], Y_cube[1], ...], the encoding of merge.
inline void interleave(const std::vector<std::uint32_t>& X_cube,
  const std::vector<std::uint32_t>& Y_cube,
  std::vector<std::uint32_t>& cube)
{
  assert(X_cube.size() == Y_cube.size());
  cube.clear();
  for (std::size_t i = 0; i < X_cube.size(); ++i)
  {
    cube.emplace_back(X_cube[i]);
    cube.emplace_back(Y_cube[i]);
  }
}

} // namespace detail

/// \brief A strategy of one player: a list of layers (S_i, T_i), which allows a vertex in S_i to move to a
///        successor in T_i. The strategy is the union of S_i x T_i, restricted to the edges of the game.
///        As a relation, the products are merged into one LDD of interleaved (vertex, successor) pairs.
///        As layers, only the sets are stored; the S_i must then be pairwise disjoint, see zielonka.rst.
class symbolic_strategy
{
public:
  using layer = std::pair<sylvan::ldds::ldd, sylvan::ldds::ldd>;

private:
  strategy_representation m_representation;
  sylvan::ldds::ldd m_relation;
  std::vector<layer> m_layers;
#ifndef NDEBUG
  sylvan::ldds::ldd m_domain = sylvan::ldds::empty_set(); // the union of the S_i, to check that they are disjoint
#endif

  /// \brief Adds S to domain. \returns Whether S was disjoint from domain.
  static bool extend_domain(sylvan::ldds::ldd& domain, const sylvan::ldds::ldd& S)
  {
    using namespace sylvan::ldds;
    const bool disjoint = intersect(domain, S) == empty_set();
    domain = union_(domain, S);
    return disjoint;
  }

public:
  explicit symbolic_strategy(strategy_representation representation)
    : m_representation(representation),
      m_relation(sylvan::ldds::empty_set())
  {}

  strategy_representation representation() const
  {
    return m_representation;
  }

  /// \brief Allows the vertices in S to move to the successors in T.
  void add(const sylvan::ldds::ldd& S, const sylvan::ldds::ldd& T)
  {
    using namespace sylvan::ldds;
    if (S == empty_set() || T == empty_set())
    {
      return;
    }

    if (m_representation == strategy_representation::relation)
    {
      m_relation = union_(m_relation, merge(S, T));
    }
    else
    {
#ifndef NDEBUG
      const bool disjoint = extend_domain(m_domain, S);
      assert(disjoint);
#endif
      m_layers.emplace_back(S, T);
    }
  }

  /// \brief Adds the moves of other.
  void add(const symbolic_strategy& other)
  {
    if (m_representation != other.m_representation)
    {
      throw mcrl2::runtime_error("cannot combine strategies with different representations");
    }
    if (m_representation == strategy_representation::relation)
    {
      m_relation = sylvan::ldds::union_(m_relation, other.m_relation);
    }
    else
    {
      for (const layer& l: other.m_layers)
      {
        add(l.first, l.second);
      }
    }
  }

  /// \returns The layers; empty for a relation.
  const std::vector<layer>& layers() const
  {
    return m_layers;
  }

  /// \returns Whether the sets S_i are pairwise disjoint; always true for a relation.
  bool has_disjoint_layers() const
  {
    using namespace sylvan::ldds;
    ldd domain = empty_set();
    return std::all_of(m_layers.begin(),
      m_layers.end(),
      [&domain](const layer& l) { return extend_domain(domain, l.first); });
  }

  /// \returns The strategy as a relation of interleaved (vertex, successor) pairs. For layers this computes the
  ///          union of the products, which can be expensive.
  sylvan::ldds::ldd relation() const
  {
    using namespace sylvan::ldds;
    if (m_representation == strategy_representation::relation)
    {
      return m_relation;
    }
    ldd result = empty_set();
    for (const layer& l: m_layers)
    {
      result = union_(result, merge(l.first, l.second));
    }
    return result;
  }

  /// \returns The sum of the node counts of the stored LDDs; shared nodes are counted once per LDD.
  std::size_t nodecount() const
  {
    if (m_representation == strategy_representation::relation)
    {
      return sylvan::ldds::nodecount(m_relation);
    }
    std::size_t result = 0;
    for (const layer& l: m_layers)
    {
      result += sylvan::ldds::nodecount(l.first) + sylvan::ldds::nodecount(l.second);
    }
    return result;
  }

  bool operator==(const symbolic_strategy& other) const
  {
    return m_representation == other.m_representation && m_relation == other.m_relation && m_layers == other.m_layers;
  }
};

/// \brief Adds the moves of other to strategy. Both are engaged if strategies are computed, and neither otherwise.
inline void add_strategy(std::optional<symbolic_strategy>& strategy, const std::optional<symbolic_strategy>& other)
{
  if (strategy.has_value() != other.has_value())
  {
    throw mcrl2::runtime_error("cannot combine a computed strategy with one that was not computed");
  }
  if (strategy && other)
  {
    strategy->add(*other);
  }
}

/// \brief Allows the vertices in S to move to the successors in T, if strategies are computed.
inline void
add_moves(std::optional<symbolic_strategy>& strategy, const sylvan::ldds::ldd& S, const sylvan::ldds::ldd& T)
{
  if (strategy)
  {
    strategy->add(S, T);
  }
}

/// \brief The allowed successors of one vertex X under a strategy. Refers to the symbolic_strategy_lookup that
///        created it, and is valid as long as that lookup exists.
class strategy_successors
{
private:
  const sylvan::ldds::ldd* m_set = nullptr; // relation: the strategy; layers: the T_i of X; nullptr: no successors
  bool m_is_relation = false;
  std::vector<std::uint32_t> m_X_cube; // relation only
  mutable std::vector<std::uint32_t> m_pair;

public:
  /// \brief No successors are allowed.
  strategy_successors() = default;

  strategy_successors(const sylvan::ldds::ldd& relation, const std::vector<std::uint32_t>& X_cube)
    : m_set(&relation),
      m_is_relation(true),
      m_X_cube(X_cube)
  {}

  explicit strategy_successors(const sylvan::ldds::ldd& T)
    : m_set(&T)
  {}

  /// \returns Whether the strategy allows the move from X to the vertex with cube Y_cube.
  bool contains(const std::vector<std::uint32_t>& Y_cube) const
  {
    if (m_set == nullptr)
    {
      return false;
    }
    if (m_is_relation)
    {
      detail::interleave(m_X_cube, Y_cube, m_pair);
      return sylvan::ldds::member_cube(*m_set, m_pair);
    }
    return sylvan::ldds::member_cube(*m_set, Y_cube);
  }
};

/// \brief Answers which moves a strategy allows, for one vertex at a time.
///        For layers, the layer of a vertex is found with a binary tree of the unions of the sets S_i.
///        It cannot be copied or moved, because the strategy_successors it returns refer to it.
class symbolic_strategy_lookup
{
private:
  strategy_representation m_representation;
  sylvan::ldds::ldd m_relation; // relation only
  std::vector<sylvan::ldds::ldd> m_T; // layers only: the T_i
  std::size_t m_leaves = 0; // the number of leaves of m_tree, a power of two
  std::vector<sylvan::ldds::ldd> m_tree; // m_tree[1] is the root, m_tree[m_leaves + i] = S_i

public:
  explicit symbolic_strategy_lookup(const symbolic_strategy& strategy)
    : m_representation(strategy.representation())
  {
    using namespace sylvan::ldds;
    if (m_representation == strategy_representation::relation)
    {
      m_relation = strategy.relation();
      return;
    }

    const std::vector<symbolic_strategy::layer>& layers = strategy.layers();
    m_leaves = 1;
    while (m_leaves < layers.size())
    {
      m_leaves *= 2;
    }
    m_tree.assign(2 * m_leaves, empty_set());
    m_T.reserve(layers.size());
    for (std::size_t i = 0; i < layers.size(); ++i)
    {
      m_tree[m_leaves + i] = layers[i].first;
      m_T.push_back(layers[i].second);
    }
    for (std::size_t i = m_leaves - 1; i >= 1; --i)
    {
      m_tree[i] = union_(m_tree[2 * i], m_tree[2 * i + 1]);
    }
  }

  symbolic_strategy_lookup(const symbolic_strategy_lookup&) = delete;
  symbolic_strategy_lookup& operator=(const symbolic_strategy_lookup&) = delete;
  symbolic_strategy_lookup(symbolic_strategy_lookup&&) = delete;
  symbolic_strategy_lookup& operator=(symbolic_strategy_lookup&&) = delete;

  /// \returns The index of the layer with X_cube in S_i, if there is one.
  std::optional<std::size_t> find_layer(const std::vector<std::uint32_t>& X_cube) const
  {
    if (m_tree.empty() || !sylvan::ldds::member_cube(m_tree[1], X_cube))
    {
      return std::nullopt;
    }
    std::size_t i = 1;
    while (i < m_leaves)
    {
      i = sylvan::ldds::member_cube(m_tree[2 * i], X_cube) ? 2 * i : 2 * i + 1;
    }
    return i - m_leaves;
  }

  /// \returns The successors that the strategy allows for the vertex with cube X_cube.
  strategy_successors successors(const std::vector<std::uint32_t>& X_cube) const
  {
    if (m_representation == strategy_representation::relation)
    {
      return strategy_successors(m_relation, X_cube);
    }
    std::optional<std::size_t> i = find_layer(X_cube);
    return i ? strategy_successors(m_T[*i]) : strategy_successors();
  }
};

} // namespace mcrl2::pbes_system

#endif // MCRL2_ENABLE_SYLVAN

#endif // MCRL2_PBES_SYMBOLIC_STRATEGY_H

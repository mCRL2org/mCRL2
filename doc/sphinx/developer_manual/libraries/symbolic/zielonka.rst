Zielonka
--------

This section describes the symbolic Zielonka solver of ``pbessolvesymbolic``. The explicit solver
of ``pbessolve``, which works on structure graphs, is described in
:ref:`SolveRecursiveStrategies <ziel-expl-tau>`.

The standard Zielonka solving algorithm requires that every vertex has an outgoing edge.
If this is the case then the graph is called *total*.
We can achieve this by extending every disjunctive PBES equation with :math:`\textsf{true} \land X_\textsf{false}` where :math:`X_\textsf{false}` is defined as :math:`\mu X_\textsf{false} = \textsf{true} \land X_\textsf{false}` and similarly for the conjunctive PBES equations with :math:`X_\textsf{true}`.
However, adding these unnecessary transitions can be costly.

Therefore, if we perform the deadlock detection we can avoid extending the PBES and obtain a total graph by performing the preprocessing step described below.
Every disjunctive vertex that is a deadlock is won by player odd (previously indicated by a transition to :math:`X_\textsf{false}`) and every conjunctive vertex that is a deadlock by player even.
If we compute the attractors to these won vertices then the resulting graph is total and can be used in the Zielonka algorithm as shown below.

The preprocessing step also extends winning sets :math:`W_0, W_1` and strategies
:math:`\sigma_0, \sigma_1` that are already known, for instance from on-the-fly solving.
:math:`D` is the set of deadlocks and :math:`I` the set of incomplete vertices, whose successors are
not all known yet (:math:`I = \emptyset` if the game is fully explored). The attractor
:math:`\attr{\alpha}{U, V, I}`, which also returns a strategy, is defined in the next section. A
deadlock needs no strategy: its owner cannot move, so the other player wins. The implementation is
:mcrl2:`symbolic_parity_game::compute_total_graph`.

.. rst-class:: mcrl2_pseudocode

   .. math::
      :nowrap:
      :label: preprocess_algorithm

      \begin{algorithmic}[1]
      \Function{Preprocess}{$V, D, I, W_0, W_1, \sigma_0, \sigma_1$}
        \State {$W'_0 \gets W_0 \cup (D \cap V_1)$}
        \State {$W'_1 \gets W_1 \cup (D \cap V_0)$}

        \State {$W'_0, \tau_0 \gets \attr{0}{W'_0, V, I}$}
        \State {$W'_1, \tau_1 \gets \attr{1}{W'_1, V, I}$}

        \State \Return $V \setminus (W'_0 \cup W'_1), W'_0, W'_1, \sigma_0 \cup \tau_0, \sigma_1 \cup \tau_1$
      \EndFunction
      \end{algorithmic}

With the standard Zielonka algorithm defined below:

.. rst-class:: mcrl2_pseudocode

   .. math::
      :nowrap:
      :label: zielonka_algorithm

      \begin{algorithmic}[1]
          \Function{Zielonka}{$V$}
              \If {$V = \emptyset$}
                  \State \Return {$\emptyset, \emptyset$}
              \EndIf
              \State $m:=\min (\{r(v)\mid v\in V\})$
              \State $\alpha := m \bmod 2$
              \State $U:=\{v\in V\mid r(v)=m\}$
              \State $A := \attr{\alpha}{U,V}$
              \State $W_{0}^{\prime },W_{1}^{\prime}:= \textsc{Zielonka}(V\setminus A)$
                  \If {$W_{1-\alpha }^{\prime }= \emptyset$}
              \State $W_{\alpha },W_{1-\alpha }:=A\cup W_{\alpha }^{\prime},\emptyset$
              \Else
                  \State $B := \attr{1-\alpha}{W_{1-\alpha }^{\prime }, V}$
                  \State $W_{0},W_{1}:=\textsc{Zielonka}(V\setminus B)$
                  \State $W_{1-\alpha } := W_{1-\alpha }\cup B$
              \EndIf
              \State \Return $W_{0},W_{1}$
          \EndFunction
      \end{algorithmic}


Solving with strategies
~~~~~~~~~~~~~~~~~~~~~~~

The algorithm is extended with keeping track of strategies as described by Friedmann [1]_. The
strategies are *non-deterministic*: a strategy :math:`\sigma_p` of player :math:`p` allows a set of
moves in each vertex, and every play from the winning set :math:`W_p` that only makes allowed moves
of :math:`p` is won by :math:`p`. Then every refinement of :math:`\sigma_p`, such as one that keeps
one successor per vertex, is winning too. This is what makes symbolic strategies cheap: they need
not be deterministic.

A strategy is a set of *layers* :math:`(S, T)` of vertex sets. A layer allows a vertex in :math:`S`
to move to a successor in :math:`T`, so the strategy is :math:`\bigcup_i (S_i \times T_i) \cap E`:
only edges of the game are moves. Below, :math:`\pre{A}{B} = \{ a \in A \mid \exists b \in B: a
\rightarrow b \}` is the set of vertices in :math:`A` with a successor in :math:`B`, and
:math:`\textsf{pre}_g` is the same for the transitions of summand group :math:`g` only.

The attractor :math:`\attr{\alpha}{U, V, I}` computes the vertices :math:`Z` from which player
:math:`\alpha` can force a play into :math:`U` within :math:`V`. :math:`F` holds the vertices that
were added in the last iteration. A vertex in :math:`P_\alpha` gets the layer
:math:`(P_\alpha, F)`, so it moves to a vertex that was added one iteration earlier. A vertex of
:math:`1 - \alpha` is added only if it is complete (not in :math:`I`) and has no successor in
:math:`V \setminus Z`. The implementation is :mcrl2:`symbolic_parity_game::safe_attractor`.

.. rst-class:: mcrl2_pseudocode

   .. math::
      :nowrap:
      :label: attractor_strategy

      \begin{algorithmic}[1]
        \Function{$\attrsym_\alpha$}{$U, V, I$}
            \State $Z := U$
            \State $F := U$
            \State $\sigma := \emptyset$
            \While {$F \neq \emptyset$}
                \State $P := \pre{V \setminus Z}{F}$
                \State $P_\alpha := P \cap V_\alpha$
                \State $P_\var{forced} := (P \cap V_{1 - \alpha}) \setminus (I \cup \pre{P}{V \setminus Z})$
                \State $\sigma := \sigma \cup \{(P_\alpha, F)\}$
                \State $F := P_\alpha \cup P_\var{forced}$
                \State $Z := Z \cup F$
            \EndWhile
            \State \Return {$Z, \sigma$}
        \EndFunction
      \end{algorithmic}

With chaining (``--chaining``), the attractor :math:`\attr[\mathit{ch}]{\alpha}{U, V, I}` applies
the summand groups :math:`n, \ldots, 1` one after another. The targets :math:`C` grow during an
iteration: a vertex of :math:`\alpha` that is found in group :math:`g` is a target for the
following groups. It gets the layer of the first group in which it is found, because it is in
:math:`C` afterwards. Its move goes to :math:`F` or to a vertex found in an earlier group of the
same iteration.

.. rst-class:: mcrl2_pseudocode

   .. math::
      :nowrap:
      :label: attractor_strategy_chaining

      \begin{algorithmic}[1]
        \Function{$\attrsym^{\mathit{ch}}_\alpha$}{$U, V, I$}
            \State $Z := U$
            \State $F := U$
            \State $\sigma := \emptyset$
            \While {$F \neq \emptyset$}
                \State $C := F$
                \State $P := \emptyset$
                \For {$g := n, \ldots, 1$}
                    \State $P_g := \textsf{pre}_g(V \setminus Z, C)$
                    \State $P := P \cup P_g$
                    \State $\sigma := \sigma \cup \{((P_g \cap V_\alpha) \setminus C, C)\}$
                    \State $C := C \cup (P_g \cap V_\alpha)$
                \EndFor
                \State $P_\var{forced} := (P \cap V_{1 - \alpha}) \setminus (I \cup \pre{P}{V \setminus Z})$
                \State $F := (P \cap V_\alpha) \cup P_\var{forced}$
                \State $Z := Z \cup F$
            \EndWhile
            \State \Return {$Z, \sigma$}
        \EndFunction
      \end{algorithmic}

Zielonka's algorithm with strategies is shown below. If :math:`\alpha` wins all of :math:`V`, a
vertex of :math:`\alpha` in :math:`U` may move anywhere in :math:`V`: it has the minimal priority
:math:`m`, which has parity :math:`\alpha`. Otherwise the strategy :math:`\sigma'_\alpha` of the
first recursive call is discarded: it is only winning in :math:`V \setminus A`, and player
:math:`1 - \alpha` may win some of its vertices in :math:`V`. The implementation is
:mcrl2:`symbolic_pbessolve_algorithm::zielonka`.

.. rst-class:: mcrl2_pseudocode

   .. math::
      :nowrap:

      \begin{algorithmic}[1]
        \Function {\textsc{SolveRecursive}}{$V$}
            \State \textbf{if} {$ V = \emptyset$} \textbf{then} \Return {($\emptyset$,\ $\emptyset$,\ $\emptyset$,$\emptyset$)}
            \State $m := \min(\{r(v) \mid v \in V\})$
            \State $\alpha := m \mod 2$
            \State $U := \{ v \in V \mid r(v) = m\}$
            \State $A, \sigma_A := \attr{\alpha}{U, V, \emptyset}$
            \State $W_{0}', W_{1}', \sigma_{0}', \sigma_{1}' := {\textsc{SolveRecursive}}{(V \setminus A)}$
            \If {$W_{1-\alpha}' = \emptyset$}
                \State $W_\alpha,W_{1 - \alpha} := A \cup W_{\alpha}', \emptyset$
                \State $\sigma_\alpha := \sigma_A \cup \sigma_{\alpha}' \cup \{(U \cap V_\alpha, V)\}$
                \State $\sigma_{1 - \alpha} := \emptyset$
            \Else
                \State $B, \sigma_B := \attr{1 - \alpha}{W_{1 - \alpha}', V, \emptyset}$
                \State $W_0, W_1, \sigma_0, \sigma_1 := {\textsc{SolveRecursive}}{(V \setminus B)}$
                \State $W_{1 - \alpha} := W_{1 - \alpha} \cup B$
                \State $\sigma_{1 - \alpha} := \sigma_{1 - \alpha}' \cup \sigma_B \cup \sigma_{1 - \alpha}$
            \EndIf
            \State \Return {$W_0, W_1, \sigma_0, \sigma_1$}
        \EndFunction
      \end{algorithmic}


Strategy representations
~~~~~~~~~~~~~~~~~~~~~~~~

The class :mcrl2:`symbolic_strategy` stores a strategy in one of two ways (option
``--strategy-representation`` of ``pbessolvesymbolic``):

* ``relation``: the union of the products :math:`S_i \times T_i` as one set of (vertex, successor)
  pairs. For large games this set is expensive to compute. It is kept for testing.
* ``layers`` (default): the list of layers :math:`(S_i, T_i)`. Nothing is merged; the moves of a
  vertex are determined only when they are needed. The :math:`S_i` must be pairwise disjoint. Then
  for a vertex :math:`x \in S_i` the allowed moves are :math:`T_i \cap E(x)`, exactly as in the
  relation.

So with disjoint :math:`S_i` both representations give the same strategy. To construct the
evidence, ``pbessolvesymbolic`` needs the moves of only the vertices that it visits. For a vertex
:math:`x` of the winner, it finds the layer :math:`i` with :math:`x \in S_i` and keeps the
successors of :math:`x` in :math:`T_i` (:mcrl2:`symbolic_strategy_lookup`). If there is no such
layer, :math:`x` has no moves. ``--check-strategy`` merges the layers into a relation, restricts
the moves of the winner to it, and checks that solving that game gives the same winning sets
(:mcrl2:`symbolic_pbessolve_algorithm::check_strategy`). A vertex without a move then loses.

Disjointness is a design choice, not a requirement for correctness. With overlapping layers, the
evidence would use the first layer that contains a vertex. That strategy is a refinement of the
union of the layers. It is winning if (i) the union is winning, and (ii) every vertex of the winner
in a set :math:`S_i` has a successor in :math:`T_i`, so that it keeps a move. With disjoint layers,
the strategy that is used equals the union, which is what ``--check-strategy`` checks. With
overlapping layers, the check would only show (i), and (ii) would need a separate check for every
layer. Debug builds assert that the layers are disjoint, and ``--check-strategy`` checks it.

It is *not* enough to allow every move within the winning set. For example, an attractor strategy
must decrease the attractor rank. Otherwise player :math:`\alpha` can stay forever in
:math:`A \setminus U` and see only priorities of the wrong parity. The sets :math:`T_i` keep this
information.

Why the strategies are winning
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

This section argues that every part of the solver computes winning strategies. A strategy
:math:`\sigma_p` that is returned for player :math:`p` with winning set :math:`W_p` has these
properties:

* (L1) every :math:`T_i \subseteq W_p`, and every :math:`x \in S_i \cap V_p` has a successor in
  :math:`T_i`;
* (L2) the :math:`S_i` are pairwise disjoint, and every :math:`S_i \subseteq W_p`;
* (L3) every play from :math:`W_p` that is consistent with :math:`\sigma_p` is won by :math:`p`.

Since (L3) holds for *all* consistent plays, every refinement of :math:`\sigma_p` is winning too.
In particular, keeping one successor per vertex in the evidence is sound.

A set :math:`X \subseteq V` is an :math:`\alpha`-*trap* in :math:`V` if :math:`\alpha` cannot force a
play in :math:`V` to leave it: every vertex of :math:`\alpha` in :math:`X` has all its successors in
:math:`V` in :math:`X`, and every vertex of :math:`1 - \alpha` in :math:`X` has a successor in
:math:`X`. For a total game :math:`V` and :math:`I = \emptyset`, the complement of
:math:`\attr{\alpha}{U, V, I}` in :math:`V` is an :math:`\alpha`-trap in :math:`V`.

**Attractors.** In :math:`\attr{\alpha}{U, V, I}`, a vertex has rank :math:`k` if it is added to
:math:`Z` in iteration :math:`k`, and the vertices in :math:`U` have rank 0. The layer
:math:`(P_\alpha, F)` of iteration :math:`k` lets a vertex of :math:`\alpha` move to rank
:math:`k - 1`. A vertex in :math:`P_\var{forced}` is complete and has all its successors in
:math:`V` in :math:`Z`, so they have a lower rank. So every consistent play reaches :math:`U` in
finitely many steps. The layers of different iterations are disjoint, because every iteration only
adds vertices that are not in :math:`Z` yet.

In :math:`\attr[\mathit{ch}]{\alpha}{U, V, I}`, the rank of a vertex is the pair of the iteration
and the group in which it is found, ordered lexicographically. The layer
:math:`((P_g \cap V_\alpha) \setminus C, C)` lets a vertex of :math:`\alpha` move to :math:`C`,
which contains :math:`F` and the vertices found in earlier groups of the same iteration: a lower
rank. A vertex in :math:`P_\var{forced}` has all its successors in the set :math:`Z` of the
previous iteration, so its moves also decrease the rank. The layers are disjoint, because a vertex
of :math:`\alpha` is in :math:`C` after the first group that finds it, and in :math:`Z` after the
iteration.

This relies on every vertex of :math:`\alpha` that is found in group :math:`g` being added to
:math:`C`. The forced cycle detection and the monotone attractor of the implementation restrict
chaining to a subset of the vertices, so there a vertex could get a layer in several groups. They
only need the set :math:`Z`, so they compute no strategy
(:mcrl2:`symbolic_parity_game::safe_control_predecessors`,
:mcrl2:`symbolic_parity_game::safe_monotone_attractor`).

**Zielonka.** By induction on :math:`|V|`, :math:`\textsc{SolveRecursive}(V)` on a total game
:math:`V` returns strategies with (L1) to (L3) in the game restricted to :math:`V`. Because
:math:`T_i \subseteq W_p \subseteq V`, the strategy of a subgame never leaves that subgame.

* Case :math:`W'_{1-\alpha} = \emptyset`: :math:`\sigma_\alpha = \sigma_A \cup \sigma'_\alpha \cup
  \{(U \cap V_\alpha, V)\}`. The sources lie in :math:`A \setminus U`, :math:`V \setminus A` and
  :math:`U`, so they are disjoint. Because :math:`V` is total, the vertices in :math:`U` have a
  successor in :math:`V`. Suppose a play visits :math:`A` infinitely often. Then it also visits
  :math:`U` infinitely often, because the attractor ranks decrease. The minimal priority :math:`m`
  of :math:`U` has parity :math:`\alpha`, so :math:`\alpha` wins. Otherwise the play eventually
  stays in :math:`V \setminus A` and is consistent with :math:`\sigma'_\alpha`, which wins
  everywhere there.
* Otherwise, let :math:`\sigma_0, \sigma_1` be the strategies of the second recursive call, on
  :math:`V \setminus B`. Then :math:`\sigma_\alpha` is returned unchanged, and
  :math:`\sigma'_{1-\alpha} \cup \sigma_B \cup \sigma_{1-\alpha}` is returned for
  :math:`1 - \alpha`. By (L2) the sources of these three strategies lie in
  :math:`W'_{1-\alpha}`, :math:`B \setminus W'_{1-\alpha}` and :math:`V \setminus B`. The set
  :math:`V \setminus A` is an :math:`\alpha`-trap in :math:`V`, and :math:`W'_{1-\alpha}` is an
  :math:`\alpha`-trap in :math:`V \setminus A`, so :math:`W'_{1-\alpha}` is an :math:`\alpha`-trap
  in :math:`V`. :math:`\sigma'_{1-\alpha}` stays in :math:`W'_{1-\alpha}`, so a play that enters
  :math:`W'_{1-\alpha}` stays there and is won by :math:`1 - \alpha`. From
  :math:`B \setminus W'_{1-\alpha}` the play reaches :math:`W'_{1-\alpha}` in finitely many steps.
  In :math:`V \setminus B`, which is a :math:`(1-\alpha)`-trap, the play either stays and is won by
  induction, or :math:`\alpha` moves into :math:`B`. The strategy :math:`\sigma'_\alpha` is
  discarded, because :math:`1 - \alpha` can win some of its vertices in :math:`V`.

**Preprocessing.** :math:`\textsc{Preprocess}` adds a deadlock of :math:`1 - p` to :math:`W_p`
without a layer: its owner cannot move, so :math:`p` wins. The attractors to :math:`W_p` add
layers as described above.

**Stages.** With on-the-fly solving (``-s1`` to ``-s4`` and ``-s7``), the solver extends the
winning sets in stages during the exploration: :math:`W_p^0 \subseteq W_p^1 \subseteq \dots`. The
last stage is the final call of :math:`\textsc{Preprocess}` and :math:`\textsc{SolveRecursive}`.
Stage :math:`j` adds layers with sources in :math:`D^j = W_p^j \setminus W_p^{j-1}` and targets in
:math:`W_p^j`. These sources are disjoint from the earlier ones. Assume that for every stage
:math:`j`

(a) a vertex of :math:`1 - p` in :math:`D^j` has all its successors, in the full game, in
    :math:`W_p^j`;
(b) a play that stays in :math:`D^j` forever and is consistent with the layers of stage :math:`j`
    is won by :math:`p`.

Then :math:`\sigma_p` is winning from :math:`W_p`. A consistent play never leaves
:math:`W_p^j`, and the stage of the current vertex never increases. So the play eventually stays
in one :math:`D^j`, and :math:`p` wins by (b), since the winner of a play does not depend on a
finite prefix.

(a) holds for every way in which the solver extends a winning set:

* :math:`\attr{p}{U, V, I}` adds a vertex of :math:`1 - p` only if it is complete and all its
  successors are in :math:`Z`.
* A partial solve (:mcrl2:`symbolic_pbessolve_algorithm::partial_solve`) first calls
  :math:`\textsc{Preprocess}`, which returns the remaining vertices :math:`V'`. It then calls
  :math:`\textsc{SolveRecursive}` for each player :math:`p` on the *safe* vertices

  .. math::

     V_\var{safe}^p = V' \setminus \attr{1-p}{(I \cap V_{1-p}) \cup \{v \in I \mid \pre{\{v\}}{V'} = \emptyset\}, V', \emptyset}

  and keeps only :math:`W_p` and :math:`\sigma_p` of the result
  (:mcrl2:`symbolic_parity_game::compute_safe_vertices`). A vertex of :math:`1 - p` in
  :math:`V_\var{safe}^p` is complete, and it has no successor in the attractor. It has no successor
  in :math:`W_{1-p}` either, because then the attractor of :math:`\textsc{Preprocess}` would
  contain it. So its successors outside :math:`V_\var{safe}^p` lie in :math:`W_p`.

:math:`\textsc{SolveRecursive}` needs a total game, and :math:`V_\var{safe}^p` is total. Let
:math:`v \in V_\var{safe}^p`.

* If :math:`v` has no successor in :math:`V'`, it is in the attractor if it is incomplete. If it is
  complete, it has successors, because :math:`\textsc{Preprocess}` added the deadlocks to the
  winning sets, and all of them are in :math:`W_0 \cup W_1`. Then the attractor of
  :math:`\textsc{Preprocess}` for one of the players contains :math:`v`: either :math:`v` belongs
  to that player and has a successor in its winning set, or all its successors are in that winning
  set. So this case does not occur.
* Otherwise, if all its successors in :math:`V'` are in the attractor, then :math:`v` is in the
  attractor as well. For a vertex of :math:`p` this holds even if it is incomplete, because the
  attractor is computed with :math:`I = \emptyset`.

For the final stage :math:`I = \emptyset`, so :math:`V'` is total by the first case.

(b) holds for an attractor stage, because no play stays in it, and for a
:math:`\textsc{SolveRecursive}` stage by the argument above. The cycle detections find a set
:math:`U` of vertices with priorities of parity :math:`p`, from which :math:`p` can keep the play
in :math:`U`. They add the layer :math:`(U, U)`, followed by an attractor stage to :math:`U`.

* Solitaire cycles (:mcrl2:`symbolic_pbessolve_algorithm::detect_solitair_cycles`): :math:`U`
  contains only vertices of :math:`p`, each with a successor in :math:`U`.
* Forced cycles (:mcrl2:`symbolic_pbessolve_algorithm::detect_forced_cycles`): every vertex of
  :math:`p` in :math:`U` has a successor in :math:`U`, and every vertex of :math:`1 - p` in
  :math:`U` is complete and has all its successors in :math:`U` or in an earlier :math:`W_p`, as in
  (a). The layer :math:`(U, U)` also contains these vertices of :math:`1 - p`, but only the moves of
  :math:`p` are used.

**Evidence.** Every vertex of the winner :math:`p` that the evidence visits is in :math:`W_p`: the
initial vertex is, every :math:`T_i \subseteq W_p`, and by (a) the opponent cannot leave
:math:`W_p`.

Limitations
~~~~~~~~~~~

* The fatal attractor detection (``-s5``, ``-s6``,
  :mcrl2:`symbolic_pbessolve_algorithm::detect_fatal_attractors`) computes no strategies.
  ``pbessolvesymbolic`` therefore solves with ``-s0`` instead when evidence (``--file``) or a
  structure graph is requested, unless the counter example instantiation is naive. With only
  ``--check-strategy`` it does not, so the check fails when fatal attractors won vertices of the
  winner and the final solve is needed.
* ``--check-strategy`` restricts the moves of the winner per summand group, to the parameters that
  the group reads and writes (:mcrl2:`symbolic_parity_game::apply_strategy`). This can allow moves
  that are not in the strategy, so the check can accept a strategy that is not winning.
* ``--check-strategy`` only checks the strategy of a fully solved game. When the exploration stops
  early (``--aggressive``, ``--max-iterations``), the strategy of the partially solved game is not
  checked.

References
~~~~~~~~~~

.. [1] Oliver Friedmann: *Recursive algorithm for parity games requires exponential time*. RAIRO Theor. Informatics Appl. 45(4): 449-457 (2011) `DOI <https://doi.org/10.1051/ita/2011124>`_

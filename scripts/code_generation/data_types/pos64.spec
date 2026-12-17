% Author(s): Jan Friso Groote, Jeroen Keiren
% Copyright: see the accompanying file COPYING or copy at
% https://github.com/mCRL2org/mCRL2/blob/master/COPYING
%
% Distributed under the Boost Software License, Version 1.0.
% (See accompanying file LICENSE_1_0.txt or copy at
% http://www.boost.org/LICENSE_1_0.txt)
%
% Specification of the Pos data sort that uses machine numbers for efficiency,
% in bijective base 2^n: @most_significant_digit_pos(w) is w+1 and @concat_digit_pos(p,w) is p*2^n+w+1.

#include bool.spec
#include machine_word.spec

sort Pos <"pos">;

cons @c1 <"c1">: Pos                                                                                          internal defined_by_rewrite_rules;
     @succ_pos <"succpos">: Pos <"arg"> -> Pos                                                                internal defined_by_rewrite_rules;

map  @most_significant_digit_pos <"most_significant_digit_pos">: @word <"arg"> -> Pos                         internal defined_by_rewrite_rules;
     @concat_digit_pos <"concat_digit_pos">: Pos <"arg1"> # @word <"arg2"> -> Pos                             internal defined_by_rewrite_rules;
     @equals_one <"equals_one">: Pos <"arg"> -> Bool                                                          internal defined_by_rewrite_rules;
     max <"maximum">: Pos <"left"> # Pos <"right"> -> Pos                                                     external defined_by_rewrite_rules;
     min <"minimum">: Pos <"left"> # Pos <"right"> -> Pos                                                     external defined_by_rewrite_rules;
     succ <"succ">: Pos <"arg"> -> Pos                                                                        external defined_by_rewrite_rules;
     @pospred <"pos_predecessor">: Pos <"arg"> -> Pos                                                         internal defined_by_rewrite_rules;
     + <"plus">: Pos <"left"> # Pos <"right"> -> Pos                                                          external defined_by_rewrite_rules;
     @add_with_carry <"add_with_carry">: Pos <"left"> # Pos <"right"> -> Pos                                  internal defined_by_rewrite_rules;
     @plus_pos <"auxiliary_plus_pos">: Pos <"left"> # Pos <"right"> -> Pos                                    external defined_by_rewrite_rules;
     * <"times">: Pos <"left"> # Pos <"right"> -> Pos                                                         external defined_by_rewrite_rules;
     @times_overflow <"times_overflow">: Pos <"arg1"> # @word <"arg2"> # @word <"arg3"> -> Pos                external defined_by_rewrite_rules;
     @times_ordered <"times_ordered">: Pos <"left"> # Pos <"right"> -> Pos                                    external defined_by_rewrite_rules;
     @times_whr_mult_overflow <"times_whr_mult_overflow">: @word <"arg1"> # @word <"arg2"> -> Pos             internal defined_by_rewrite_rules;
     @times_digit <"times_digit">: Pos <"arg1"> # @word <"arg2"> -> Pos                                       internal defined_by_rewrite_rules;
     @times_base <"times_base">: Pos <"arg"> -> Pos                                                           internal defined_by_rewrite_rules;
     @plus_shift <"plus_shift">: Pos <"left"> # Pos <"right"> -> Pos                                          internal defined_by_rewrite_rules;

var  p: Pos;
     p1: Pos;
     p2: Pos;
     w1: @word;
     w2: @word;
     overflow: @word;

% @c1 is the digit term of 1, @most_significant_digit_pos(@zero_word): the word w stands for the digit w+1.
% No equation on a digit pattern has a condition, as every digit term denotes a number and every number has exactly one.
eqn  @c1 = @most_significant_digit_pos(@zero_word);
     @equals_one(@most_significant_digit_pos(w1)) = @equals_zero_word(w1);
     @equals_one(@concat_digit_pos(p,w1)) = false;
     @equals_one(@succ_pos(p)) = false;

% Successor.
     succ(p) = @succ_pos(p);
     @succ_pos(@most_significant_digit_pos(w1)) = if(@equals_max_word(w1),
                                                 @concat_digit_pos(@most_significant_digit_pos(@zero_word),@zero_word),
                                                 @most_significant_digit_pos(@succ_word(w1)));
     @succ_pos(@concat_digit_pos(p,w1)) =
           if(@equals_max_word(w1),@concat_digit_pos(@succ_pos(p),@zero_word),@concat_digit_pos(p,@succ_word(w1)));

% The rules for comparison operators must be explicitly be defined on succ (= @succ_pos) to allow enumeration of positive numbers.
     ==(@most_significant_digit_pos(w1),@most_significant_digit_pos(w2)) = @equal(w1,w2);
     ==(@concat_digit_pos(p,w1),@most_significant_digit_pos(w2)) = false;
     ==(@most_significant_digit_pos(w1),@concat_digit_pos(p,w2)) = false;
     ==(@concat_digit_pos(p1,w1),@concat_digit_pos(p2,w2)) = &&(@equal(w1,w2),==(p1,p2));
     @equals_one(p2) -> ==(@succ_pos(p1),p2) = false;
     !(@equals_one(p2)) -> ==(@succ_pos(p1),p2) = ==(p1,@pospred(p2));
     @equals_one(p1) -> ==(p1,@succ_pos(p2)) = false;
     !(@equals_one(p1)) -> ==(p1,@succ_pos(p2)) = ==(@pospred(p1),p2);

% The constant 2 is @most_significant_digit_pos(@one_word). The conditional rule is a case distinction on a value (p < 1), not a guard.
     <(@most_significant_digit_pos(w1),@most_significant_digit_pos(w2)) = @less(w1,w2);
     <(@concat_digit_pos(p,w1),@most_significant_digit_pos(w2)) = false;
     <(@most_significant_digit_pos(w1),@concat_digit_pos(p,w2)) = true;
     <(@concat_digit_pos(p1,w1),@concat_digit_pos(p2,w2)) = if(@less(w1,w2),<=(p1,p2),<(p1,p2));
     <(@succ_pos(p1),p2) = &&(<(@most_significant_digit_pos(@one_word),p2),<(p1,@pospred(p2)));
     <(p1,@succ_pos(p2)) = <=(p1,p2);
     less_total(p,p1) = <(p,p1);
     @equals_zero_word(w1) -> <(p,@most_significant_digit_pos(w1)) = false;

% The conditional rule is a case distinction on a value (1 <= p), not a guard.
     <=(@most_significant_digit_pos(w1),@most_significant_digit_pos(w2)) = @less_equal(w1,w2);
     <=(@concat_digit_pos(p,w1),@most_significant_digit_pos(w2)) = false;
     <=(@most_significant_digit_pos(w1),@concat_digit_pos(p,w2)) = true;
     <=(@concat_digit_pos(p1,w1),@concat_digit_pos(p2,w2)) = if(@less_equal(w1,w2),<=(p1,p2),<(p1,p2));
     <=(@succ_pos(p1),p2) = <(p1,p2);
     <=(p1,@succ_pos(p2)) = ||(@equals_one(p1),<=(@pospred(p1),p2));
     @equals_zero_word(w1) -> <=(@most_significant_digit_pos(w1),p) = true;

% Maximum and minimum.
     max(p1,p2) = if(<=(p1,p2),p2,p1);
     min(p1,p2) = if(<=(p1,p2),p1,p2);

% Predecessor.
     @pospred(@most_significant_digit_pos(w1)) =
           if(@equals_zero_word(w1),@most_significant_digit_pos(@zero_word),@most_significant_digit_pos(@pred_word(w1)));
     @pospred(@concat_digit_pos(p,w1)) =
           if(@equals_zero_word(w1),
              if(@equals_one(p),@most_significant_digit_pos(@max_word),@concat_digit_pos(@pospred(p),@max_word)),
              @concat_digit_pos(p,@pred_word(w1)));
     @pospred(@succ_pos(p)) = p;

% The digits w1+1 and w2+1 sum to (w1+w2+1)+1: the digit is @add_with_carry_word(w1,w2), the carry is
% @add_with_carry_overflow_word(w1,w2).
% The rules on @succ_pos are useful in solving expressions with plus and quantifiers.
     +(@most_significant_digit_pos(w1),@most_significant_digit_pos(w2)) =
           if(@add_with_carry_overflow_word(w1,w2),
              @concat_digit_pos(@most_significant_digit_pos(@zero_word),@add_with_carry_word(w1,w2)),
              @most_significant_digit_pos(@add_with_carry_word(w1,w2)));
     +(@concat_digit_pos(p1,w1),@most_significant_digit_pos(w2)) = if(@add_with_carry_overflow_word(w1,w2),
                                                              @concat_digit_pos(@succ_pos(p1),
                                                                            @add_with_carry_word(w1,w2)),
                                                              @concat_digit_pos(p1,@add_with_carry_word(w1,w2)));
     +(@most_significant_digit_pos(w1),@concat_digit_pos(p2,w2)) = if(@add_with_carry_overflow_word(w1,w2),
                                                              @concat_digit_pos(@succ_pos(p2),
                                                                            @add_with_carry_word(w1,w2)),
                                                              @concat_digit_pos(p2,@add_with_carry_word(w1,w2)));
     +(@concat_digit_pos(p1,w1),@concat_digit_pos(p2,w2)) = if(@add_with_carry_overflow_word(w1,w2),
                                                       @concat_digit_pos(@add_with_carry(p1,p2),
                                                                     @add_with_carry_word(w1,w2)),
                                                       @concat_digit_pos(+(p1,p2),@add_with_carry_word(w1,w2)));
     +(@succ_pos(p1),p2) = @succ_pos(+(p1,p2));
     +(p1,@succ_pos(p2)) = @succ_pos(+(p1,p2));
     @plus_pos(p1,p2) = +(p1,p2);

% @add_with_carry(p1,p2) = p1+p2+1. The digits sum to t+2+o*N, with t = @add_with_carry_word(w1,w2) and
% o = @add_with_carry_overflow_word(w1,w2); the carry o+[t = max] is 2 only if w1 = w2 = max.
     @add_with_carry(@most_significant_digit_pos(w1),@most_significant_digit_pos(w2)) =
           if(@add_with_carry_overflow_word(w1,w2),
              @concat_digit_pos(if(@equals_max_word(@add_with_carry_word(w1,w2)),
                               @most_significant_digit_pos(@one_word),
                               @most_significant_digit_pos(@zero_word)),
                            @succ_word(@add_with_carry_word(w1,w2))),
              if(@equals_max_word(@add_with_carry_word(w1,w2)),
                 @concat_digit_pos(@most_significant_digit_pos(@zero_word),@zero_word),
                 @most_significant_digit_pos(@succ_word(@add_with_carry_word(w1,w2)))));
     @add_with_carry(@concat_digit_pos(p1,w1),@most_significant_digit_pos(w2)) =
           @concat_digit_pos(if(@add_with_carry_overflow_word(w1,w2),
                            if(@equals_max_word(@add_with_carry_word(w1,w2)),
                               @succ_pos(@succ_pos(p1)),
                               @succ_pos(p1)),
                            if(@equals_max_word(@add_with_carry_word(w1,w2)),@succ_pos(p1),p1)),
                         @succ_word(@add_with_carry_word(w1,w2)));
     @add_with_carry(@most_significant_digit_pos(w1),@concat_digit_pos(p2,w2)) =
           @concat_digit_pos(if(@add_with_carry_overflow_word(w1,w2),
                            if(@equals_max_word(@add_with_carry_word(w1,w2)),
                               @succ_pos(@succ_pos(p2)),
                               @succ_pos(p2)),
                            if(@equals_max_word(@add_with_carry_word(w1,w2)),@succ_pos(p2),p2)),
                         @succ_word(@add_with_carry_word(w1,w2)));
     @add_with_carry(@concat_digit_pos(p1,w1),@concat_digit_pos(p2,w2)) =
           @concat_digit_pos(if(@add_with_carry_overflow_word(w1,w2),
                            if(@equals_max_word(@add_with_carry_word(w1,w2)),
                               @succ_pos(@add_with_carry(p1,p2)),
                               @add_with_carry(p1,p2)),
                            if(@equals_max_word(@add_with_carry_word(w1,w2)),@add_with_carry(p1,p2),+(p1,p2))),
                         @succ_word(@add_with_carry_word(w1,w2)));

% A digit w+1 is multiplied as the standard word @succ_word(w) if w is not @max_word, and the digit N = 2^n is a shift.
% @times_digit(p,w) = p*(w+1), @times_base(p) = p*N, @plus_shift(p,q) = p*N+q.
% Jitty tries a rule with only variables on the left before rewriting arguments, so p*(w2+1) is split on p to let
% two single digits be multiplied directly: (w1+1)*(w2+1) = h*N+l+1 with l and h the words of @times_digits_word.
     *(@most_significant_digit_pos(w1),@most_significant_digit_pos(w2)) =
           @times_whr_mult_overflow(@times_digits_word(w1,w2),@times_digits_overflow_word(w1,w2));
     *(@concat_digit_pos(p1,w1),@most_significant_digit_pos(w2)) = @times_digit(@concat_digit_pos(p1,w1),w2);
     *(@succ_pos(p1),@most_significant_digit_pos(w2)) = @times_digit(@succ_pos(p1),w2);
     *(@most_significant_digit_pos(w1),@concat_digit_pos(p2,w2)) = @times_digit(@concat_digit_pos(p2,w2),w1);
     *(@concat_digit_pos(p1,w1),@concat_digit_pos(p2,w2)) = if(<(p1,p2),
                                                       @times_ordered(@concat_digit_pos(p1,w1),@concat_digit_pos(p2,w2)),
                                                       @times_ordered(@concat_digit_pos(p2,w2),@concat_digit_pos(p1,w1)));
     @times_ordered(@most_significant_digit_pos(w1),p2) = @times_digit(p2,w1);
     @times_ordered(@concat_digit_pos(p1,w1),p2) = @plus_shift(@times_ordered(p1,p2),@times_digit(p2,w1));
     @times_digit(p,w1) = if(@equals_max_word(w1),@times_base(p),@times_overflow(p,@succ_word(w1),@zero_word));
     @times_base(p) = if(@equals_one(p),@most_significant_digit_pos(@max_word),@concat_digit_pos(@pospred(p),@max_word));
     @plus_shift(p,@most_significant_digit_pos(w1)) = @concat_digit_pos(p,w1);
     @plus_shift(p,@concat_digit_pos(p2,w2)) = @concat_digit_pos(+(p,p2),w2);

% @times_overflow(p,v,c) = p*v+c for v >= 1 (it is only called with v >= 1), with the code functions
% @times_bij_word and @times_bij_overflow_word. @times_whr_mult_overflow(w1,w2) = w2*N+w1+1.
     @times_overflow(@most_significant_digit_pos(w1),w2,overflow) =
           @times_whr_mult_overflow(@times_bij_word(w1,w2,overflow),@times_bij_overflow_word(w1,w2,overflow));
     @times_overflow(@concat_digit_pos(p1,w1),w2,overflow) =
           @concat_digit_pos(@times_overflow(p1,w2,@times_bij_overflow_word(w1,w2,overflow)),
                         @times_bij_word(w1,w2,overflow));
     @times_whr_mult_overflow(w1,w2) = if(@equals_zero_word(w2),
                                          @most_significant_digit_pos(w1),
                                          @concat_digit_pos(@most_significant_digit_pos(@pred_word(w2)),w1));

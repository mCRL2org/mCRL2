% Author(s): Jan Friso Groote, Jeroen Keiren
% Copyright: see the accompanying file COPYING or copy at
% https://github.com/mCRL2org/mCRL2/blob/master/COPYING
%
% Distributed under the Boost Software License, Version 1.0.
% (See accompanying file LICENSE_1_0.txt or copy at
% http://www.boost.org/LICENSE_1_0.txt)
%
% Specification of the Nat data sort, over the Pos of pos64.spec in bijective base 2^n.

#include machine_word.spec
#include bool.spec
#include pos64.spec
#supertypeof Pos

sort Nat <"nat">;
% Auxiliary sort natpair, pair of natural numbers
     @NatNatPair <"natnatpair">;

cons @c0 <"c0">: Nat                                                                                          internal defined_by_rewrite_rules;
     @succ_nat <"succ_nat">: Nat <"arg"> -> Nat                                                               internal defined_by_rewrite_rules;
     @nnPair <"nnpair">: Nat <"arg1"> # Nat <"arg2"> -> @NatNatPair                                           internal defined_by_rewrite_rules;

map  @most_significant_digit_nat <"most_significant_digit_nat">: @word <"arg"> -> Nat                         internal defined_by_rewrite_rules;
     @concat_digit_nat <"concat_digit_nat">: Pos <"arg1"> # @word <"arg2"> -> Nat                             internal defined_by_rewrite_rules;
     @equals_zero <"equals_zero">: Nat <"arg"> -> Bool                                                        internal defined_by_rewrite_rules;
     @not_equals_zero <"not_equals_zero">: Nat <"arg"> -> Bool                                                internal defined_by_rewrite_rules;
     @equals_one <"equals_one">: Nat <"arg"> -> Bool                                                          internal defined_by_rewrite_rules;
     Pos2Nat <"pos2nat">: Pos <"arg"> -> Nat                                                                  external defined_by_rewrite_rules;
     Nat2Pos <"nat2pos">: Nat <"arg"> -> Pos                                                                  external defined_by_rewrite_rules;
     succ <"succ">: Nat <"arg"> -> Pos                                                                        external defined_by_rewrite_rules;
     max <"maximum">: Pos <"left"> # Nat <"right"> -> Pos                                                     external defined_by_rewrite_rules;
     max <"maximum">: Nat <"left"> # Pos <"right"> -> Pos                                                     external defined_by_rewrite_rules;
     max <"maximum">: Nat <"left"> # Nat <"right"> -> Nat                                                     external defined_by_rewrite_rules;
     min <"minimum">: Nat <"left"> # Nat <"right"> -> Nat                                                     external defined_by_rewrite_rules;
     pred <"pred">: Pos <"arg"> -> Nat                                                                        external defined_by_rewrite_rules;
     + <"plus">: Pos <"left"> # Nat <"right"> -> Pos                                                          external defined_by_rewrite_rules;
     + <"plus">: Nat <"left"> # Pos <"right"> -> Pos                                                          external defined_by_rewrite_rules;
     + <"plus">: Nat <"left"> # Nat <"right"> -> Nat                                                          external defined_by_rewrite_rules;
     @plus_nat <"auxiliary_plus_nat">: Nat <"left"> # Nat <"right"> -> Nat                                    external defined_by_rewrite_rules;
     * <"times">: Nat <"left"> # Nat <"right"> -> Nat                                                         external defined_by_rewrite_rules;
     @natpred <"natpred">: Nat <"arg"> -> Nat                                                                 internal defined_by_rewrite_rules;
     @monus <"monus">: Nat <"left"> # Nat <"right"> -> Nat                                                    internal defined_by_rewrite_rules;
     @monus_pos <"monus_pos">: Pos <"left"> # Pos <"right"> -> Nat                                            internal defined_by_rewrite_rules;
     @monus_whr <"monus_whr">: Pos <"arg1"> # @word <"arg2"> # Pos <"arg3"> # @word <"arg4"> # Nat <"arg5"> -> Nat internal defined_by_rewrite_rules;
     @swap_zero <"swap_zero">: Nat <"left"> # Nat <"right"> -> Nat                                            internal defined_by_rewrite_rules;
     @swap_zero_add <"swap_zero_add">: Nat <"arg1"> # Nat <"arg2"> # Nat <"arg3"> # Nat <"arg4"> -> Nat       internal defined_by_rewrite_rules;
     @swap_zero_min <"swap_zero_min">: Nat <"arg1"> # Nat <"arg2"> # Nat <"arg3"> # Nat <"arg4"> -> Nat       internal defined_by_rewrite_rules;
     @swap_zero_monus <"swap_zero_monus">: Nat <"arg1"> # Nat <"arg2"> # Nat <"arg3"> # Nat <"arg4"> -> Nat   internal defined_by_rewrite_rules;
     @first <"first">: @NatNatPair <"arg"> -> Nat                                                             internal defined_by_rewrite_rules;
     @last <"last">: @NatNatPair <"arg"> -> Nat                                                               internal defined_by_rewrite_rules;
     @is_odd <"is_odd">: Nat <"arg"> -> Bool                                                                  internal defined_by_rewrite_rules;
     @div2 <"div2">: Nat <"arg"> -> Nat                                                                       internal defined_by_rewrite_rules;
     @msd <"msd">: Nat <"arg"> -> @word                                                                       internal defined_by_rewrite_rules;
     exp <"exp">: Nat <"left"> # Nat <"right"> -> Nat                                                         external defined_by_rewrite_rules;
     exp <"exp">: Pos <"left"> # Nat <"right"> -> Pos                                                         external defined_by_rewrite_rules;
     @exp_aux3n <"exp_aux3n">: Bool <"arg1"> # Nat <"arg2"> # @word <"arg3"> -> Nat                           internal defined_by_rewrite_rules;
     @exp_aux4n <"exp_aux4n">: Bool <"arg1"> # Nat <"arg2"> # Nat <"arg3"> # @word <"arg4"> -> Nat            internal defined_by_rewrite_rules;
     @exp_aux3p <"exp_aux3p">: Bool <"arg1"> # Pos <"arg2"> # @word <"arg3"> -> Pos                           internal defined_by_rewrite_rules;
     @exp_aux4p <"exp_aux4p">: Bool <"arg1"> # Pos <"arg2"> # Nat <"arg3"> # @word <"arg4"> -> Pos            internal defined_by_rewrite_rules;
     @exp_auxtruen <"exp_auxtruen">: Nat <"arg1"> # Nat <"arg2"> # @word <"arg3"> -> Nat                      internal defined_by_rewrite_rules;
     @exp_auxfalsen <"exp_auxfalsen">: Nat <"arg1"> # Nat <"arg2"> # @word <"arg3"> -> Nat                    internal defined_by_rewrite_rules;
     @exp_auxtruep <"exp_auxtruep">: Pos <"arg1"> # Nat <"arg2"> # @word <"arg3"> -> Pos                      internal defined_by_rewrite_rules;
     @exp_auxfalsep <"exp_auxfalsep">: Pos <"arg1"> # Nat <"arg2"> # @word <"arg3"> -> Pos                    internal defined_by_rewrite_rules;
     div <"div">: Nat <"left"> # Pos <"right"> -> Nat                                                         external defined_by_rewrite_rules;
     mod <"mod">: Nat <"left"> # Pos <"right"> -> Nat                                                         external defined_by_rewrite_rules;
     @div_nat <"div_nat">: Nat <"left"> # Nat <"right"> -> Nat                                                internal defined_by_rewrite_rules;
     @mod_nat <"mod_nat">: Nat <"left"> # Nat <"right"> -> Nat                                                internal defined_by_rewrite_rules;
     @mod_nat_word <"mod_nat_word">: Nat <"arg1"> # @word <"arg2"> -> @word                                   internal defined_by_rewrite_rules;
     @divmod_word <"divmod_word">: Nat <"arg1"> # @word <"arg2"> -> @NatNatPair                               internal defined_by_rewrite_rules;
     @divmod_word_whr <"divmod_word_whr">: @word <"arg1"> # @word <"arg2"> # @NatNatPair <"arg3"> -> @NatNatPair internal defined_by_rewrite_rules;
     @divmod_aux <"divmod_aux">: Nat <"left"> # Nat <"right"> -> @NatNatPair                                  internal defined_by_rewrite_rules;
     @divmod_aux_whr1 <"divmod_aux_whr1">: Nat <"arg1"> # @NatNatPair <"arg2"> # @word <"arg3"> -> @NatNatPair internal defined_by_rewrite_rules;
     @divmod_aux_whr2 <"divmod_aux_whr2">: Nat <"arg1"> # Nat <"arg2"> # Nat <"arg3"> -> @NatNatPair          internal defined_by_rewrite_rules;
     @divmod_aux_whr3 <"divmod_aux_whr3">: Nat <"arg1"> # Nat <"arg2"> # Nat <"arg3"> # @word <"arg4"> -> @NatNatPair internal defined_by_rewrite_rules;
     @div_bold <"div_bold">: Nat <"left"> # Nat <"right"> -> @word                                            internal defined_by_rewrite_rules;
     @div_bold_whr1 <"div_bold_whr1">: Nat <"arg1"> # Nat <"arg2"> # Nat <"arg3"> -> @word                    internal defined_by_rewrite_rules;
     @div_bold_whr2 <"div_bold_whr2">: Nat <"arg1"> # @word <"arg2"> # @word <"arg3"> # @word <"arg4"> -> @word internal defined_by_rewrite_rules;
     @div_bold_whr3 <"div_bold_whr3">: Nat <"arg1"> # Nat <"arg2"> # @word <"arg3"> -> @word                  internal defined_by_rewrite_rules;
     sqrt <"sqrt">: Nat <"arg"> -> Nat                                                                        external defined_by_rewrite_rules;
     @sqrt_whr1 <"sqrt_whr1">: Nat <"arg1"> # Nat <"arg2"> # @word <"arg3"> -> Nat                            internal defined_by_rewrite_rules;
     @sqrt_whr2 <"sqrt_whr2">: Nat <"arg1"> # Nat <"arg2"> # @word <"arg3"> # @word <"arg4"> -> Nat           internal defined_by_rewrite_rules;
     @sqrt_whr3 <"sqrt_whr3">: Nat <"arg1"> # Nat <"arg2"> # @word <"arg3"> # @word <"arg4"> # @word <"arg5"> -> Nat internal defined_by_rewrite_rules;
     @sqrt_pair <"sqrt_pair">: Nat <"arg"> -> @NatNatPair                                                     internal defined_by_rewrite_rules;
     @sqrt_pair_whr1 <"sqrt_pair_whr1">: Nat <"arg1"> # Nat <"arg2"> # @word <"arg3"> -> @NatNatPair          internal defined_by_rewrite_rules;
     @sqrt_pair_whr2 <"sqrt_pair_whr2">: Nat <"left"> # Nat <"right"> -> @NatNatPair                          internal defined_by_rewrite_rules;
     @sqrt_pair_whr3 <"sqrt_pair_whr3">: @word <"arg1"> # @word <"arg2"> # @NatNatPair <"arg3"> -> @NatNatPair internal defined_by_rewrite_rules;
     @sqrt_pair_whr4 <"sqrt_pair_whr4">: Nat <"left"> # Nat <"right"> -> @NatNatPair                          internal defined_by_rewrite_rules;
     @sqrt_pair_whr5 <"sqrt_pair_whr5">: Nat <"arg1"> # Nat <"arg2"> # Nat <"arg3"> -> @NatNatPair            internal defined_by_rewrite_rules;
     @sqrt_pair_whr6 <"sqrt_pair_whr6">: Nat <"arg1"> # Nat <"arg2"> # Nat <"arg3"> -> @NatNatPair            internal defined_by_rewrite_rules;

var  p: Pos;
     p1: Pos;
     p2: Pos;
     n: Nat;
     n1: Nat;
     n2: Nat;
     m: Nat;
     m1: Nat;
     m2: Nat;
     pr: @NatNatPair;
     w1: @word;
     w2: @word;
     w3: @word;
     w4: @word;
     overflow: @word;

% @most_significant_digit_nat(w) is w and @concat_digit_nat(p,w) is p*2^n+w, with a high part p of sort Pos.
% The high part is never 0, so no number has a leading zero, and no equation on a digit pattern has a condition.
eqn  @c0 = @most_significant_digit_nat(@zero_word);
     @equals_zero(@most_significant_digit_nat(w1)) = @equals_zero_word(w1);
     @equals_zero(@concat_digit_nat(p,w1)) = false;
     @equals_zero(@succ_nat(n)) = false;
     @not_equals_zero(@most_significant_digit_nat(w1)) = @not_equals_zero_word(w1);
     @not_equals_zero(@concat_digit_nat(p,w1)) = true;
     @not_equals_zero(@succ_nat(n)) = true;
     @equals_one(@most_significant_digit_nat(w1)) = @equals_one_word(w1);
     @equals_one(@concat_digit_nat(p,w1)) = false;

% succ and pred only relabel: n and n+1 have the same digits.
     @succ_nat(@most_significant_digit_nat(w1)) = if(@equals_max_word(w1),
                                                    @concat_digit_nat(@most_significant_digit_pos(@zero_word),
                                                                     @zero_word),
                                                    @most_significant_digit_nat(@succ_word(w1)));
     @succ_nat(@concat_digit_nat(p,w1)) =
           if(@equals_max_word(w1),@concat_digit_nat(@succ_pos(p),@zero_word),@concat_digit_nat(p,@succ_word(w1)));
     succ(@most_significant_digit_nat(w1)) = @most_significant_digit_pos(w1);
     succ(@concat_digit_nat(p,w1)) = @concat_digit_pos(p,w1);
     pred(@most_significant_digit_pos(w1)) = @most_significant_digit_nat(w1);
     pred(@concat_digit_pos(p,w1)) = @concat_digit_nat(p,w1);
% For open terms: +(n,p) and max turn n + p into succ(...) and put pred on p, which must still
% reduce after the enumerator splits n into @succ_nat(n') or p into @succ_pos(p'); otherwise
% y + 20 == 25 (y:Nat) and Pos2Nat(20) + p == 25 (p:Pos) do not terminate.
     succ(@succ_nat(n)) = @succ_pos(succ(n));
     pred(@succ_pos(p)) = @succ_nat(pred(p));

% The rules for comparison operators in conjunction with @succ_nat are required in enumerations.
     ==(@most_significant_digit_nat(w1),@most_significant_digit_nat(w2)) = @equal(w1,w2);
     ==(@concat_digit_nat(p,w1),@most_significant_digit_nat(w2)) = false;
     ==(@most_significant_digit_nat(w1),@concat_digit_nat(p,w2)) = false;
     ==(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w2)) = &&(@equal(w1,w2),==(p1,p2));
     @equals_zero(n2) -> ==(@succ_nat(n1),n2) = false;
     @not_equals_zero(n2) -> ==(@succ_nat(n1),n2) = ==(n1,@natpred(n2));
     @equals_zero(n1) -> ==(n1,@succ_nat(n2)) = false;
     @not_equals_zero(n1) -> ==(n1,@succ_nat(n2)) = ==(@natpred(n1),n2);

% Less than.
     <(@most_significant_digit_nat(w1),@most_significant_digit_nat(w2)) = @less(w1,w2);
     <(@concat_digit_nat(p,w1),@most_significant_digit_nat(w2)) = false;
     <(@most_significant_digit_nat(w1),@concat_digit_nat(p,w2)) = true;
     <(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w2)) = if(@less(w1,w2),<=(p1,p2),<(p1,p2));
     <(@succ_nat(n1),n2) = &&(<(@most_significant_digit_nat(@one_word),n2),<(n1,@natpred(n2)));
     <(n1,@succ_nat(n2)) = <=(n1,n2);
     less_total(n,m) = <(n,m);
     @equals_zero_word(w1) -> <(n,@most_significant_digit_nat(w1)) = false;

% Less than or equal.
     <=(@most_significant_digit_nat(w1),@most_significant_digit_nat(w2)) = @less_equal(w1,w2);
     <=(@concat_digit_nat(p,w1),@most_significant_digit_nat(w2)) = false;
     <=(@most_significant_digit_nat(w1),@concat_digit_nat(p,w2)) = true;
     <=(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w2)) = if(@less_equal(w1,w2),<=(p1,p2),<(p1,p2));
     <=(@succ_nat(n1),n2) = <(n1,n2);
     <=(n1,@succ_nat(n2)) = <=(@natpred(n1),n2);
     @equals_zero_word(w1) -> <=(@most_significant_digit_nat(w1),n) = true;

% Conversions. The condition of Nat2Pos(@most_significant_digit_nat(w)) leaves Nat2Pos(0) unspecified.
     Pos2Nat(@most_significant_digit_pos(w1)) = if(@equals_max_word(w1),
                                               @concat_digit_nat(@most_significant_digit_pos(@zero_word),@zero_word),
                                               @most_significant_digit_nat(@succ_word(w1)));
     Pos2Nat(@concat_digit_pos(p,w1)) =
           if(@equals_max_word(w1),@concat_digit_nat(@succ_pos(p),@zero_word),@concat_digit_nat(p,@succ_word(w1)));
     Pos2Nat(@succ_pos(p)) = @succ_nat(Pos2Nat(p));
     Pos2Nat(succ(n)) = @succ_nat(n);
% max(p,n) and max(n,p) put Nat2Pos on a variable n, which the enumerator splits into @succ_nat(n').
     Nat2Pos(@succ_nat(n)) = succ(n);
     !(@equals_zero_word(w1)) -> Nat2Pos(@most_significant_digit_nat(w1)) =
           @most_significant_digit_pos(@pred_word(w1));
     Nat2Pos(@concat_digit_nat(p,w1)) = if(@equals_zero_word(w1),@times_base(p),@concat_digit_pos(p,@pred_word(w1)));

% max on Pos and Nat compares pred(p) with n.
     max(p,n) = if(<(pred(p),n),Nat2Pos(n),p);
     max(n,p) = if(<(pred(p),n),Nat2Pos(n),p);
     max(m,n) = if(<=(m,n),n,m);
     min(m,n) = if(<=(m,n),m,n);

% Predecessor.
     @natpred(@most_significant_digit_nat(w1)) = if(@equals_zero_word(w1),
                                                   @most_significant_digit_nat(@zero_word),
                                                   @most_significant_digit_nat(@pred_word(w1)));
     @natpred(@concat_digit_nat(p,w1)) =
           if(@equals_zero_word(w1),
              if(@equals_one(p),@most_significant_digit_nat(@max_word),@concat_digit_nat(@pospred(p),@max_word)),
              @concat_digit_nat(p,@pred_word(w1)));
     @natpred(@succ_nat(n)) = n;

% Addition; @add_with_carry on the high parts is that of Pos.
     +(@most_significant_digit_nat(w1),@most_significant_digit_nat(w2)) =
           if(@add_overflow_word(w1,w2),
              @concat_digit_nat(@most_significant_digit_pos(@zero_word),@add_word(w1,w2)),
              @most_significant_digit_nat(@add_word(w1,w2)));
     +(@concat_digit_nat(p1,w1),@most_significant_digit_nat(w2)) = if(@add_overflow_word(w1,w2),
                                                                    @concat_digit_nat(@succ_pos(p1),
                                                                                     @add_word(w1,w2)),
                                                                    @concat_digit_nat(p1,@add_word(w1,w2)));
     +(@most_significant_digit_nat(w1),@concat_digit_nat(p2,w2)) = if(@add_overflow_word(w1,w2),
                                                                    @concat_digit_nat(@succ_pos(p2),
                                                                                     @add_word(w1,w2)),
                                                                    @concat_digit_nat(p2,@add_word(w1,w2)));
     +(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w2)) = if(@add_overflow_word(w1,w2),
                                                             @concat_digit_nat(@add_with_carry(p1,p2),
                                                                              @add_word(w1,w2)),
                                                             @concat_digit_nat(+(p1,p2),@add_word(w1,w2)));
% n + p is split on its arguments, as jitty tries a rule with only variables on the left before rewriting
% arguments; w1 + (w2+1) is the digit @add_word(w1,w2) of Pos with carry @add_overflow_word(w1,w2).
     +(@most_significant_digit_nat(w1),@most_significant_digit_pos(w2)) =
           if(@add_overflow_word(w1,w2),
              @concat_digit_pos(@most_significant_digit_pos(@zero_word),@add_word(w1,w2)),
              @most_significant_digit_pos(@add_word(w1,w2)));
     +(@concat_digit_nat(p1,w1),@most_significant_digit_pos(w2)) = if(@add_overflow_word(w1,w2),
                                                                    @concat_digit_pos(@succ_pos(p1),@add_word(w1,w2)),
                                                                    @concat_digit_pos(p1,@add_word(w1,w2)));
     +(@most_significant_digit_nat(w1),@concat_digit_pos(p2,w2)) = if(@add_overflow_word(w1,w2),
                                                                    @concat_digit_pos(@succ_pos(p2),@add_word(w1,w2)),
                                                                    @concat_digit_pos(p2,@add_word(w1,w2)));
     +(@concat_digit_nat(p1,w1),@concat_digit_pos(p2,w2)) = if(@add_overflow_word(w1,w2),
                                                             @concat_digit_pos(@add_with_carry(p1,p2),@add_word(w1,w2)),
                                                             @concat_digit_pos(+(p1,p2),@add_word(w1,w2)));
     +(n1,succ(n2)) = succ(+(n1,n2));
     +(p,n) = +(n,p);
     +(@succ_nat(n1),n2) = @succ_nat(+(n1,n2));
     +(n1,@succ_nat(n2)) = @succ_nat(+(n1,n2));
     +(@succ_nat(n1),p2) = @succ_pos(+(n1,p2));
     +(n1,@succ_pos(p2)) = @succ_pos(+(n1,p2));
     +(@succ_pos(p1),n2) = @succ_pos(+(p1,n2));
     +(p1,@succ_nat(n2)) = @succ_pos(+(p1,n2));
     @plus_nat(n1,n2) = +(n1,n2);

% Multiplication. Two numbers of more than one word are multiplied in Pos.
     *(@most_significant_digit_nat(w1),@most_significant_digit_nat(w2)) =
           if(@equals_zero_word(@times_overflow_word(w1,w2)),
              @most_significant_digit_nat(@times_word(w1,w2)),
              @concat_digit_nat(@most_significant_digit_pos(@pred_word(@times_overflow_word(w1,w2))),
                               @times_word(w1,w2)));
     *(@most_significant_digit_nat(w1),@concat_digit_nat(p2,w2)) =
           if(@equals_zero_word(w1),
              @most_significant_digit_nat(@zero_word),
              @concat_digit_nat(@times_overflow(p2,w1,@times_overflow_word(w1,w2)),@times_word(w1,w2)));
     *(@concat_digit_nat(p1,w1),@most_significant_digit_nat(w2)) =
           if(@equals_zero_word(w2),
              @most_significant_digit_nat(@zero_word),
              @concat_digit_nat(@times_overflow(p1,w2,@times_overflow_word(w1,w2)),@times_word(w1,w2)));
     *(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w2)) = Pos2Nat(*(Nat2Pos(@concat_digit_nat(p1,w1)),
                                                                    Nat2Pos(@concat_digit_nat(p2,w2))));

% Truncated subtraction, through @monus_pos : Pos # Pos -> Nat.
% Jitty tries a rule with only variables on the left before rewriting arguments, so the cases are split on the
% first argument to let two single words be subtracted directly.
     @monus(@most_significant_digit_nat(w1),@most_significant_digit_nat(w2)) = @most_significant_digit_nat(@monus_word(w1,w2));
     @monus(@most_significant_digit_nat(w1),@concat_digit_nat(p2,w2)) = @most_significant_digit_nat(@zero_word);
     @monus(@most_significant_digit_nat(w1),@succ_nat(n2)) = @monus_pos(succ(@most_significant_digit_nat(w1)),succ(@succ_nat(n2)));
     @monus(@concat_digit_nat(p1,w1),n2) = @monus_pos(succ(@concat_digit_nat(p1,w1)),succ(n2));
     @monus(@succ_nat(n1),n2) = @monus_pos(succ(@succ_nat(n1)),succ(n2));
     @monus_pos(@most_significant_digit_pos(w1),@most_significant_digit_pos(w2)) =
           @most_significant_digit_nat(@monus_word(w1,w2));
     @monus_pos(@most_significant_digit_pos(w1),@concat_digit_pos(p2,w2)) = @most_significant_digit_nat(@zero_word);
     @monus_pos(@concat_digit_pos(p1,w1),@most_significant_digit_pos(w2)) =
           if(@less(w1,w2),
              if(@equals_one(p1),
                 @most_significant_digit_nat(@minus_word(w1,w2)),
                 @concat_digit_nat(@pospred(p1),@minus_word(w1,w2))),
              @concat_digit_nat(p1,@minus_word(w1,w2)));
     @monus_pos(@concat_digit_pos(p1,w1),@concat_digit_pos(p2,w2)) = @monus_whr(p1,w1,p2,w2,@monus_pos(p1,p2));
     @monus_whr(p1,w1,p2,w2,m) = if(@less(w1,w2),
                                    if(@equals_zero(m),
                                       @most_significant_digit_nat(@zero_word),
                                       if(@equals_one(m),
                                          @most_significant_digit_nat(@minus_word(w1,w2)),
                                          @concat_digit_nat(Nat2Pos(@natpred(m)),@minus_word(w1,w2)))),
                                    if(@equals_zero(m),
                                       if(==(p1,p2),
                                          @most_significant_digit_nat(@minus_word(w1,w2)),
                                          @most_significant_digit_nat(@zero_word)),
                                       @concat_digit_nat(Nat2Pos(m),@minus_word(w1,w2))));

     @swap_zero(m,n1) =
           if(@equals_zero(n1),m,if(@equals_zero(m),n1,if(==(n1,m),@most_significant_digit_nat(@zero_word),n1)));
     @swap_zero_add(n1,n2,m1,m2) =
           if(@equals_zero(n1),
              if(@equals_zero(n2),+(m1,m2),if(@equals_zero(m1),m2,@swap_zero(n2,+(m1,@swap_zero(n2,m2))))),
              if(@equals_zero(n2),
                 if(@equals_zero(m2),m1,@swap_zero(n1,+(@swap_zero(n1,m1),m2))),
                 @swap_zero(+(n1,n2),+(@swap_zero(n1,m1),@swap_zero(n2,m2)))));
     @swap_zero_min(n1,n2,m1,m2) =
           if(@equals_zero(n1),
              if(@equals_zero(n2),
                 min(m1,m2),
                 if(@equals_zero(m1),@most_significant_digit_nat(@zero_word),min(m1,@swap_zero(n2,m2)))),
              if(@equals_zero(n2),
                 if(@equals_zero(m2),@most_significant_digit_nat(@zero_word),min(@swap_zero(n1,m1),m2)),
                 @swap_zero(min(n1,n2),min(@swap_zero(n1,m1),@swap_zero(n2,m2)))));
     @swap_zero_monus(n1,n2,m1,m2) =
           if(@equals_zero(n1),
              if(@equals_zero(n2),
                 @monus(m1,m2),
                 if(@equals_zero(m1),@most_significant_digit_nat(@zero_word),@monus(m1,@swap_zero(n2,m2)))),
              if(@equals_zero(n2),
                 if(@equals_zero(m2),m1,@swap_zero(n1,@monus(@swap_zero(n1,m1),m2))),
                 @swap_zero(@monus(n1,n2),@monus(@swap_zero(n1,m1),@swap_zero(n2,m2)))));

% Pairs of natural numbers.
     ==(@nnPair(n1,n2),@nnPair(m1,m2)) = &&(==(n1,m1),==(n2,m2));
     <(@nnPair(n1,n2),@nnPair(m1,m2)) = ||(<(n1,m1),&&(==(n1,m1),<(n2,m2)));
     <=(@nnPair(n1,n2),@nnPair(m1,m2)) = ||(<(n1,m1),&&(==(n1,m1),<=(n2,m2)));
     @first(@nnPair(m,n)) = m;
     @last(@nnPair(m,n)) = n;

% @div2 tests whether @div2 of the high part is 0, so it creates no leading zero.
     @is_odd(@most_significant_digit_nat(w1)) = @rightmost_bit(w1);
     @is_odd(@concat_digit_nat(p,w1)) = @rightmost_bit(w1);
     @div2(@most_significant_digit_nat(w1)) = @most_significant_digit_nat(@shift_right(false,w1));
     @div2(@concat_digit_nat(p,w1)) = if(@equals_zero(@div2(Pos2Nat(p))),
                                        @most_significant_digit_nat(@shift_right(@is_odd(Pos2Nat(p)),w1)),
                                        @concat_digit_nat(Nat2Pos(@div2(Pos2Nat(p))),
                                                         @shift_right(@is_odd(Pos2Nat(p)),w1)));
     @msd(@most_significant_digit_nat(w1)) = w1;
     @msd(@concat_digit_nat(p,w1)) = @msd(Pos2Nat(p));

% Exponentiation; the auxiliary mappings take the high part of the exponent as a Nat.
     exp(n,@most_significant_digit_nat(w1)) = @exp_aux3n(@rightmost_bit(w1),n,w1);
     exp(n,@concat_digit_nat(p,w1)) = @exp_aux4n(@rightmost_bit(w1),n,Pos2Nat(p),w1);
     @exp_aux3n(true,n,w1) =
           if(@equals_one_word(w1),
              n,
              *(n,@exp_aux3n(@rightmost_bit(@shift_right(false,w1)),*(n,n),@shift_right(false,w1))));
     @exp_aux3n(false,n,w1) =
           if(@equals_zero_word(w1),
              @most_significant_digit_nat(@one_word),
              @exp_aux3n(@rightmost_bit(@shift_right(false,w1)),*(n,n),@shift_right(false,w1)));
     @exp_aux4n(true,n,n1,w1) = @exp_auxtruen(n,@div2(n1),@shift_right(@is_odd(n1),w1));
     @exp_auxtruen(n,n1,w1) = if(@equals_zero(n1),
                                 *(n,@exp_aux3n(@rightmost_bit(w1),*(n,n),w1)),
                                 *(n,@exp_aux4n(@rightmost_bit(w1),*(n,n),n1,w1)));
     @exp_aux4n(false,n,n1,w1) = @exp_auxfalsen(n,@div2(n1),@shift_right(@is_odd(n1),w1));
     @exp_auxfalsen(n,n1,w1) = if(@equals_zero(n1),
                                  @exp_aux3n(@rightmost_bit(w1),*(n,n),w1),
                                  @exp_aux4n(@rightmost_bit(w1),*(n,n),n1,w1));

% The 1 of Pos in @exp_aux3p is @most_significant_digit_pos(@zero_word).
     exp(p,@most_significant_digit_nat(w1)) = @exp_aux3p(@rightmost_bit(w1),p,w1);
     exp(p,@concat_digit_nat(p1,w1)) = @exp_aux4p(@rightmost_bit(w1),p,Pos2Nat(p1),w1);
     @exp_aux3p(true,p,w1) =
           if(@equals_one_word(w1),
              p,
              *(p,@exp_aux3p(@rightmost_bit(@shift_right(false,w1)),*(p,p),@shift_right(false,w1))));
     @exp_aux3p(false,p,w1) =
           if(@equals_zero_word(w1),
              @most_significant_digit_pos(@zero_word),
              @exp_aux3p(@rightmost_bit(@shift_right(false,w1)),*(p,p),@shift_right(false,w1)));
     @exp_aux4p(true,p,n1,w1) = @exp_auxtruep(p,@div2(n1),@shift_right(@is_odd(n1),w1));
     @exp_auxtruep(p,n1,w1) = if(@equals_zero(n1),
                                 *(p,@exp_aux3p(@rightmost_bit(w1),*(p,p),w1)),
                                 *(p,@exp_aux4p(@rightmost_bit(w1),*(p,p),n1,w1)));
     @exp_aux4p(false,p,n1,w1) = @exp_auxfalsep(p,@div2(n1),@shift_right(@is_odd(n1),w1));
     @exp_auxfalsep(p,n1,w1) = if(@equals_zero(n1),
                                  @exp_aux3p(@rightmost_bit(w1),*(p,p),w1),
                                  @exp_aux4p(@rightmost_bit(w1),*(p,p),n1,w1));

% div and mod convert the divisor once with Pos2Nat. @div_nat and @mod_nat agree with x div 0 = 0 and x mod 0 = x.
% div is split on its arguments like mod, so that a single word divided by a single-digit Pos is one code function.
     div(@most_significant_digit_nat(w1),@most_significant_digit_pos(w2)) = @most_significant_digit_nat(@div_pos_word(w1,w2));
     div(@most_significant_digit_nat(w1),@concat_digit_pos(p2,w2)) = @most_significant_digit_nat(@zero_word);
     div(@most_significant_digit_nat(w1),@succ_pos(p)) = @div_nat(@most_significant_digit_nat(w1),Pos2Nat(@succ_pos(p)));
% A two-word Nat with a single-digit high part w3+1 divided by a single-digit Pos w2+1 is computed directly; its
% quotient is a single word if w3 < w2, otherwise @div_pos_doubleword_overflow is its high word minus 1.
     div(@concat_digit_nat(@most_significant_digit_pos(w3),w1),@most_significant_digit_pos(w2)) =
           if(@less(w3,w2),
              @most_significant_digit_nat(@div_pos_doubleword(w3,w1,w2)),
              @concat_digit_nat(@most_significant_digit_pos(@div_pos_doubleword_overflow(w3,w1,w2)),
                                @div_pos_doubleword(w3,w1,w2)));
     div(@concat_digit_nat(@concat_digit_pos(p1,w3),w1),@most_significant_digit_pos(w2)) =
           @div_nat(@concat_digit_nat(@concat_digit_pos(p1,w3),w1),Pos2Nat(@most_significant_digit_pos(w2)));
     div(@concat_digit_nat(@succ_pos(p1),w1),@most_significant_digit_pos(w2)) =
           @div_nat(@concat_digit_nat(@succ_pos(p1),w1),Pos2Nat(@most_significant_digit_pos(w2)));
     div(@concat_digit_nat(p1,w1),@concat_digit_pos(p2,w2)) =
           @div_nat(@concat_digit_nat(p1,w1),Pos2Nat(@concat_digit_pos(p2,w2)));
     div(@concat_digit_nat(p1,w1),@succ_pos(p2)) = @div_nat(@concat_digit_nat(p1,w1),Pos2Nat(@succ_pos(p2)));
     div(@succ_nat(n),p) = @div_nat(@succ_nat(n),Pos2Nat(p));
% mod is split on its arguments, so that a single word modulo a single-digit Pos is one code function.
     mod(@most_significant_digit_nat(w1),@most_significant_digit_pos(w2)) = @most_significant_digit_nat(@mod_pos_word(w1,w2));
     mod(@most_significant_digit_nat(w1),@concat_digit_pos(p2,w2)) = @most_significant_digit_nat(w1);
     mod(@most_significant_digit_nat(w1),@succ_pos(p)) = @mod_nat(@most_significant_digit_nat(w1),Pos2Nat(@succ_pos(p)));
     mod(@concat_digit_nat(@most_significant_digit_pos(w3),w1),@most_significant_digit_pos(w2)) =
           @most_significant_digit_nat(@mod_pos_doubleword(w3,w1,w2));
     mod(@concat_digit_nat(@concat_digit_pos(p1,w3),w1),@most_significant_digit_pos(w2)) =
           @mod_nat(@concat_digit_nat(@concat_digit_pos(p1,w3),w1),Pos2Nat(@most_significant_digit_pos(w2)));
     mod(@concat_digit_nat(@succ_pos(p1),w1),@most_significant_digit_pos(w2)) =
           @mod_nat(@concat_digit_nat(@succ_pos(p1),w1),Pos2Nat(@most_significant_digit_pos(w2)));
     mod(@concat_digit_nat(p1,w1),@concat_digit_pos(p2,w2)) =
           @mod_nat(@concat_digit_nat(p1,w1),Pos2Nat(@concat_digit_pos(p2,w2)));
     mod(@concat_digit_nat(p1,w1),@succ_pos(p2)) = @mod_nat(@concat_digit_nat(p1,w1),Pos2Nat(@succ_pos(p2)));
     mod(@succ_nat(n),p) = @mod_nat(@succ_nat(n),Pos2Nat(p));
     @div_nat(@most_significant_digit_nat(w1),@most_significant_digit_nat(w2)) =
           @most_significant_digit_nat(@div_word(w1,w2));
     @div_nat(@most_significant_digit_nat(w1),@concat_digit_nat(p2,w2)) = @most_significant_digit_nat(@zero_word);
     @div_nat(@concat_digit_nat(p1,w1),@most_significant_digit_nat(w2)) =
           @first(@divmod_word(@concat_digit_nat(p1,w1),w2));
% If p1 < m for x = p1*N+w1, the quotient x div m is a single word, which @div_bold computes directly.
     @div_nat(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w2)) =
           if(<(Pos2Nat(p1),@concat_digit_nat(p2,w2)),
              @most_significant_digit_nat(@div_bold(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w2))),
              @first(@divmod_aux(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w2))));
     @mod_nat(@most_significant_digit_nat(w1),@most_significant_digit_nat(w2)) =
           @most_significant_digit_nat(@mod_word(w1,w2));
     @mod_nat(@most_significant_digit_nat(w1),@concat_digit_nat(p2,w2)) = @most_significant_digit_nat(w1);
     @mod_nat(@concat_digit_nat(p1,w1),@most_significant_digit_nat(w2)) =
           if(@equals_zero_word(w2),
              @concat_digit_nat(p1,w1),
              @most_significant_digit_nat(@mod_nat_word(@concat_digit_nat(p1,w1),w2)));
     @mod_nat(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w2)) =
           if(<(Pos2Nat(p1),@concat_digit_nat(p2,w2)),
              @monus(@concat_digit_nat(p1,w1),
                     *(@concat_digit_nat(p2,w2),
                       @most_significant_digit_nat(@div_bold(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w2))))),
              @last(@divmod_aux(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w2))));
     @mod_nat_word(@most_significant_digit_nat(w1),w2) = @mod_word(w1,w2);
     @mod_nat_word(@concat_digit_nat(p,w1),w2) = @mod_doubleword(@mod_nat_word(Pos2Nat(p),w2),w1,w2);

% Division by a one-word divisor, digit by digit with @div_doubleword and @mod_doubleword.
     @divmod_word(@most_significant_digit_nat(w1),w2) = @nnPair(@most_significant_digit_nat(@div_word(w1,w2)),
                                                               @most_significant_digit_nat(@mod_word(w1,w2)));
     @divmod_word(@concat_digit_nat(p,w1),w2) = @divmod_word_whr(w1,w2,@divmod_word(Pos2Nat(p),w2));
     @divmod_word_whr(w1,w2,pr) = @nnPair(if(@equals_zero(@first(pr)),
                                             @most_significant_digit_nat(@div_doubleword(@msd(@last(pr)),w1,w2)),
                                             @concat_digit_nat(Nat2Pos(@first(pr)),
                                                              @div_doubleword(@msd(@last(pr)),w1,w2))),
                                          @most_significant_digit_nat(@mod_doubleword(@msd(@last(pr)),w1,w2)));

% Division by a divisor of two or more words.
     @divmod_aux(@most_significant_digit_nat(w1),@concat_digit_nat(p2,w2)) =
           @nnPair(@most_significant_digit_nat(@zero_word),@most_significant_digit_nat(w1));
     @divmod_aux(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w2)) =
           @divmod_aux_whr1(@concat_digit_nat(p2,w2),@divmod_aux(Pos2Nat(p1),@concat_digit_nat(p2,w2)),w1);
     @divmod_aux_whr1(m,pr,w1) = @divmod_aux_whr2(m,
                                                  @first(pr),
                                                  if(@equals_zero(@last(pr)),
                                                     @most_significant_digit_nat(w1),
                                                     @concat_digit_nat(Nat2Pos(@last(pr)),w1)));
     @divmod_aux_whr2(m,n,n1) = @divmod_aux_whr3(m,n,n1,@div_bold(n1,m));
     @divmod_aux_whr3(m,n,n1,w1) =
           @nnPair(if(@equals_zero(n),@most_significant_digit_nat(w1),@concat_digit_nat(Nat2Pos(n),w1)),
                   @monus(n1,*(m,@most_significant_digit_nat(w1))));

% @div_bold(x,m) is one word of x div m, for x < m*2^n and a divisor m of two or more words.
     @div_bold(@most_significant_digit_nat(w1),@concat_digit_nat(p2,w3)) = @zero_word;
     @div_bold(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w3)) =
           @div_bold_whr1(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w3),Pos2Nat(p2));
     @div_bold_whr1(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w3),@most_significant_digit_nat(w2)) =
           @div_bold_whr2(Pos2Nat(p1),w1,w2,w3);
     @div_bold_whr1(@concat_digit_nat(p1,w1),@concat_digit_nat(p2,w3),@concat_digit_nat(p,w2)) =
           if(<=(@concat_digit_nat(p2,@zero_word),Pos2Nat(p1)),
              @max_word,
              @div_bold_whr3(@concat_digit_nat(p1,w1),
                             @concat_digit_nat(p2,w3),
                             @div_bold(Pos2Nat(p1),@concat_digit_nat(p,w2))));
     @div_bold_whr2(@most_significant_digit_nat(overflow),w1,w2,w3) = @div_double_doubleword(overflow,w1,w2,w3);
     @div_bold_whr2(@concat_digit_nat(p,overflow),w1,w2,w3) =
           @div_triple_doubleword(@msd(Pos2Nat(p)),overflow,w1,w2,w3);
     @div_bold_whr3(n,m,overflow) =
           if(<(n,*(@most_significant_digit_nat(overflow),m)),@pred_word(overflow),overflow);

% Square root; the code functions cover numbers of up to four words.
     sqrt(@most_significant_digit_nat(w1)) = @most_significant_digit_nat(@sqrt_word(w1));
% A two-word Nat with a single-digit high part w1+1 has a single-word root, unless w1 = max: then the root is N.
     sqrt(@concat_digit_nat(@most_significant_digit_pos(w1),w2)) =
           if(@equals_max_word(w1),
              @concat_digit_nat(@most_significant_digit_pos(@zero_word),@zero_word),
              @most_significant_digit_nat(@sqrt_pos_doubleword(w1,w2)));
     sqrt(@concat_digit_nat(@concat_digit_pos(p,w1),w2)) =
           @sqrt_whr1(@concat_digit_nat(@concat_digit_pos(p,w1),w2),Pos2Nat(@concat_digit_pos(p,w1)),w2);
     sqrt(@concat_digit_nat(@succ_pos(p),w2)) = @sqrt_whr1(@concat_digit_nat(@succ_pos(p),w2),Pos2Nat(@succ_pos(p)),w2);
     @sqrt_whr1(n,@most_significant_digit_nat(w1),w2) = @most_significant_digit_nat(@sqrt_doubleword(w1,w2));
     @sqrt_whr1(n,@concat_digit_nat(p,w2),w3) = @sqrt_whr2(n,Pos2Nat(p),w2,w3);
     @sqrt_whr2(n,@most_significant_digit_nat(w1),w2,w3) =
           if(@equals_zero_word(@sqrt_tripleword_overflow(w1,w2,w3)),
              @most_significant_digit_nat(@sqrt_tripleword(w1,w2,w3)),
              @concat_digit_nat(@most_significant_digit_pos(@pred_word(@sqrt_tripleword_overflow(w1,w2,w3))),
                               @sqrt_tripleword(w1,w2,w3)));
     @sqrt_whr2(n,@concat_digit_nat(p,w1),w2,w3) = @sqrt_whr3(n,Pos2Nat(p),w1,w2,w3);
     @sqrt_whr3(n,@most_significant_digit_nat(w4),w1,w2,w3) =
           if(@equals_zero_word(@sqrt_quadrupleword_overflow(w4,w1,w2,w3)),
              @most_significant_digit_nat(@sqrt_quadrupleword(w4,w1,w2,w3)),
              @concat_digit_nat(@most_significant_digit_pos(@pred_word(@sqrt_quadrupleword_overflow(w4,w1,w2,w3))),
                               @sqrt_quadrupleword(w4,w1,w2,w3)));
     @sqrt_whr3(n,@concat_digit_nat(p,w4),w1,w2,w3) = @first(@sqrt_pair(n));

% @sqrt_pair(x) = (sqrt(x), x - sqrt(x)^2).
     @sqrt_pair(@most_significant_digit_nat(w1)) =
           @nnPair(@most_significant_digit_nat(@sqrt_word(w1)),
                   @most_significant_digit_nat(@minus_word(w1,@times_word(@sqrt_word(w1),@sqrt_word(w1)))));
     @sqrt_pair(@concat_digit_nat(p,w2)) = @sqrt_pair_whr1(@concat_digit_nat(p,w2),Pos2Nat(p),w2);
     @sqrt_pair_whr1(n,@most_significant_digit_nat(w1),w2) =
           @sqrt_pair_whr2(n,@most_significant_digit_nat(@sqrt_doubleword(w1,w2)));
     @sqrt_pair_whr1(n,@concat_digit_nat(p,w1),w2) =
           if(<(Pos2Nat(p),@concat_digit_nat(@most_significant_digit_pos(@max_word),@zero_word)),
              @sqrt_pair_whr2(n,sqrt(n)),
              @sqrt_pair_whr3(w1,w2,@sqrt_pair(Pos2Nat(p))));
     @sqrt_pair_whr2(n,n1) = @nnPair(n1,@monus(n,*(n1,n1)));
     @sqrt_pair_whr3(w1,w2,pr) = @sqrt_pair_whr4(if(@equals_zero(@first(pr)),
                                                    @most_significant_digit_nat(@zero_word),
                                                    @concat_digit_nat(Nat2Pos(@first(pr)),@zero_word)),
                                                 if(@equals_zero(if(@equals_zero(@last(pr)),
                                                                    @most_significant_digit_nat(w1),
                                                                    @concat_digit_nat(Nat2Pos(@last(pr)),w1))),
                                                    @most_significant_digit_nat(w2),
                                                    @concat_digit_nat(Nat2Pos(if(@equals_zero(@last(pr)),
                                                                                @most_significant_digit_nat(w1),
                                                                                @concat_digit_nat(Nat2Pos(@last(pr)),
                                                                                                 w1))),
                                                                     w2)));
     @sqrt_pair_whr4(n,n1) = @sqrt_pair_whr5(n,n1,@div_nat(n1,+(n,n)));
     @sqrt_pair_whr5(n,n1,m) = @sqrt_pair_whr6(n,n1,if(<(n1,*(+(+(n,n),m),m)),@natpred(m),m));
     @sqrt_pair_whr6(n,n1,m) = @nnPair(+(n,m),@monus(n1,*(+(+(n,n),m),m)));

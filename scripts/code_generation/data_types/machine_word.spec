% Author(s): Jan Friso Groote
% Copyright: see the accompanying file COPYING or copy at
% https://github.com/mCRL2org/mCRL2/blob/master/COPYING
%
% Distributed under the Boost Software License, Version 1.0.
% (See accompanying file LICENSE_1_0.txt or copy at
% http://www.boost.org/LICENSE_1_0.txt)
%
% Declaration of the sort @Word, that contains machine words. The operations
% on machine words are defined using explicit C++ code. 

#include bool.spec

sort @word <"machine_word">;
cons @zero_word <"zero_word">: @word                                                                                                                   internal defined_by_code;
     @succ_word <"succ_word">: @word <"arg">-> @word                                                                                                   internal defined_by_code;

%% Core functions that are used by other datatypes.
map  @one_word <"one_word">: @word                                                                                                                     internal defined_by_code;
     @two_word <"two_word">: @word                                                                                                                     internal defined_by_code;
     @three_word <"three_word">: @word                                                                                                                 internal defined_by_code;
     @four_word <"four_word">: @word                                                                                                                   internal defined_by_code;
     @max_word <"max_word">: @word                                                                                                                     internal defined_by_code;

     @equals_zero_word <"equals_zero_word">: @word <"arg"> -> Bool                                                                                     internal defined_by_code;
     @not_equals_zero_word <"not_equals_zero_word">: @word <"arg"> -> Bool                                                                             internal defined_by_code;
     @equals_one_word <"equals_one_word">: @word <"arg"> -> Bool                                                                                       internal defined_by_code;
     @equals_max_word <"equals_max_word">: @word <"arg"> -> Bool                                                                                       internal defined_by_code;

     @add_word <"add_word">: @word <"left"> # @word <"right"> -> @word                                                                                 internal defined_by_code; 
     @add_with_carry_word <"add_with_carry_word">: @word <"left"> # @word <"right"> -> @word                                                           internal defined_by_code; 
     @add_overflow_word <"add_overflow_word">: @word <"left"> # @word <"right"> -> Bool                                                                internal defined_by_code; 
     @add_with_carry_overflow_word <"add_with_carry_overflow_word">: @word <"left"> # @word <"right"> -> Bool                                          internal defined_by_code; 
     @times_word <"times_word">: @word <"left"> # @word <"right"> -> @word                                                                             internal defined_by_code; 
     @times_with_carry_word <"times_with_carry_word">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> -> @word                                       internal defined_by_code; 
     @times_overflow_word <"times_overflow_word">: @word <"left"> # @word <"right"> -> @word                                                           internal defined_by_code; 
     @times_with_carry_overflow_word <"times_with_carry_overflow_word">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> -> @word                     internal defined_by_code; 
%% One step of multiplication of Pos in bijective base 2^n. With N = 2^n:
%% @times_bij_word(w,v,c) = ((w+1)*v+c-1) mod N, @times_bij_overflow_word(w,v,c) = ((w+1)*v+c-1) div N.
%% They are only called with v >= 1, where (w+1)*v+c-1 lies in [0, N*N-2].
     @times_bij_word <"times_bij_word">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> -> @word                                                     internal defined_by_code;
     @times_bij_overflow_word <"times_bij_overflow_word">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> -> @word                                   internal defined_by_code;
     @minus_word <"minus_word">: @word <"left"> # @word <"right"> -> @word                                                                             internal defined_by_code; 
     @monus_word <"monus_word">: @word <"left"> # @word <"right"> -> @word                                                                             internal defined_by_code; 
     @div_word <"div_word">: @word <"left"> # @word <"right"> -> @word                                                                                 internal defined_by_code; 
     @mod_word <"mod_word">: @word <"left"> # @word <"right"> -> @word                                                                                 internal defined_by_code;
%% @mod_pos_word(w1,w2) = w1 mod (w2+1); for w2 = max the divisor is N and the result is w1.
     @mod_pos_word <"mod_pos_word">: @word <"left"> # @word <"right"> -> @word                                                                                 internal defined_by_code;
%% @div_pos_word(w1,w2) = w1 div (w2+1); for w2 = max the divisor is N and the result is 0.
     @div_pos_word <"div_pos_word">: @word <"left"> # @word <"right"> -> @word                                                                                 internal defined_by_code;
%% @times_digits_word(w1,w2) and @times_digits_overflow_word(w1,w2) are the low and high word of (w1+1)*(w2+1)-1.
     @times_digits_word <"times_digits_word">: @word <"left"> # @word <"right"> -> @word                                                                       internal defined_by_code;
     @times_digits_overflow_word <"times_digits_overflow_word">: @word <"left"> # @word <"right"> -> @word                                                     internal defined_by_code;
%% The arguments v and w2 stand for the digits v+1 and w2+1, the value of v and w for (v+1)*N+w, with N = 2^n.
%% @mod_pos_doubleword(v,w,w2) = ((v+1)*N+w) mod (w2+1); @div_pos_doubleword and @div_pos_doubleword_overflow give the
%% low word and the high word minus 1 of ((v+1)*N+w) div (w2+1); @sqrt_pos_doubleword(v,w) is the root of (v+1)*N+w for v < max.
     @mod_pos_doubleword <"mod_pos_doubleword">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> -> @word                                           internal defined_by_code;
     @div_pos_doubleword <"div_pos_doubleword">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> -> @word                                           internal defined_by_code;
     @div_pos_doubleword_overflow <"div_pos_doubleword_overflow">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> -> @word                         internal defined_by_code;
     @sqrt_pos_doubleword <"sqrt_pos_doubleword">: @word <"left"> # @word <"right"> -> @word                                                         internal defined_by_code;
     @sqrt_word <"sqrt_word">: @word <"arg"> -> @word                                                                                                internal defined_by_code;                            
     @div_doubleword <"div_doubleword">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> -> @word                                                     internal defined_by_code;       
     @div_double_doubleword <"div_double_doubleword">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> # @word <"arg4"> -> @word                      internal defined_by_code; 
     @div_triple_doubleword <"div_triple_doubleword">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> # @word <"arg4"> # @word <"arg5"> -> @word     internal defined_by_code; 
     @mod_doubleword <"mod_doubleword">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> -> @word                                                     internal defined_by_code;       
     @sqrt_doubleword <"sqrt_doubleword">: @word <"arg1"> # @word <"arg2"> -> @word                                                                    internal defined_by_code; 
     @sqrt_tripleword <"sqrt_tripleword">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> -> @word                                                   internal defined_by_code;      
     @sqrt_tripleword_overflow <"sqrt_tripleword_overflow">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> -> @word                                 internal defined_by_code;   
     @sqrt_quadrupleword <"sqrt_quadrupleword">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> # @word <"arg4"> -> @word                            internal defined_by_code;  
     @sqrt_quadrupleword_overflow <"sqrt_quadrupleword_overflow">: @word <"arg1"> # @word <"arg2"> # @word <"arg3"> # @word <"arg4"> -> @word          internal defined_by_code;  
     @pred_word <"pred_word">: @word <"arg"> ->@word                                                                                                   internal defined_by_code;   
     @equal <"equal_word">: @word <"left"> # @word <"right"> -> Bool                                                                                   internal defined_by_code;
     @not_equal <"not_equal_word">: @word <"left"> # @word <"right"> -> Bool                                                                           internal defined_by_code;
     @less <"less_word">: @word <"left"> # @word <"right"> -> Bool                                                                                     internal defined_by_code;
     @less_equal <"less_equal_word">: @word <"left"> # @word <"right"> -> Bool                                                                         internal defined_by_code;
     @greater <"greater_word">: @word <"left"> # @word <"right"> -> Bool                                                                               internal defined_by_code;
     @greater_equal <"greater_equal_word">: @word <"left"> # @word <"right"> -> Bool                                                                   internal defined_by_code;

     @rightmost_bit <"rightmost_bit">: @word <"arg"> -> Bool                                                                                           internal defined_by_code;
     @shift_right <"shift_right">: Bool <"arg1"> # @word <"arg2"> -> @word                                                                             internal defined_by_code;

var  w1:@word;
     w2:@word;
eqn  ==(w1, w2) = @equal(w1, w2);
     <(w1, w2) = @less(w1, w2);
     <=(w1, w2) = @less_equal(w1, w2);

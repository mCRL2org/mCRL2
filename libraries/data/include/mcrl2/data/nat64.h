// Author(s): Jeroen Keiren
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file mcrl2/data/nat.h
/// \brief The standard sort nat.
///
/// This file was generated from the data sort specification
/// mcrl2/data/build/nat.spec.

#ifndef MCRL2_DATA_NAT64_H
#define MCRL2_DATA_NAT64_H

#include "functional"    // std::function
#include "mcrl2/utilities/exception.h"
#include "mcrl2/data/basic_sort.h"
#include "mcrl2/data/function_sort.h"
#include "mcrl2/data/function_symbol.h"
#include "mcrl2/data/application.h"
#include "mcrl2/data/data_equation.h"
#include "mcrl2/data/standard.h"
#include "mcrl2/data/machine_word.h"
#include "mcrl2/data/bool.h"
#include "mcrl2/data/pos64.h"

/// \brief Namespace for system defined sort nat.
namespace mcrl2::data::sort_nat
{

      inline
      const core::identifier_string& nat_name()
      {
        static core::identifier_string nat_name = core::identifier_string("Nat");
        return nat_name;
      }

      /// \brief Constructor for sort expression Nat.
      /// \return Sort expression Nat.
      inline
      const basic_sort& nat()
      {
        static basic_sort nat = basic_sort(nat_name());
        return nat;
      }

      /// \brief Recogniser for sort expression Nat
      /// \param e A sort expression
      /// \return true iff e == nat()
      inline
      bool is_nat(const sort_expression& e)
      {
        if (is_basic_sort(e))
        {
          return basic_sort(e) == nat();
        }
        return false;
      }

      inline
      const core::identifier_string& natnatpair_name()
      {
        static core::identifier_string natnatpair_name = core::identifier_string("@NatNatPair");
        return natnatpair_name;
      }

      /// \brief Constructor for sort expression \@NatNatPair.
      /// \return Sort expression \@NatNatPair.
      inline
      const basic_sort& natnatpair()
      {
        static basic_sort natnatpair = basic_sort(natnatpair_name());
        return natnatpair;
      }

      /// \brief Recogniser for sort expression \@NatNatPair
      /// \param e A sort expression
      /// \return true iff e == natnatpair()
      inline
      bool is_natnatpair(const sort_expression& e)
      {
        if (is_basic_sort(e))
        {
          return basic_sort(e) == natnatpair();
        }
        return false;
      }


      /// \brief Generate identifier \@c0.
      /// \return Identifier \@c0.
      inline
      const core::identifier_string& c0_name()
      {
        static core::identifier_string c0_name = core::identifier_string("@c0");
        return c0_name;
      }

      /// \brief Constructor for function symbol \@c0.
      
      /// \return Function symbol c0.
      inline
      const function_symbol& c0()
      {
        static function_symbol c0(c0_name(), nat());
        return c0;
      }

      /// \brief Recogniser for function \@c0.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@c0.
      inline
      bool is_c0_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == c0();
        }
        return false;
      }

      /// \brief Generate identifier \@succ_nat.
      /// \return Identifier \@succ_nat.
      inline
      const core::identifier_string& succ_nat_name()
      {
        static core::identifier_string succ_nat_name = core::identifier_string("@succ_nat");
        return succ_nat_name;
      }

      /// \brief Constructor for function symbol \@succ_nat.
      
      /// \return Function symbol succ_nat.
      inline
      const function_symbol& succ_nat()
      {
        static function_symbol succ_nat(succ_nat_name(), make_function_sort_(nat(), nat()));
        return succ_nat;
      }

      /// \brief Recogniser for function \@succ_nat.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@succ_nat.
      inline
      bool is_succ_nat_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == succ_nat();
        }
        return false;
      }

      /// \brief Application of function symbol \@succ_nat.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of \@succ_nat to a number of arguments.
      inline
      application succ_nat(const data_expression& arg0)
      {
        return sort_nat::succ_nat()(arg0);
      }

      /// \brief Make an application of function symbol \@succ_nat.
      /// \param[out] result The data expression where the \@succ_nat expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_succ_nat(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::succ_nat(),arg0);
      }

      /// \brief Recogniser for application of \@succ_nat.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol succ_nat to a
      ///     number of arguments.
      inline
      bool is_succ_nat_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_succ_nat_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@nnPair.
      /// \return Identifier \@nnPair.
      inline
      const core::identifier_string& nnpair_name()
      {
        static core::identifier_string nnpair_name = core::identifier_string("@nnPair");
        return nnpair_name;
      }

      /// \brief Constructor for function symbol \@nnPair.
      
      /// \return Function symbol nnpair.
      inline
      const function_symbol& nnpair()
      {
        static function_symbol nnpair(nnpair_name(), make_function_sort_(nat(), nat(), natnatpair()));
        return nnpair;
      }

      /// \brief Recogniser for function \@nnPair.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@nnPair.
      inline
      bool is_nnpair_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == nnpair();
        }
        return false;
      }

      /// \brief Application of function symbol \@nnPair.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@nnPair to a number of arguments.
      inline
      application nnpair(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::nnpair()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@nnPair.
      /// \param[out] result The data expression where the \@nnPair expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_nnpair(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::nnpair(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@nnPair.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol nnpair to a
      ///     number of arguments.
      inline
      bool is_nnpair_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_nnpair_function_symbol(atermpp::down_cast<application>(e).head());
      }
      /// \brief Give all system defined constructors for nat.
      /// \return All system defined constructors for nat.
      inline
      function_symbol_vector nat_generate_constructors_code()
      {
        function_symbol_vector result;
        result.push_back(sort_nat::c0());
        result.push_back(sort_nat::succ_nat());
        result.push_back(sort_nat::nnpair());

        return result;
      }
      /// \brief Give all defined constructors which can be used in mCRL2 specs for nat.
      /// \return All system defined constructors that can be used in an mCRL2 specification for nat.
      inline
      function_symbol_vector nat_mCRL2_usable_constructors()
      {
        function_symbol_vector result;
        result.push_back(sort_nat::c0());
        result.push_back(sort_nat::succ_nat());
        result.push_back(sort_nat::nnpair());

        return result;
      }
      // The typedef is the sort that maps a function symbol to an function that rewrites it as well as a string of a function that can be used to implement it
      using implementation_map = std::map<function_symbol,std::pair<std::function<void(data_expression&, const data_expression&)>, std::string> >;
      /// \brief Give all system defined constructors which have an implementation in C++ and not in rewrite rules for nat.
      /// \return All system defined constructors that are to be implemented in C++ for nat.
      inline
      implementation_map nat_cpp_implementable_constructors()
      {
        implementation_map result;
        return result;
      }

      /// \brief Generate identifier \@most_significant_digit_nat.
      /// \return Identifier \@most_significant_digit_nat.
      inline
      const core::identifier_string& most_significant_digit_nat_name()
      {
        static core::identifier_string most_significant_digit_nat_name = core::identifier_string("@most_significant_digit_nat");
        return most_significant_digit_nat_name;
      }

      /// \brief Constructor for function symbol \@most_significant_digit_nat.
      
      /// \return Function symbol most_significant_digit_nat.
      inline
      const function_symbol& most_significant_digit_nat()
      {
        static function_symbol most_significant_digit_nat(most_significant_digit_nat_name(), make_function_sort_(sort_machine_word::machine_word(), nat()));
        return most_significant_digit_nat;
      }

      /// \brief Recogniser for function \@most_significant_digit_nat.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@most_significant_digit_nat.
      inline
      bool is_most_significant_digit_nat_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == most_significant_digit_nat();
        }
        return false;
      }

      /// \brief Application of function symbol \@most_significant_digit_nat.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of \@most_significant_digit_nat to a number of arguments.
      inline
      application most_significant_digit_nat(const data_expression& arg0)
      {
        return sort_nat::most_significant_digit_nat()(arg0);
      }

      /// \brief Make an application of function symbol \@most_significant_digit_nat.
      /// \param[out] result The data expression where the \@most_significant_digit_nat expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_most_significant_digit_nat(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::most_significant_digit_nat(),arg0);
      }

      /// \brief Recogniser for application of \@most_significant_digit_nat.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol most_significant_digit_nat to a
      ///     number of arguments.
      inline
      bool is_most_significant_digit_nat_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_most_significant_digit_nat_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@concat_digit_nat.
      /// \return Identifier \@concat_digit_nat.
      inline
      const core::identifier_string& concat_digit_nat_name()
      {
        static core::identifier_string concat_digit_nat_name = core::identifier_string("@concat_digit_nat");
        return concat_digit_nat_name;
      }

      /// \brief Constructor for function symbol \@concat_digit_nat.
      
      /// \return Function symbol concat_digit_nat.
      inline
      const function_symbol& concat_digit_nat()
      {
        static function_symbol concat_digit_nat(concat_digit_nat_name(), make_function_sort_(sort_pos::pos(), sort_machine_word::machine_word(), nat()));
        return concat_digit_nat;
      }

      /// \brief Recogniser for function \@concat_digit_nat.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@concat_digit_nat.
      inline
      bool is_concat_digit_nat_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == concat_digit_nat();
        }
        return false;
      }

      /// \brief Application of function symbol \@concat_digit_nat.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@concat_digit_nat to a number of arguments.
      inline
      application concat_digit_nat(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::concat_digit_nat()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@concat_digit_nat.
      /// \param[out] result The data expression where the \@concat_digit_nat expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_concat_digit_nat(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::concat_digit_nat(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@concat_digit_nat.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol concat_digit_nat to a
      ///     number of arguments.
      inline
      bool is_concat_digit_nat_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_concat_digit_nat_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@equals_zero.
      /// \return Identifier \@equals_zero.
      inline
      const core::identifier_string& equals_zero_name()
      {
        static core::identifier_string equals_zero_name = core::identifier_string("@equals_zero");
        return equals_zero_name;
      }

      /// \brief Constructor for function symbol \@equals_zero.
      
      /// \return Function symbol equals_zero.
      inline
      const function_symbol& equals_zero()
      {
        static function_symbol equals_zero(equals_zero_name(), make_function_sort_(nat(), sort_bool::bool_()));
        return equals_zero;
      }

      /// \brief Recogniser for function \@equals_zero.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@equals_zero.
      inline
      bool is_equals_zero_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == equals_zero();
        }
        return false;
      }

      /// \brief Application of function symbol \@equals_zero.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of \@equals_zero to a number of arguments.
      inline
      application equals_zero(const data_expression& arg0)
      {
        return sort_nat::equals_zero()(arg0);
      }

      /// \brief Make an application of function symbol \@equals_zero.
      /// \param[out] result The data expression where the \@equals_zero expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_equals_zero(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::equals_zero(),arg0);
      }

      /// \brief Recogniser for application of \@equals_zero.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol equals_zero to a
      ///     number of arguments.
      inline
      bool is_equals_zero_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_equals_zero_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@not_equals_zero.
      /// \return Identifier \@not_equals_zero.
      inline
      const core::identifier_string& not_equals_zero_name()
      {
        static core::identifier_string not_equals_zero_name = core::identifier_string("@not_equals_zero");
        return not_equals_zero_name;
      }

      /// \brief Constructor for function symbol \@not_equals_zero.
      
      /// \return Function symbol not_equals_zero.
      inline
      const function_symbol& not_equals_zero()
      {
        static function_symbol not_equals_zero(not_equals_zero_name(), make_function_sort_(nat(), sort_bool::bool_()));
        return not_equals_zero;
      }

      /// \brief Recogniser for function \@not_equals_zero.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@not_equals_zero.
      inline
      bool is_not_equals_zero_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == not_equals_zero();
        }
        return false;
      }

      /// \brief Application of function symbol \@not_equals_zero.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of \@not_equals_zero to a number of arguments.
      inline
      application not_equals_zero(const data_expression& arg0)
      {
        return sort_nat::not_equals_zero()(arg0);
      }

      /// \brief Make an application of function symbol \@not_equals_zero.
      /// \param[out] result The data expression where the \@not_equals_zero expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_not_equals_zero(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::not_equals_zero(),arg0);
      }

      /// \brief Recogniser for application of \@not_equals_zero.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol not_equals_zero to a
      ///     number of arguments.
      inline
      bool is_not_equals_zero_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_not_equals_zero_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@equals_one.
      /// \return Identifier \@equals_one.
      inline
      const core::identifier_string& equals_one_name()
      {
        static core::identifier_string equals_one_name = core::identifier_string("@equals_one");
        return equals_one_name;
      }

      // This function is not intended for public use and therefore not documented in Doxygen.
      inline
      function_symbol equals_one(const sort_expression& s0)
      {
        sort_expression target_sort(sort_bool::bool_());
        function_symbol equals_one(equals_one_name(), make_function_sort_(s0, target_sort));
        return equals_one;
      }

      /// \brief Recogniser for function \@equals_one.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@equals_one.
      inline
      bool is_equals_one_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          const function_symbol& f = atermpp::down_cast<function_symbol>(e);
          return f.name() == equals_one_name() && atermpp::down_cast<function_sort>(f.sort()).domain().size() == 1 && (f == equals_one(nat()) || f == equals_one(sort_pos::pos()));
        }
        return false;
      }

      /// \brief Application of function symbol \@equals_one.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of \@equals_one to a number of arguments.
      inline
      application equals_one(const data_expression& arg0)
      {
        return sort_nat::equals_one(arg0.sort())(arg0);
      }

      /// \brief Make an application of function symbol \@equals_one.
      /// \param[out] result The data expression where the \@equals_one expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_equals_one(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::equals_one(arg0.sort()),arg0);
      }

      /// \brief Recogniser for application of \@equals_one.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol equals_one to a
      ///     number of arguments.
      inline
      bool is_equals_one_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_equals_one_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier Pos2Nat.
      /// \return Identifier Pos2Nat.
      inline
      const core::identifier_string& pos2nat_name()
      {
        static core::identifier_string pos2nat_name = core::identifier_string("Pos2Nat");
        return pos2nat_name;
      }

      /// \brief Constructor for function symbol Pos2Nat.
      
      /// \return Function symbol pos2nat.
      inline
      const function_symbol& pos2nat()
      {
        static function_symbol pos2nat(pos2nat_name(), make_function_sort_(sort_pos::pos(), nat()));
        return pos2nat;
      }

      /// \brief Recogniser for function Pos2Nat.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching Pos2Nat.
      inline
      bool is_pos2nat_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == pos2nat();
        }
        return false;
      }

      /// \brief Application of function symbol Pos2Nat.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of Pos2Nat to a number of arguments.
      inline
      application pos2nat(const data_expression& arg0)
      {
        return sort_nat::pos2nat()(arg0);
      }

      /// \brief Make an application of function symbol Pos2Nat.
      /// \param[out] result The data expression where the Pos2Nat expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_pos2nat(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::pos2nat(),arg0);
      }

      /// \brief Recogniser for application of Pos2Nat.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol pos2nat to a
      ///     number of arguments.
      inline
      bool is_pos2nat_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_pos2nat_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier Nat2Pos.
      /// \return Identifier Nat2Pos.
      inline
      const core::identifier_string& nat2pos_name()
      {
        static core::identifier_string nat2pos_name = core::identifier_string("Nat2Pos");
        return nat2pos_name;
      }

      /// \brief Constructor for function symbol Nat2Pos.
      
      /// \return Function symbol nat2pos.
      inline
      const function_symbol& nat2pos()
      {
        static function_symbol nat2pos(nat2pos_name(), make_function_sort_(nat(), sort_pos::pos()));
        return nat2pos;
      }

      /// \brief Recogniser for function Nat2Pos.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching Nat2Pos.
      inline
      bool is_nat2pos_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == nat2pos();
        }
        return false;
      }

      /// \brief Application of function symbol Nat2Pos.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of Nat2Pos to a number of arguments.
      inline
      application nat2pos(const data_expression& arg0)
      {
        return sort_nat::nat2pos()(arg0);
      }

      /// \brief Make an application of function symbol Nat2Pos.
      /// \param[out] result The data expression where the Nat2Pos expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_nat2pos(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::nat2pos(),arg0);
      }

      /// \brief Recogniser for application of Nat2Pos.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol nat2pos to a
      ///     number of arguments.
      inline
      bool is_nat2pos_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_nat2pos_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier succ.
      /// \return Identifier succ.
      inline
      const core::identifier_string& succ_name()
      {
        static core::identifier_string succ_name = core::identifier_string("succ");
        return succ_name;
      }

      // This function is not intended for public use and therefore not documented in Doxygen.
      inline
      function_symbol succ(const sort_expression& s0)
      {
        sort_expression target_sort(sort_pos::pos());
        function_symbol succ(succ_name(), make_function_sort_(s0, target_sort));
        return succ;
      }

      /// \brief Recogniser for function succ.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching succ.
      inline
      bool is_succ_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          const function_symbol& f = atermpp::down_cast<function_symbol>(e);
          return f.name() == succ_name() && atermpp::down_cast<function_sort>(f.sort()).domain().size() == 1 && (f == succ(nat()) || f == succ(sort_pos::pos()));
        }
        return false;
      }

      /// \brief Application of function symbol succ.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of succ to a number of arguments.
      inline
      application succ(const data_expression& arg0)
      {
        return sort_nat::succ(arg0.sort())(arg0);
      }

      /// \brief Make an application of function symbol succ.
      /// \param[out] result The data expression where the succ expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_succ(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::succ(arg0.sort()),arg0);
      }

      /// \brief Recogniser for application of succ.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol succ to a
      ///     number of arguments.
      inline
      bool is_succ_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_succ_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier max.
      /// \return Identifier max.
      inline
      const core::identifier_string& maximum_name()
      {
        static core::identifier_string maximum_name = core::identifier_string("max");
        return maximum_name;
      }

      // This function is not intended for public use and therefore not documented in Doxygen.
      inline
      function_symbol maximum(const sort_expression& s0, const sort_expression& s1)
      {
        sort_expression target_sort;
        if (s0 == sort_pos::pos() && s1 == nat())
        {
          target_sort = sort_pos::pos();
        }
        else if (s0 == nat() && s1 == sort_pos::pos())
        {
          target_sort = sort_pos::pos();
        }
        else if (s0 == nat() && s1 == nat())
        {
          target_sort = nat();
        }
        else if (s0 == sort_pos::pos() && s1 == sort_pos::pos())
        {
          target_sort = sort_pos::pos();
        }
        else
        {
          throw mcrl2::runtime_error("Cannot compute target sort for maximum with domain sorts " + pp(s0) + ", " + pp(s1) + ". ");
        }

        function_symbol maximum(maximum_name(), make_function_sort_(s0, s1, target_sort));
        return maximum;
      }

      /// \brief Recogniser for function max.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching max.
      inline
      bool is_maximum_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          const function_symbol& f = atermpp::down_cast<function_symbol>(e);
          return f.name() == maximum_name() && atermpp::down_cast<function_sort>(f.sort()).domain().size() == 2 && (f == maximum(sort_pos::pos(), nat()) || f == maximum(nat(), sort_pos::pos()) || f == maximum(nat(), nat()) || f == maximum(sort_pos::pos(), sort_pos::pos()));
        }
        return false;
      }

      /// \brief Application of function symbol max.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of max to a number of arguments.
      inline
      application maximum(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::maximum(arg0.sort(), arg1.sort())(arg0, arg1);
      }

      /// \brief Make an application of function symbol max.
      /// \param[out] result The data expression where the max expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_maximum(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::maximum(arg0.sort(), arg1.sort()),arg0, arg1);
      }

      /// \brief Recogniser for application of max.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol maximum to a
      ///     number of arguments.
      inline
      bool is_maximum_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_maximum_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier min.
      /// \return Identifier min.
      inline
      const core::identifier_string& minimum_name()
      {
        static core::identifier_string minimum_name = core::identifier_string("min");
        return minimum_name;
      }

      // This function is not intended for public use and therefore not documented in Doxygen.
      inline
      function_symbol minimum(const sort_expression& s0, const sort_expression& s1)
      {
        sort_expression target_sort;
        if (s0 == nat() && s1 == nat())
        {
          target_sort = nat();
        }
        else if (s0 == sort_pos::pos() && s1 == sort_pos::pos())
        {
          target_sort = sort_pos::pos();
        }
        else
        {
          throw mcrl2::runtime_error("Cannot compute target sort for minimum with domain sorts " + pp(s0) + ", " + pp(s1) + ". ");
        }

        function_symbol minimum(minimum_name(), make_function_sort_(s0, s1, target_sort));
        return minimum;
      }

      /// \brief Recogniser for function min.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching min.
      inline
      bool is_minimum_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          const function_symbol& f = atermpp::down_cast<function_symbol>(e);
          return f.name() == minimum_name() && atermpp::down_cast<function_sort>(f.sort()).domain().size() == 2 && (f == minimum(nat(), nat()) || f == minimum(sort_pos::pos(), sort_pos::pos()));
        }
        return false;
      }

      /// \brief Application of function symbol min.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of min to a number of arguments.
      inline
      application minimum(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::minimum(arg0.sort(), arg1.sort())(arg0, arg1);
      }

      /// \brief Make an application of function symbol min.
      /// \param[out] result The data expression where the min expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_minimum(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::minimum(arg0.sort(), arg1.sort()),arg0, arg1);
      }

      /// \brief Recogniser for application of min.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol minimum to a
      ///     number of arguments.
      inline
      bool is_minimum_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_minimum_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier pred.
      /// \return Identifier pred.
      inline
      const core::identifier_string& pred_name()
      {
        static core::identifier_string pred_name = core::identifier_string("pred");
        return pred_name;
      }

      /// \brief Constructor for function symbol pred.
      
      /// \return Function symbol pred.
      inline
      const function_symbol& pred()
      {
        static function_symbol pred(pred_name(), make_function_sort_(sort_pos::pos(), nat()));
        return pred;
      }

      /// \brief Recogniser for function pred.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching pred.
      inline
      bool is_pred_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == pred();
        }
        return false;
      }

      /// \brief Application of function symbol pred.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of pred to a number of arguments.
      inline
      application pred(const data_expression& arg0)
      {
        return sort_nat::pred()(arg0);
      }

      /// \brief Make an application of function symbol pred.
      /// \param[out] result The data expression where the pred expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_pred(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::pred(),arg0);
      }

      /// \brief Recogniser for application of pred.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol pred to a
      ///     number of arguments.
      inline
      bool is_pred_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_pred_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier +.
      /// \return Identifier +.
      inline
      const core::identifier_string& plus_name()
      {
        static core::identifier_string plus_name = core::identifier_string("+");
        return plus_name;
      }

      // This function is not intended for public use and therefore not documented in Doxygen.
      inline
      function_symbol plus(const sort_expression& s0, const sort_expression& s1)
      {
        sort_expression target_sort;
        if (s0 == sort_pos::pos() && s1 == nat())
        {
          target_sort = sort_pos::pos();
        }
        else if (s0 == nat() && s1 == sort_pos::pos())
        {
          target_sort = sort_pos::pos();
        }
        else if (s0 == nat() && s1 == nat())
        {
          target_sort = nat();
        }
        else if (s0 == sort_pos::pos() && s1 == sort_pos::pos())
        {
          target_sort = sort_pos::pos();
        }
        else
        {
          throw mcrl2::runtime_error("Cannot compute target sort for plus with domain sorts " + pp(s0) + ", " + pp(s1) + ". ");
        }

        function_symbol plus(plus_name(), make_function_sort_(s0, s1, target_sort));
        return plus;
      }

      /// \brief Recogniser for function +.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching +.
      inline
      bool is_plus_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          const function_symbol& f = atermpp::down_cast<function_symbol>(e);
          return f.name() == plus_name() && atermpp::down_cast<function_sort>(f.sort()).domain().size() == 2 && (f == plus(sort_pos::pos(), nat()) || f == plus(nat(), sort_pos::pos()) || f == plus(nat(), nat()) || f == plus(sort_pos::pos(), sort_pos::pos()));
        }
        return false;
      }

      /// \brief Application of function symbol +.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of + to a number of arguments.
      inline
      application plus(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::plus(arg0.sort(), arg1.sort())(arg0, arg1);
      }

      /// \brief Make an application of function symbol +.
      /// \param[out] result The data expression where the + expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_plus(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::plus(arg0.sort(), arg1.sort()),arg0, arg1);
      }

      /// \brief Recogniser for application of +.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol plus to a
      ///     number of arguments.
      inline
      bool is_plus_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_plus_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@plus_nat.
      /// \return Identifier \@plus_nat.
      inline
      const core::identifier_string& auxiliary_plus_nat_name()
      {
        static core::identifier_string auxiliary_plus_nat_name = core::identifier_string("@plus_nat");
        return auxiliary_plus_nat_name;
      }

      /// \brief Constructor for function symbol \@plus_nat.
      
      /// \return Function symbol auxiliary_plus_nat.
      inline
      const function_symbol& auxiliary_plus_nat()
      {
        static function_symbol auxiliary_plus_nat(auxiliary_plus_nat_name(), make_function_sort_(nat(), nat(), nat()));
        return auxiliary_plus_nat;
      }

      /// \brief Recogniser for function \@plus_nat.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@plus_nat.
      inline
      bool is_auxiliary_plus_nat_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == auxiliary_plus_nat();
        }
        return false;
      }

      /// \brief Application of function symbol \@plus_nat.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@plus_nat to a number of arguments.
      inline
      application auxiliary_plus_nat(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::auxiliary_plus_nat()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@plus_nat.
      /// \param[out] result The data expression where the \@plus_nat expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_auxiliary_plus_nat(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::auxiliary_plus_nat(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@plus_nat.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol auxiliary_plus_nat to a
      ///     number of arguments.
      inline
      bool is_auxiliary_plus_nat_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_auxiliary_plus_nat_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier *.
      /// \return Identifier *.
      inline
      const core::identifier_string& times_name()
      {
        static core::identifier_string times_name = core::identifier_string("*");
        return times_name;
      }

      // This function is not intended for public use and therefore not documented in Doxygen.
      inline
      function_symbol times(const sort_expression& s0, const sort_expression& s1)
      {
        sort_expression target_sort;
        if (s0 == nat() && s1 == nat())
        {
          target_sort = nat();
        }
        else if (s0 == sort_pos::pos() && s1 == sort_pos::pos())
        {
          target_sort = sort_pos::pos();
        }
        else
        {
          throw mcrl2::runtime_error("Cannot compute target sort for times with domain sorts " + pp(s0) + ", " + pp(s1) + ". ");
        }

        function_symbol times(times_name(), make_function_sort_(s0, s1, target_sort));
        return times;
      }

      /// \brief Recogniser for function *.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching *.
      inline
      bool is_times_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          const function_symbol& f = atermpp::down_cast<function_symbol>(e);
          return f.name() == times_name() && atermpp::down_cast<function_sort>(f.sort()).domain().size() == 2 && (f == times(nat(), nat()) || f == times(sort_pos::pos(), sort_pos::pos()));
        }
        return false;
      }

      /// \brief Application of function symbol *.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of * to a number of arguments.
      inline
      application times(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::times(arg0.sort(), arg1.sort())(arg0, arg1);
      }

      /// \brief Make an application of function symbol *.
      /// \param[out] result The data expression where the * expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_times(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::times(arg0.sort(), arg1.sort()),arg0, arg1);
      }

      /// \brief Recogniser for application of *.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol times to a
      ///     number of arguments.
      inline
      bool is_times_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_times_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@natpred.
      /// \return Identifier \@natpred.
      inline
      const core::identifier_string& natpred_name()
      {
        static core::identifier_string natpred_name = core::identifier_string("@natpred");
        return natpred_name;
      }

      /// \brief Constructor for function symbol \@natpred.
      
      /// \return Function symbol natpred.
      inline
      const function_symbol& natpred()
      {
        static function_symbol natpred(natpred_name(), make_function_sort_(nat(), nat()));
        return natpred;
      }

      /// \brief Recogniser for function \@natpred.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@natpred.
      inline
      bool is_natpred_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == natpred();
        }
        return false;
      }

      /// \brief Application of function symbol \@natpred.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of \@natpred to a number of arguments.
      inline
      application natpred(const data_expression& arg0)
      {
        return sort_nat::natpred()(arg0);
      }

      /// \brief Make an application of function symbol \@natpred.
      /// \param[out] result The data expression where the \@natpred expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_natpred(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::natpred(),arg0);
      }

      /// \brief Recogniser for application of \@natpred.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol natpred to a
      ///     number of arguments.
      inline
      bool is_natpred_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_natpred_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@monus.
      /// \return Identifier \@monus.
      inline
      const core::identifier_string& monus_name()
      {
        static core::identifier_string monus_name = core::identifier_string("@monus");
        return monus_name;
      }

      /// \brief Constructor for function symbol \@monus.
      
      /// \return Function symbol monus.
      inline
      const function_symbol& monus()
      {
        static function_symbol monus(monus_name(), make_function_sort_(nat(), nat(), nat()));
        return monus;
      }

      /// \brief Recogniser for function \@monus.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@monus.
      inline
      bool is_monus_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == monus();
        }
        return false;
      }

      /// \brief Application of function symbol \@monus.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@monus to a number of arguments.
      inline
      application monus(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::monus()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@monus.
      /// \param[out] result The data expression where the \@monus expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_monus(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::monus(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@monus.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol monus to a
      ///     number of arguments.
      inline
      bool is_monus_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_monus_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@monus_pos.
      /// \return Identifier \@monus_pos.
      inline
      const core::identifier_string& monus_pos_name()
      {
        static core::identifier_string monus_pos_name = core::identifier_string("@monus_pos");
        return monus_pos_name;
      }

      /// \brief Constructor for function symbol \@monus_pos.
      
      /// \return Function symbol monus_pos.
      inline
      const function_symbol& monus_pos()
      {
        static function_symbol monus_pos(monus_pos_name(), make_function_sort_(sort_pos::pos(), sort_pos::pos(), nat()));
        return monus_pos;
      }

      /// \brief Recogniser for function \@monus_pos.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@monus_pos.
      inline
      bool is_monus_pos_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == monus_pos();
        }
        return false;
      }

      /// \brief Application of function symbol \@monus_pos.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@monus_pos to a number of arguments.
      inline
      application monus_pos(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::monus_pos()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@monus_pos.
      /// \param[out] result The data expression where the \@monus_pos expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_monus_pos(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::monus_pos(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@monus_pos.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol monus_pos to a
      ///     number of arguments.
      inline
      bool is_monus_pos_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_monus_pos_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@monus_whr.
      /// \return Identifier \@monus_whr.
      inline
      const core::identifier_string& monus_whr_name()
      {
        static core::identifier_string monus_whr_name = core::identifier_string("@monus_whr");
        return monus_whr_name;
      }

      /// \brief Constructor for function symbol \@monus_whr.
      
      /// \return Function symbol monus_whr.
      inline
      const function_symbol& monus_whr()
      {
        static function_symbol monus_whr(monus_whr_name(), make_function_sort_(sort_pos::pos(), sort_machine_word::machine_word(), sort_pos::pos(), sort_machine_word::machine_word(), nat(), nat()));
        return monus_whr;
      }

      /// \brief Recogniser for function \@monus_whr.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@monus_whr.
      inline
      bool is_monus_whr_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == monus_whr();
        }
        return false;
      }

      /// \brief Application of function symbol \@monus_whr.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      /// \param[in] arg4 A data expression.
      /// \return Application of \@monus_whr to a number of arguments.
      inline
      application monus_whr(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3, const data_expression& arg4)
      {
        return sort_nat::monus_whr()(arg0, arg1, arg2, arg3, arg4);
      }

      /// \brief Make an application of function symbol \@monus_whr.
      /// \param[out] result The data expression where the \@monus_whr expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      /// \param[in] arg4 A data expression.
      inline
      void make_monus_whr(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3, const data_expression& arg4)
      {
        make_application(result, sort_nat::monus_whr(),arg0, arg1, arg2, arg3, arg4);
      }

      /// \brief Recogniser for application of \@monus_whr.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol monus_whr to a
      ///     number of arguments.
      inline
      bool is_monus_whr_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_monus_whr_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@swap_zero.
      /// \return Identifier \@swap_zero.
      inline
      const core::identifier_string& swap_zero_name()
      {
        static core::identifier_string swap_zero_name = core::identifier_string("@swap_zero");
        return swap_zero_name;
      }

      /// \brief Constructor for function symbol \@swap_zero.
      
      /// \return Function symbol swap_zero.
      inline
      const function_symbol& swap_zero()
      {
        static function_symbol swap_zero(swap_zero_name(), make_function_sort_(nat(), nat(), nat()));
        return swap_zero;
      }

      /// \brief Recogniser for function \@swap_zero.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@swap_zero.
      inline
      bool is_swap_zero_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == swap_zero();
        }
        return false;
      }

      /// \brief Application of function symbol \@swap_zero.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@swap_zero to a number of arguments.
      inline
      application swap_zero(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::swap_zero()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@swap_zero.
      /// \param[out] result The data expression where the \@swap_zero expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_swap_zero(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::swap_zero(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@swap_zero.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol swap_zero to a
      ///     number of arguments.
      inline
      bool is_swap_zero_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_swap_zero_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@swap_zero_add.
      /// \return Identifier \@swap_zero_add.
      inline
      const core::identifier_string& swap_zero_add_name()
      {
        static core::identifier_string swap_zero_add_name = core::identifier_string("@swap_zero_add");
        return swap_zero_add_name;
      }

      /// \brief Constructor for function symbol \@swap_zero_add.
      
      /// \return Function symbol swap_zero_add.
      inline
      const function_symbol& swap_zero_add()
      {
        static function_symbol swap_zero_add(swap_zero_add_name(), make_function_sort_(nat(), nat(), nat(), nat(), nat()));
        return swap_zero_add;
      }

      /// \brief Recogniser for function \@swap_zero_add.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@swap_zero_add.
      inline
      bool is_swap_zero_add_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == swap_zero_add();
        }
        return false;
      }

      /// \brief Application of function symbol \@swap_zero_add.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      /// \return Application of \@swap_zero_add to a number of arguments.
      inline
      application swap_zero_add(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        return sort_nat::swap_zero_add()(arg0, arg1, arg2, arg3);
      }

      /// \brief Make an application of function symbol \@swap_zero_add.
      /// \param[out] result The data expression where the \@swap_zero_add expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      inline
      void make_swap_zero_add(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        make_application(result, sort_nat::swap_zero_add(),arg0, arg1, arg2, arg3);
      }

      /// \brief Recogniser for application of \@swap_zero_add.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol swap_zero_add to a
      ///     number of arguments.
      inline
      bool is_swap_zero_add_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_swap_zero_add_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@swap_zero_min.
      /// \return Identifier \@swap_zero_min.
      inline
      const core::identifier_string& swap_zero_min_name()
      {
        static core::identifier_string swap_zero_min_name = core::identifier_string("@swap_zero_min");
        return swap_zero_min_name;
      }

      /// \brief Constructor for function symbol \@swap_zero_min.
      
      /// \return Function symbol swap_zero_min.
      inline
      const function_symbol& swap_zero_min()
      {
        static function_symbol swap_zero_min(swap_zero_min_name(), make_function_sort_(nat(), nat(), nat(), nat(), nat()));
        return swap_zero_min;
      }

      /// \brief Recogniser for function \@swap_zero_min.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@swap_zero_min.
      inline
      bool is_swap_zero_min_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == swap_zero_min();
        }
        return false;
      }

      /// \brief Application of function symbol \@swap_zero_min.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      /// \return Application of \@swap_zero_min to a number of arguments.
      inline
      application swap_zero_min(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        return sort_nat::swap_zero_min()(arg0, arg1, arg2, arg3);
      }

      /// \brief Make an application of function symbol \@swap_zero_min.
      /// \param[out] result The data expression where the \@swap_zero_min expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      inline
      void make_swap_zero_min(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        make_application(result, sort_nat::swap_zero_min(),arg0, arg1, arg2, arg3);
      }

      /// \brief Recogniser for application of \@swap_zero_min.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol swap_zero_min to a
      ///     number of arguments.
      inline
      bool is_swap_zero_min_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_swap_zero_min_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@swap_zero_monus.
      /// \return Identifier \@swap_zero_monus.
      inline
      const core::identifier_string& swap_zero_monus_name()
      {
        static core::identifier_string swap_zero_monus_name = core::identifier_string("@swap_zero_monus");
        return swap_zero_monus_name;
      }

      /// \brief Constructor for function symbol \@swap_zero_monus.
      
      /// \return Function symbol swap_zero_monus.
      inline
      const function_symbol& swap_zero_monus()
      {
        static function_symbol swap_zero_monus(swap_zero_monus_name(), make_function_sort_(nat(), nat(), nat(), nat(), nat()));
        return swap_zero_monus;
      }

      /// \brief Recogniser for function \@swap_zero_monus.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@swap_zero_monus.
      inline
      bool is_swap_zero_monus_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == swap_zero_monus();
        }
        return false;
      }

      /// \brief Application of function symbol \@swap_zero_monus.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      /// \return Application of \@swap_zero_monus to a number of arguments.
      inline
      application swap_zero_monus(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        return sort_nat::swap_zero_monus()(arg0, arg1, arg2, arg3);
      }

      /// \brief Make an application of function symbol \@swap_zero_monus.
      /// \param[out] result The data expression where the \@swap_zero_monus expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      inline
      void make_swap_zero_monus(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        make_application(result, sort_nat::swap_zero_monus(),arg0, arg1, arg2, arg3);
      }

      /// \brief Recogniser for application of \@swap_zero_monus.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol swap_zero_monus to a
      ///     number of arguments.
      inline
      bool is_swap_zero_monus_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_swap_zero_monus_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@first.
      /// \return Identifier \@first.
      inline
      const core::identifier_string& first_name()
      {
        static core::identifier_string first_name = core::identifier_string("@first");
        return first_name;
      }

      /// \brief Constructor for function symbol \@first.
      
      /// \return Function symbol first.
      inline
      const function_symbol& first()
      {
        static function_symbol first(first_name(), make_function_sort_(natnatpair(), nat()));
        return first;
      }

      /// \brief Recogniser for function \@first.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@first.
      inline
      bool is_first_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == first();
        }
        return false;
      }

      /// \brief Application of function symbol \@first.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of \@first to a number of arguments.
      inline
      application first(const data_expression& arg0)
      {
        return sort_nat::first()(arg0);
      }

      /// \brief Make an application of function symbol \@first.
      /// \param[out] result The data expression where the \@first expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_first(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::first(),arg0);
      }

      /// \brief Recogniser for application of \@first.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol first to a
      ///     number of arguments.
      inline
      bool is_first_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_first_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@last.
      /// \return Identifier \@last.
      inline
      const core::identifier_string& last_name()
      {
        static core::identifier_string last_name = core::identifier_string("@last");
        return last_name;
      }

      /// \brief Constructor for function symbol \@last.
      
      /// \return Function symbol last.
      inline
      const function_symbol& last()
      {
        static function_symbol last(last_name(), make_function_sort_(natnatpair(), nat()));
        return last;
      }

      /// \brief Recogniser for function \@last.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@last.
      inline
      bool is_last_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == last();
        }
        return false;
      }

      /// \brief Application of function symbol \@last.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of \@last to a number of arguments.
      inline
      application last(const data_expression& arg0)
      {
        return sort_nat::last()(arg0);
      }

      /// \brief Make an application of function symbol \@last.
      /// \param[out] result The data expression where the \@last expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_last(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::last(),arg0);
      }

      /// \brief Recogniser for application of \@last.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol last to a
      ///     number of arguments.
      inline
      bool is_last_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_last_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@is_odd.
      /// \return Identifier \@is_odd.
      inline
      const core::identifier_string& is_odd_name()
      {
        static core::identifier_string is_odd_name = core::identifier_string("@is_odd");
        return is_odd_name;
      }

      /// \brief Constructor for function symbol \@is_odd.
      
      /// \return Function symbol is_odd.
      inline
      const function_symbol& is_odd()
      {
        static function_symbol is_odd(is_odd_name(), make_function_sort_(nat(), sort_bool::bool_()));
        return is_odd;
      }

      /// \brief Recogniser for function \@is_odd.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@is_odd.
      inline
      bool is_is_odd_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == is_odd();
        }
        return false;
      }

      /// \brief Application of function symbol \@is_odd.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of \@is_odd to a number of arguments.
      inline
      application is_odd(const data_expression& arg0)
      {
        return sort_nat::is_odd()(arg0);
      }

      /// \brief Make an application of function symbol \@is_odd.
      /// \param[out] result The data expression where the \@is_odd expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_is_odd(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::is_odd(),arg0);
      }

      /// \brief Recogniser for application of \@is_odd.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol is_odd to a
      ///     number of arguments.
      inline
      bool is_is_odd_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_is_odd_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@div2.
      /// \return Identifier \@div2.
      inline
      const core::identifier_string& div2_name()
      {
        static core::identifier_string div2_name = core::identifier_string("@div2");
        return div2_name;
      }

      /// \brief Constructor for function symbol \@div2.
      
      /// \return Function symbol div2.
      inline
      const function_symbol& div2()
      {
        static function_symbol div2(div2_name(), make_function_sort_(nat(), nat()));
        return div2;
      }

      /// \brief Recogniser for function \@div2.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@div2.
      inline
      bool is_div2_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == div2();
        }
        return false;
      }

      /// \brief Application of function symbol \@div2.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of \@div2 to a number of arguments.
      inline
      application div2(const data_expression& arg0)
      {
        return sort_nat::div2()(arg0);
      }

      /// \brief Make an application of function symbol \@div2.
      /// \param[out] result The data expression where the \@div2 expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_div2(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::div2(),arg0);
      }

      /// \brief Recogniser for application of \@div2.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol div2 to a
      ///     number of arguments.
      inline
      bool is_div2_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_div2_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@msd.
      /// \return Identifier \@msd.
      inline
      const core::identifier_string& msd_name()
      {
        static core::identifier_string msd_name = core::identifier_string("@msd");
        return msd_name;
      }

      /// \brief Constructor for function symbol \@msd.
      
      /// \return Function symbol msd.
      inline
      const function_symbol& msd()
      {
        static function_symbol msd(msd_name(), make_function_sort_(nat(), sort_machine_word::machine_word()));
        return msd;
      }

      /// \brief Recogniser for function \@msd.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@msd.
      inline
      bool is_msd_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == msd();
        }
        return false;
      }

      /// \brief Application of function symbol \@msd.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of \@msd to a number of arguments.
      inline
      application msd(const data_expression& arg0)
      {
        return sort_nat::msd()(arg0);
      }

      /// \brief Make an application of function symbol \@msd.
      /// \param[out] result The data expression where the \@msd expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_msd(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::msd(),arg0);
      }

      /// \brief Recogniser for application of \@msd.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol msd to a
      ///     number of arguments.
      inline
      bool is_msd_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_msd_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier exp.
      /// \return Identifier exp.
      inline
      const core::identifier_string& exp_name()
      {
        static core::identifier_string exp_name = core::identifier_string("exp");
        return exp_name;
      }

      // This function is not intended for public use and therefore not documented in Doxygen.
      inline
      function_symbol exp(const sort_expression& s0, const sort_expression& s1)
      {
        sort_expression target_sort;
        if (s0 == nat() && s1 == nat())
        {
          target_sort = nat();
        }
        else if (s0 == sort_pos::pos() && s1 == nat())
        {
          target_sort = sort_pos::pos();
        }
        else
        {
          throw mcrl2::runtime_error("Cannot compute target sort for exp with domain sorts " + pp(s0) + ", " + pp(s1) + ". ");
        }

        function_symbol exp(exp_name(), make_function_sort_(s0, s1, target_sort));
        return exp;
      }

      /// \brief Recogniser for function exp.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching exp.
      inline
      bool is_exp_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          const function_symbol& f = atermpp::down_cast<function_symbol>(e);
          return f.name() == exp_name() && atermpp::down_cast<function_sort>(f.sort()).domain().size() == 2 && (f == exp(nat(), nat()) || f == exp(sort_pos::pos(), nat()));
        }
        return false;
      }

      /// \brief Application of function symbol exp.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of exp to a number of arguments.
      inline
      application exp(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::exp(arg0.sort(), arg1.sort())(arg0, arg1);
      }

      /// \brief Make an application of function symbol exp.
      /// \param[out] result The data expression where the exp expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_exp(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::exp(arg0.sort(), arg1.sort()),arg0, arg1);
      }

      /// \brief Recogniser for application of exp.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol exp to a
      ///     number of arguments.
      inline
      bool is_exp_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_exp_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@exp_aux3n.
      /// \return Identifier \@exp_aux3n.
      inline
      const core::identifier_string& exp_aux3n_name()
      {
        static core::identifier_string exp_aux3n_name = core::identifier_string("@exp_aux3n");
        return exp_aux3n_name;
      }

      /// \brief Constructor for function symbol \@exp_aux3n.
      
      /// \return Function symbol exp_aux3n.
      inline
      const function_symbol& exp_aux3n()
      {
        static function_symbol exp_aux3n(exp_aux3n_name(), make_function_sort_(sort_bool::bool_(), nat(), sort_machine_word::machine_word(), nat()));
        return exp_aux3n;
      }

      /// \brief Recogniser for function \@exp_aux3n.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@exp_aux3n.
      inline
      bool is_exp_aux3n_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == exp_aux3n();
        }
        return false;
      }

      /// \brief Application of function symbol \@exp_aux3n.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@exp_aux3n to a number of arguments.
      inline
      application exp_aux3n(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::exp_aux3n()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@exp_aux3n.
      /// \param[out] result The data expression where the \@exp_aux3n expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_exp_aux3n(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::exp_aux3n(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@exp_aux3n.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol exp_aux3n to a
      ///     number of arguments.
      inline
      bool is_exp_aux3n_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_exp_aux3n_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@exp_aux4n.
      /// \return Identifier \@exp_aux4n.
      inline
      const core::identifier_string& exp_aux4n_name()
      {
        static core::identifier_string exp_aux4n_name = core::identifier_string("@exp_aux4n");
        return exp_aux4n_name;
      }

      /// \brief Constructor for function symbol \@exp_aux4n.
      
      /// \return Function symbol exp_aux4n.
      inline
      const function_symbol& exp_aux4n()
      {
        static function_symbol exp_aux4n(exp_aux4n_name(), make_function_sort_(sort_bool::bool_(), nat(), nat(), sort_machine_word::machine_word(), nat()));
        return exp_aux4n;
      }

      /// \brief Recogniser for function \@exp_aux4n.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@exp_aux4n.
      inline
      bool is_exp_aux4n_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == exp_aux4n();
        }
        return false;
      }

      /// \brief Application of function symbol \@exp_aux4n.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      /// \return Application of \@exp_aux4n to a number of arguments.
      inline
      application exp_aux4n(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        return sort_nat::exp_aux4n()(arg0, arg1, arg2, arg3);
      }

      /// \brief Make an application of function symbol \@exp_aux4n.
      /// \param[out] result The data expression where the \@exp_aux4n expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      inline
      void make_exp_aux4n(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        make_application(result, sort_nat::exp_aux4n(),arg0, arg1, arg2, arg3);
      }

      /// \brief Recogniser for application of \@exp_aux4n.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol exp_aux4n to a
      ///     number of arguments.
      inline
      bool is_exp_aux4n_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_exp_aux4n_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@exp_aux3p.
      /// \return Identifier \@exp_aux3p.
      inline
      const core::identifier_string& exp_aux3p_name()
      {
        static core::identifier_string exp_aux3p_name = core::identifier_string("@exp_aux3p");
        return exp_aux3p_name;
      }

      /// \brief Constructor for function symbol \@exp_aux3p.
      
      /// \return Function symbol exp_aux3p.
      inline
      const function_symbol& exp_aux3p()
      {
        static function_symbol exp_aux3p(exp_aux3p_name(), make_function_sort_(sort_bool::bool_(), sort_pos::pos(), sort_machine_word::machine_word(), sort_pos::pos()));
        return exp_aux3p;
      }

      /// \brief Recogniser for function \@exp_aux3p.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@exp_aux3p.
      inline
      bool is_exp_aux3p_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == exp_aux3p();
        }
        return false;
      }

      /// \brief Application of function symbol \@exp_aux3p.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@exp_aux3p to a number of arguments.
      inline
      application exp_aux3p(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::exp_aux3p()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@exp_aux3p.
      /// \param[out] result The data expression where the \@exp_aux3p expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_exp_aux3p(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::exp_aux3p(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@exp_aux3p.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol exp_aux3p to a
      ///     number of arguments.
      inline
      bool is_exp_aux3p_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_exp_aux3p_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@exp_aux4p.
      /// \return Identifier \@exp_aux4p.
      inline
      const core::identifier_string& exp_aux4p_name()
      {
        static core::identifier_string exp_aux4p_name = core::identifier_string("@exp_aux4p");
        return exp_aux4p_name;
      }

      /// \brief Constructor for function symbol \@exp_aux4p.
      
      /// \return Function symbol exp_aux4p.
      inline
      const function_symbol& exp_aux4p()
      {
        static function_symbol exp_aux4p(exp_aux4p_name(), make_function_sort_(sort_bool::bool_(), sort_pos::pos(), nat(), sort_machine_word::machine_word(), sort_pos::pos()));
        return exp_aux4p;
      }

      /// \brief Recogniser for function \@exp_aux4p.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@exp_aux4p.
      inline
      bool is_exp_aux4p_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == exp_aux4p();
        }
        return false;
      }

      /// \brief Application of function symbol \@exp_aux4p.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      /// \return Application of \@exp_aux4p to a number of arguments.
      inline
      application exp_aux4p(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        return sort_nat::exp_aux4p()(arg0, arg1, arg2, arg3);
      }

      /// \brief Make an application of function symbol \@exp_aux4p.
      /// \param[out] result The data expression where the \@exp_aux4p expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      inline
      void make_exp_aux4p(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        make_application(result, sort_nat::exp_aux4p(),arg0, arg1, arg2, arg3);
      }

      /// \brief Recogniser for application of \@exp_aux4p.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol exp_aux4p to a
      ///     number of arguments.
      inline
      bool is_exp_aux4p_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_exp_aux4p_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@exp_auxtruen.
      /// \return Identifier \@exp_auxtruen.
      inline
      const core::identifier_string& exp_auxtruen_name()
      {
        static core::identifier_string exp_auxtruen_name = core::identifier_string("@exp_auxtruen");
        return exp_auxtruen_name;
      }

      /// \brief Constructor for function symbol \@exp_auxtruen.
      
      /// \return Function symbol exp_auxtruen.
      inline
      const function_symbol& exp_auxtruen()
      {
        static function_symbol exp_auxtruen(exp_auxtruen_name(), make_function_sort_(nat(), nat(), sort_machine_word::machine_word(), nat()));
        return exp_auxtruen;
      }

      /// \brief Recogniser for function \@exp_auxtruen.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@exp_auxtruen.
      inline
      bool is_exp_auxtruen_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == exp_auxtruen();
        }
        return false;
      }

      /// \brief Application of function symbol \@exp_auxtruen.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@exp_auxtruen to a number of arguments.
      inline
      application exp_auxtruen(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::exp_auxtruen()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@exp_auxtruen.
      /// \param[out] result The data expression where the \@exp_auxtruen expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_exp_auxtruen(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::exp_auxtruen(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@exp_auxtruen.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol exp_auxtruen to a
      ///     number of arguments.
      inline
      bool is_exp_auxtruen_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_exp_auxtruen_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@exp_auxfalsen.
      /// \return Identifier \@exp_auxfalsen.
      inline
      const core::identifier_string& exp_auxfalsen_name()
      {
        static core::identifier_string exp_auxfalsen_name = core::identifier_string("@exp_auxfalsen");
        return exp_auxfalsen_name;
      }

      /// \brief Constructor for function symbol \@exp_auxfalsen.
      
      /// \return Function symbol exp_auxfalsen.
      inline
      const function_symbol& exp_auxfalsen()
      {
        static function_symbol exp_auxfalsen(exp_auxfalsen_name(), make_function_sort_(nat(), nat(), sort_machine_word::machine_word(), nat()));
        return exp_auxfalsen;
      }

      /// \brief Recogniser for function \@exp_auxfalsen.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@exp_auxfalsen.
      inline
      bool is_exp_auxfalsen_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == exp_auxfalsen();
        }
        return false;
      }

      /// \brief Application of function symbol \@exp_auxfalsen.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@exp_auxfalsen to a number of arguments.
      inline
      application exp_auxfalsen(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::exp_auxfalsen()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@exp_auxfalsen.
      /// \param[out] result The data expression where the \@exp_auxfalsen expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_exp_auxfalsen(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::exp_auxfalsen(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@exp_auxfalsen.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol exp_auxfalsen to a
      ///     number of arguments.
      inline
      bool is_exp_auxfalsen_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_exp_auxfalsen_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@exp_auxtruep.
      /// \return Identifier \@exp_auxtruep.
      inline
      const core::identifier_string& exp_auxtruep_name()
      {
        static core::identifier_string exp_auxtruep_name = core::identifier_string("@exp_auxtruep");
        return exp_auxtruep_name;
      }

      /// \brief Constructor for function symbol \@exp_auxtruep.
      
      /// \return Function symbol exp_auxtruep.
      inline
      const function_symbol& exp_auxtruep()
      {
        static function_symbol exp_auxtruep(exp_auxtruep_name(), make_function_sort_(sort_pos::pos(), nat(), sort_machine_word::machine_word(), sort_pos::pos()));
        return exp_auxtruep;
      }

      /// \brief Recogniser for function \@exp_auxtruep.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@exp_auxtruep.
      inline
      bool is_exp_auxtruep_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == exp_auxtruep();
        }
        return false;
      }

      /// \brief Application of function symbol \@exp_auxtruep.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@exp_auxtruep to a number of arguments.
      inline
      application exp_auxtruep(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::exp_auxtruep()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@exp_auxtruep.
      /// \param[out] result The data expression where the \@exp_auxtruep expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_exp_auxtruep(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::exp_auxtruep(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@exp_auxtruep.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol exp_auxtruep to a
      ///     number of arguments.
      inline
      bool is_exp_auxtruep_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_exp_auxtruep_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@exp_auxfalsep.
      /// \return Identifier \@exp_auxfalsep.
      inline
      const core::identifier_string& exp_auxfalsep_name()
      {
        static core::identifier_string exp_auxfalsep_name = core::identifier_string("@exp_auxfalsep");
        return exp_auxfalsep_name;
      }

      /// \brief Constructor for function symbol \@exp_auxfalsep.
      
      /// \return Function symbol exp_auxfalsep.
      inline
      const function_symbol& exp_auxfalsep()
      {
        static function_symbol exp_auxfalsep(exp_auxfalsep_name(), make_function_sort_(sort_pos::pos(), nat(), sort_machine_word::machine_word(), sort_pos::pos()));
        return exp_auxfalsep;
      }

      /// \brief Recogniser for function \@exp_auxfalsep.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@exp_auxfalsep.
      inline
      bool is_exp_auxfalsep_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == exp_auxfalsep();
        }
        return false;
      }

      /// \brief Application of function symbol \@exp_auxfalsep.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@exp_auxfalsep to a number of arguments.
      inline
      application exp_auxfalsep(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::exp_auxfalsep()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@exp_auxfalsep.
      /// \param[out] result The data expression where the \@exp_auxfalsep expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_exp_auxfalsep(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::exp_auxfalsep(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@exp_auxfalsep.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol exp_auxfalsep to a
      ///     number of arguments.
      inline
      bool is_exp_auxfalsep_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_exp_auxfalsep_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier div.
      /// \return Identifier div.
      inline
      const core::identifier_string& div_name()
      {
        static core::identifier_string div_name = core::identifier_string("div");
        return div_name;
      }

      /// \brief Constructor for function symbol div.
      
      /// \return Function symbol div.
      inline
      const function_symbol& div()
      {
        static function_symbol div(div_name(), make_function_sort_(nat(), sort_pos::pos(), nat()));
        return div;
      }

      /// \brief Recogniser for function div.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching div.
      inline
      bool is_div_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == div();
        }
        return false;
      }

      /// \brief Application of function symbol div.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of div to a number of arguments.
      inline
      application div(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::div()(arg0, arg1);
      }

      /// \brief Make an application of function symbol div.
      /// \param[out] result The data expression where the div expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_div(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::div(),arg0, arg1);
      }

      /// \brief Recogniser for application of div.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol div to a
      ///     number of arguments.
      inline
      bool is_div_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_div_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier mod.
      /// \return Identifier mod.
      inline
      const core::identifier_string& mod_name()
      {
        static core::identifier_string mod_name = core::identifier_string("mod");
        return mod_name;
      }

      /// \brief Constructor for function symbol mod.
      
      /// \return Function symbol mod.
      inline
      const function_symbol& mod()
      {
        static function_symbol mod(mod_name(), make_function_sort_(nat(), sort_pos::pos(), nat()));
        return mod;
      }

      /// \brief Recogniser for function mod.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching mod.
      inline
      bool is_mod_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == mod();
        }
        return false;
      }

      /// \brief Application of function symbol mod.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of mod to a number of arguments.
      inline
      application mod(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::mod()(arg0, arg1);
      }

      /// \brief Make an application of function symbol mod.
      /// \param[out] result The data expression where the mod expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_mod(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::mod(),arg0, arg1);
      }

      /// \brief Recogniser for application of mod.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol mod to a
      ///     number of arguments.
      inline
      bool is_mod_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_mod_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@div_nat.
      /// \return Identifier \@div_nat.
      inline
      const core::identifier_string& div_nat_name()
      {
        static core::identifier_string div_nat_name = core::identifier_string("@div_nat");
        return div_nat_name;
      }

      /// \brief Constructor for function symbol \@div_nat.
      
      /// \return Function symbol div_nat.
      inline
      const function_symbol& div_nat()
      {
        static function_symbol div_nat(div_nat_name(), make_function_sort_(nat(), nat(), nat()));
        return div_nat;
      }

      /// \brief Recogniser for function \@div_nat.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@div_nat.
      inline
      bool is_div_nat_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == div_nat();
        }
        return false;
      }

      /// \brief Application of function symbol \@div_nat.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@div_nat to a number of arguments.
      inline
      application div_nat(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::div_nat()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@div_nat.
      /// \param[out] result The data expression where the \@div_nat expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_div_nat(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::div_nat(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@div_nat.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol div_nat to a
      ///     number of arguments.
      inline
      bool is_div_nat_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_div_nat_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@mod_nat.
      /// \return Identifier \@mod_nat.
      inline
      const core::identifier_string& mod_nat_name()
      {
        static core::identifier_string mod_nat_name = core::identifier_string("@mod_nat");
        return mod_nat_name;
      }

      /// \brief Constructor for function symbol \@mod_nat.
      
      /// \return Function symbol mod_nat.
      inline
      const function_symbol& mod_nat()
      {
        static function_symbol mod_nat(mod_nat_name(), make_function_sort_(nat(), nat(), nat()));
        return mod_nat;
      }

      /// \brief Recogniser for function \@mod_nat.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@mod_nat.
      inline
      bool is_mod_nat_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == mod_nat();
        }
        return false;
      }

      /// \brief Application of function symbol \@mod_nat.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@mod_nat to a number of arguments.
      inline
      application mod_nat(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::mod_nat()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@mod_nat.
      /// \param[out] result The data expression where the \@mod_nat expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_mod_nat(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::mod_nat(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@mod_nat.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol mod_nat to a
      ///     number of arguments.
      inline
      bool is_mod_nat_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_mod_nat_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@mod_nat_word.
      /// \return Identifier \@mod_nat_word.
      inline
      const core::identifier_string& mod_nat_word_name()
      {
        static core::identifier_string mod_nat_word_name = core::identifier_string("@mod_nat_word");
        return mod_nat_word_name;
      }

      /// \brief Constructor for function symbol \@mod_nat_word.
      
      /// \return Function symbol mod_nat_word.
      inline
      const function_symbol& mod_nat_word()
      {
        static function_symbol mod_nat_word(mod_nat_word_name(), make_function_sort_(nat(), sort_machine_word::machine_word(), sort_machine_word::machine_word()));
        return mod_nat_word;
      }

      /// \brief Recogniser for function \@mod_nat_word.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@mod_nat_word.
      inline
      bool is_mod_nat_word_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == mod_nat_word();
        }
        return false;
      }

      /// \brief Application of function symbol \@mod_nat_word.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@mod_nat_word to a number of arguments.
      inline
      application mod_nat_word(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::mod_nat_word()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@mod_nat_word.
      /// \param[out] result The data expression where the \@mod_nat_word expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_mod_nat_word(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::mod_nat_word(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@mod_nat_word.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol mod_nat_word to a
      ///     number of arguments.
      inline
      bool is_mod_nat_word_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_mod_nat_word_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@divmod_word.
      /// \return Identifier \@divmod_word.
      inline
      const core::identifier_string& divmod_word_name()
      {
        static core::identifier_string divmod_word_name = core::identifier_string("@divmod_word");
        return divmod_word_name;
      }

      /// \brief Constructor for function symbol \@divmod_word.
      
      /// \return Function symbol divmod_word.
      inline
      const function_symbol& divmod_word()
      {
        static function_symbol divmod_word(divmod_word_name(), make_function_sort_(nat(), sort_machine_word::machine_word(), natnatpair()));
        return divmod_word;
      }

      /// \brief Recogniser for function \@divmod_word.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@divmod_word.
      inline
      bool is_divmod_word_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == divmod_word();
        }
        return false;
      }

      /// \brief Application of function symbol \@divmod_word.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@divmod_word to a number of arguments.
      inline
      application divmod_word(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::divmod_word()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@divmod_word.
      /// \param[out] result The data expression where the \@divmod_word expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_divmod_word(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::divmod_word(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@divmod_word.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol divmod_word to a
      ///     number of arguments.
      inline
      bool is_divmod_word_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_divmod_word_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@divmod_word_whr.
      /// \return Identifier \@divmod_word_whr.
      inline
      const core::identifier_string& divmod_word_whr_name()
      {
        static core::identifier_string divmod_word_whr_name = core::identifier_string("@divmod_word_whr");
        return divmod_word_whr_name;
      }

      /// \brief Constructor for function symbol \@divmod_word_whr.
      
      /// \return Function symbol divmod_word_whr.
      inline
      const function_symbol& divmod_word_whr()
      {
        static function_symbol divmod_word_whr(divmod_word_whr_name(), make_function_sort_(sort_machine_word::machine_word(), sort_machine_word::machine_word(), natnatpair(), natnatpair()));
        return divmod_word_whr;
      }

      /// \brief Recogniser for function \@divmod_word_whr.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@divmod_word_whr.
      inline
      bool is_divmod_word_whr_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == divmod_word_whr();
        }
        return false;
      }

      /// \brief Application of function symbol \@divmod_word_whr.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@divmod_word_whr to a number of arguments.
      inline
      application divmod_word_whr(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::divmod_word_whr()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@divmod_word_whr.
      /// \param[out] result The data expression where the \@divmod_word_whr expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_divmod_word_whr(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::divmod_word_whr(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@divmod_word_whr.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol divmod_word_whr to a
      ///     number of arguments.
      inline
      bool is_divmod_word_whr_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_divmod_word_whr_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@divmod_aux.
      /// \return Identifier \@divmod_aux.
      inline
      const core::identifier_string& divmod_aux_name()
      {
        static core::identifier_string divmod_aux_name = core::identifier_string("@divmod_aux");
        return divmod_aux_name;
      }

      /// \brief Constructor for function symbol \@divmod_aux.
      
      /// \return Function symbol divmod_aux.
      inline
      const function_symbol& divmod_aux()
      {
        static function_symbol divmod_aux(divmod_aux_name(), make_function_sort_(nat(), nat(), natnatpair()));
        return divmod_aux;
      }

      /// \brief Recogniser for function \@divmod_aux.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@divmod_aux.
      inline
      bool is_divmod_aux_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == divmod_aux();
        }
        return false;
      }

      /// \brief Application of function symbol \@divmod_aux.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@divmod_aux to a number of arguments.
      inline
      application divmod_aux(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::divmod_aux()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@divmod_aux.
      /// \param[out] result The data expression where the \@divmod_aux expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_divmod_aux(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::divmod_aux(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@divmod_aux.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol divmod_aux to a
      ///     number of arguments.
      inline
      bool is_divmod_aux_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_divmod_aux_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@divmod_aux_whr1.
      /// \return Identifier \@divmod_aux_whr1.
      inline
      const core::identifier_string& divmod_aux_whr1_name()
      {
        static core::identifier_string divmod_aux_whr1_name = core::identifier_string("@divmod_aux_whr1");
        return divmod_aux_whr1_name;
      }

      /// \brief Constructor for function symbol \@divmod_aux_whr1.
      
      /// \return Function symbol divmod_aux_whr1.
      inline
      const function_symbol& divmod_aux_whr1()
      {
        static function_symbol divmod_aux_whr1(divmod_aux_whr1_name(), make_function_sort_(nat(), natnatpair(), sort_machine_word::machine_word(), natnatpair()));
        return divmod_aux_whr1;
      }

      /// \brief Recogniser for function \@divmod_aux_whr1.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@divmod_aux_whr1.
      inline
      bool is_divmod_aux_whr1_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == divmod_aux_whr1();
        }
        return false;
      }

      /// \brief Application of function symbol \@divmod_aux_whr1.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@divmod_aux_whr1 to a number of arguments.
      inline
      application divmod_aux_whr1(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::divmod_aux_whr1()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@divmod_aux_whr1.
      /// \param[out] result The data expression where the \@divmod_aux_whr1 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_divmod_aux_whr1(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::divmod_aux_whr1(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@divmod_aux_whr1.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol divmod_aux_whr1 to a
      ///     number of arguments.
      inline
      bool is_divmod_aux_whr1_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_divmod_aux_whr1_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@divmod_aux_whr2.
      /// \return Identifier \@divmod_aux_whr2.
      inline
      const core::identifier_string& divmod_aux_whr2_name()
      {
        static core::identifier_string divmod_aux_whr2_name = core::identifier_string("@divmod_aux_whr2");
        return divmod_aux_whr2_name;
      }

      /// \brief Constructor for function symbol \@divmod_aux_whr2.
      
      /// \return Function symbol divmod_aux_whr2.
      inline
      const function_symbol& divmod_aux_whr2()
      {
        static function_symbol divmod_aux_whr2(divmod_aux_whr2_name(), make_function_sort_(nat(), nat(), nat(), natnatpair()));
        return divmod_aux_whr2;
      }

      /// \brief Recogniser for function \@divmod_aux_whr2.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@divmod_aux_whr2.
      inline
      bool is_divmod_aux_whr2_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == divmod_aux_whr2();
        }
        return false;
      }

      /// \brief Application of function symbol \@divmod_aux_whr2.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@divmod_aux_whr2 to a number of arguments.
      inline
      application divmod_aux_whr2(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::divmod_aux_whr2()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@divmod_aux_whr2.
      /// \param[out] result The data expression where the \@divmod_aux_whr2 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_divmod_aux_whr2(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::divmod_aux_whr2(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@divmod_aux_whr2.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol divmod_aux_whr2 to a
      ///     number of arguments.
      inline
      bool is_divmod_aux_whr2_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_divmod_aux_whr2_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@divmod_aux_whr3.
      /// \return Identifier \@divmod_aux_whr3.
      inline
      const core::identifier_string& divmod_aux_whr3_name()
      {
        static core::identifier_string divmod_aux_whr3_name = core::identifier_string("@divmod_aux_whr3");
        return divmod_aux_whr3_name;
      }

      /// \brief Constructor for function symbol \@divmod_aux_whr3.
      
      /// \return Function symbol divmod_aux_whr3.
      inline
      const function_symbol& divmod_aux_whr3()
      {
        static function_symbol divmod_aux_whr3(divmod_aux_whr3_name(), make_function_sort_(nat(), nat(), nat(), sort_machine_word::machine_word(), natnatpair()));
        return divmod_aux_whr3;
      }

      /// \brief Recogniser for function \@divmod_aux_whr3.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@divmod_aux_whr3.
      inline
      bool is_divmod_aux_whr3_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == divmod_aux_whr3();
        }
        return false;
      }

      /// \brief Application of function symbol \@divmod_aux_whr3.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      /// \return Application of \@divmod_aux_whr3 to a number of arguments.
      inline
      application divmod_aux_whr3(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        return sort_nat::divmod_aux_whr3()(arg0, arg1, arg2, arg3);
      }

      /// \brief Make an application of function symbol \@divmod_aux_whr3.
      /// \param[out] result The data expression where the \@divmod_aux_whr3 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      inline
      void make_divmod_aux_whr3(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        make_application(result, sort_nat::divmod_aux_whr3(),arg0, arg1, arg2, arg3);
      }

      /// \brief Recogniser for application of \@divmod_aux_whr3.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol divmod_aux_whr3 to a
      ///     number of arguments.
      inline
      bool is_divmod_aux_whr3_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_divmod_aux_whr3_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@div_bold.
      /// \return Identifier \@div_bold.
      inline
      const core::identifier_string& div_bold_name()
      {
        static core::identifier_string div_bold_name = core::identifier_string("@div_bold");
        return div_bold_name;
      }

      /// \brief Constructor for function symbol \@div_bold.
      
      /// \return Function symbol div_bold.
      inline
      const function_symbol& div_bold()
      {
        static function_symbol div_bold(div_bold_name(), make_function_sort_(nat(), nat(), sort_machine_word::machine_word()));
        return div_bold;
      }

      /// \brief Recogniser for function \@div_bold.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@div_bold.
      inline
      bool is_div_bold_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == div_bold();
        }
        return false;
      }

      /// \brief Application of function symbol \@div_bold.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@div_bold to a number of arguments.
      inline
      application div_bold(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::div_bold()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@div_bold.
      /// \param[out] result The data expression where the \@div_bold expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_div_bold(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::div_bold(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@div_bold.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol div_bold to a
      ///     number of arguments.
      inline
      bool is_div_bold_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_div_bold_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@div_bold_whr1.
      /// \return Identifier \@div_bold_whr1.
      inline
      const core::identifier_string& div_bold_whr1_name()
      {
        static core::identifier_string div_bold_whr1_name = core::identifier_string("@div_bold_whr1");
        return div_bold_whr1_name;
      }

      /// \brief Constructor for function symbol \@div_bold_whr1.
      
      /// \return Function symbol div_bold_whr1.
      inline
      const function_symbol& div_bold_whr1()
      {
        static function_symbol div_bold_whr1(div_bold_whr1_name(), make_function_sort_(nat(), nat(), nat(), sort_machine_word::machine_word()));
        return div_bold_whr1;
      }

      /// \brief Recogniser for function \@div_bold_whr1.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@div_bold_whr1.
      inline
      bool is_div_bold_whr1_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == div_bold_whr1();
        }
        return false;
      }

      /// \brief Application of function symbol \@div_bold_whr1.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@div_bold_whr1 to a number of arguments.
      inline
      application div_bold_whr1(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::div_bold_whr1()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@div_bold_whr1.
      /// \param[out] result The data expression where the \@div_bold_whr1 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_div_bold_whr1(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::div_bold_whr1(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@div_bold_whr1.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol div_bold_whr1 to a
      ///     number of arguments.
      inline
      bool is_div_bold_whr1_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_div_bold_whr1_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@div_bold_whr2.
      /// \return Identifier \@div_bold_whr2.
      inline
      const core::identifier_string& div_bold_whr2_name()
      {
        static core::identifier_string div_bold_whr2_name = core::identifier_string("@div_bold_whr2");
        return div_bold_whr2_name;
      }

      /// \brief Constructor for function symbol \@div_bold_whr2.
      
      /// \return Function symbol div_bold_whr2.
      inline
      const function_symbol& div_bold_whr2()
      {
        static function_symbol div_bold_whr2(div_bold_whr2_name(), make_function_sort_(nat(), sort_machine_word::machine_word(), sort_machine_word::machine_word(), sort_machine_word::machine_word(), sort_machine_word::machine_word()));
        return div_bold_whr2;
      }

      /// \brief Recogniser for function \@div_bold_whr2.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@div_bold_whr2.
      inline
      bool is_div_bold_whr2_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == div_bold_whr2();
        }
        return false;
      }

      /// \brief Application of function symbol \@div_bold_whr2.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      /// \return Application of \@div_bold_whr2 to a number of arguments.
      inline
      application div_bold_whr2(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        return sort_nat::div_bold_whr2()(arg0, arg1, arg2, arg3);
      }

      /// \brief Make an application of function symbol \@div_bold_whr2.
      /// \param[out] result The data expression where the \@div_bold_whr2 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      inline
      void make_div_bold_whr2(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        make_application(result, sort_nat::div_bold_whr2(),arg0, arg1, arg2, arg3);
      }

      /// \brief Recogniser for application of \@div_bold_whr2.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol div_bold_whr2 to a
      ///     number of arguments.
      inline
      bool is_div_bold_whr2_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_div_bold_whr2_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@div_bold_whr3.
      /// \return Identifier \@div_bold_whr3.
      inline
      const core::identifier_string& div_bold_whr3_name()
      {
        static core::identifier_string div_bold_whr3_name = core::identifier_string("@div_bold_whr3");
        return div_bold_whr3_name;
      }

      /// \brief Constructor for function symbol \@div_bold_whr3.
      
      /// \return Function symbol div_bold_whr3.
      inline
      const function_symbol& div_bold_whr3()
      {
        static function_symbol div_bold_whr3(div_bold_whr3_name(), make_function_sort_(nat(), nat(), sort_machine_word::machine_word(), sort_machine_word::machine_word()));
        return div_bold_whr3;
      }

      /// \brief Recogniser for function \@div_bold_whr3.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@div_bold_whr3.
      inline
      bool is_div_bold_whr3_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == div_bold_whr3();
        }
        return false;
      }

      /// \brief Application of function symbol \@div_bold_whr3.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@div_bold_whr3 to a number of arguments.
      inline
      application div_bold_whr3(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::div_bold_whr3()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@div_bold_whr3.
      /// \param[out] result The data expression where the \@div_bold_whr3 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_div_bold_whr3(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::div_bold_whr3(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@div_bold_whr3.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol div_bold_whr3 to a
      ///     number of arguments.
      inline
      bool is_div_bold_whr3_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_div_bold_whr3_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier sqrt.
      /// \return Identifier sqrt.
      inline
      const core::identifier_string& sqrt_name()
      {
        static core::identifier_string sqrt_name = core::identifier_string("sqrt");
        return sqrt_name;
      }

      /// \brief Constructor for function symbol sqrt.
      
      /// \return Function symbol sqrt.
      inline
      const function_symbol& sqrt()
      {
        static function_symbol sqrt(sqrt_name(), make_function_sort_(nat(), nat()));
        return sqrt;
      }

      /// \brief Recogniser for function sqrt.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching sqrt.
      inline
      bool is_sqrt_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == sqrt();
        }
        return false;
      }

      /// \brief Application of function symbol sqrt.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of sqrt to a number of arguments.
      inline
      application sqrt(const data_expression& arg0)
      {
        return sort_nat::sqrt()(arg0);
      }

      /// \brief Make an application of function symbol sqrt.
      /// \param[out] result The data expression where the sqrt expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_sqrt(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::sqrt(),arg0);
      }

      /// \brief Recogniser for application of sqrt.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol sqrt to a
      ///     number of arguments.
      inline
      bool is_sqrt_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_sqrt_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@sqrt_whr1.
      /// \return Identifier \@sqrt_whr1.
      inline
      const core::identifier_string& sqrt_whr1_name()
      {
        static core::identifier_string sqrt_whr1_name = core::identifier_string("@sqrt_whr1");
        return sqrt_whr1_name;
      }

      /// \brief Constructor for function symbol \@sqrt_whr1.
      
      /// \return Function symbol sqrt_whr1.
      inline
      const function_symbol& sqrt_whr1()
      {
        static function_symbol sqrt_whr1(sqrt_whr1_name(), make_function_sort_(nat(), nat(), sort_machine_word::machine_word(), nat()));
        return sqrt_whr1;
      }

      /// \brief Recogniser for function \@sqrt_whr1.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@sqrt_whr1.
      inline
      bool is_sqrt_whr1_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == sqrt_whr1();
        }
        return false;
      }

      /// \brief Application of function symbol \@sqrt_whr1.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@sqrt_whr1 to a number of arguments.
      inline
      application sqrt_whr1(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::sqrt_whr1()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@sqrt_whr1.
      /// \param[out] result The data expression where the \@sqrt_whr1 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_sqrt_whr1(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::sqrt_whr1(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@sqrt_whr1.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol sqrt_whr1 to a
      ///     number of arguments.
      inline
      bool is_sqrt_whr1_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_sqrt_whr1_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@sqrt_whr2.
      /// \return Identifier \@sqrt_whr2.
      inline
      const core::identifier_string& sqrt_whr2_name()
      {
        static core::identifier_string sqrt_whr2_name = core::identifier_string("@sqrt_whr2");
        return sqrt_whr2_name;
      }

      /// \brief Constructor for function symbol \@sqrt_whr2.
      
      /// \return Function symbol sqrt_whr2.
      inline
      const function_symbol& sqrt_whr2()
      {
        static function_symbol sqrt_whr2(sqrt_whr2_name(), make_function_sort_(nat(), nat(), sort_machine_word::machine_word(), sort_machine_word::machine_word(), nat()));
        return sqrt_whr2;
      }

      /// \brief Recogniser for function \@sqrt_whr2.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@sqrt_whr2.
      inline
      bool is_sqrt_whr2_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == sqrt_whr2();
        }
        return false;
      }

      /// \brief Application of function symbol \@sqrt_whr2.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      /// \return Application of \@sqrt_whr2 to a number of arguments.
      inline
      application sqrt_whr2(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        return sort_nat::sqrt_whr2()(arg0, arg1, arg2, arg3);
      }

      /// \brief Make an application of function symbol \@sqrt_whr2.
      /// \param[out] result The data expression where the \@sqrt_whr2 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      inline
      void make_sqrt_whr2(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3)
      {
        make_application(result, sort_nat::sqrt_whr2(),arg0, arg1, arg2, arg3);
      }

      /// \brief Recogniser for application of \@sqrt_whr2.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol sqrt_whr2 to a
      ///     number of arguments.
      inline
      bool is_sqrt_whr2_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_sqrt_whr2_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@sqrt_whr3.
      /// \return Identifier \@sqrt_whr3.
      inline
      const core::identifier_string& sqrt_whr3_name()
      {
        static core::identifier_string sqrt_whr3_name = core::identifier_string("@sqrt_whr3");
        return sqrt_whr3_name;
      }

      /// \brief Constructor for function symbol \@sqrt_whr3.
      
      /// \return Function symbol sqrt_whr3.
      inline
      const function_symbol& sqrt_whr3()
      {
        static function_symbol sqrt_whr3(sqrt_whr3_name(), make_function_sort_(nat(), nat(), sort_machine_word::machine_word(), sort_machine_word::machine_word(), sort_machine_word::machine_word(), nat()));
        return sqrt_whr3;
      }

      /// \brief Recogniser for function \@sqrt_whr3.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@sqrt_whr3.
      inline
      bool is_sqrt_whr3_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == sqrt_whr3();
        }
        return false;
      }

      /// \brief Application of function symbol \@sqrt_whr3.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      /// \param[in] arg4 A data expression.
      /// \return Application of \@sqrt_whr3 to a number of arguments.
      inline
      application sqrt_whr3(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3, const data_expression& arg4)
      {
        return sort_nat::sqrt_whr3()(arg0, arg1, arg2, arg3, arg4);
      }

      /// \brief Make an application of function symbol \@sqrt_whr3.
      /// \param[out] result The data expression where the \@sqrt_whr3 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \param[in] arg3 A data expression.
      /// \param[in] arg4 A data expression.
      inline
      void make_sqrt_whr3(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2, const data_expression& arg3, const data_expression& arg4)
      {
        make_application(result, sort_nat::sqrt_whr3(),arg0, arg1, arg2, arg3, arg4);
      }

      /// \brief Recogniser for application of \@sqrt_whr3.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol sqrt_whr3 to a
      ///     number of arguments.
      inline
      bool is_sqrt_whr3_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_sqrt_whr3_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@sqrt_pair.
      /// \return Identifier \@sqrt_pair.
      inline
      const core::identifier_string& sqrt_pair_name()
      {
        static core::identifier_string sqrt_pair_name = core::identifier_string("@sqrt_pair");
        return sqrt_pair_name;
      }

      /// \brief Constructor for function symbol \@sqrt_pair.
      
      /// \return Function symbol sqrt_pair.
      inline
      const function_symbol& sqrt_pair()
      {
        static function_symbol sqrt_pair(sqrt_pair_name(), make_function_sort_(nat(), natnatpair()));
        return sqrt_pair;
      }

      /// \brief Recogniser for function \@sqrt_pair.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@sqrt_pair.
      inline
      bool is_sqrt_pair_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == sqrt_pair();
        }
        return false;
      }

      /// \brief Application of function symbol \@sqrt_pair.
      
      /// \param[in] arg0 A data expression.
      /// \return Application of \@sqrt_pair to a number of arguments.
      inline
      application sqrt_pair(const data_expression& arg0)
      {
        return sort_nat::sqrt_pair()(arg0);
      }

      /// \brief Make an application of function symbol \@sqrt_pair.
      /// \param[out] result The data expression where the \@sqrt_pair expression is put.
      
      /// \param[in] arg0 A data expression.
      inline
      void make_sqrt_pair(data_expression& result, const data_expression& arg0)
      {
        make_application(result, sort_nat::sqrt_pair(),arg0);
      }

      /// \brief Recogniser for application of \@sqrt_pair.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol sqrt_pair to a
      ///     number of arguments.
      inline
      bool is_sqrt_pair_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_sqrt_pair_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@sqrt_pair_whr1.
      /// \return Identifier \@sqrt_pair_whr1.
      inline
      const core::identifier_string& sqrt_pair_whr1_name()
      {
        static core::identifier_string sqrt_pair_whr1_name = core::identifier_string("@sqrt_pair_whr1");
        return sqrt_pair_whr1_name;
      }

      /// \brief Constructor for function symbol \@sqrt_pair_whr1.
      
      /// \return Function symbol sqrt_pair_whr1.
      inline
      const function_symbol& sqrt_pair_whr1()
      {
        static function_symbol sqrt_pair_whr1(sqrt_pair_whr1_name(), make_function_sort_(nat(), nat(), sort_machine_word::machine_word(), natnatpair()));
        return sqrt_pair_whr1;
      }

      /// \brief Recogniser for function \@sqrt_pair_whr1.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@sqrt_pair_whr1.
      inline
      bool is_sqrt_pair_whr1_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == sqrt_pair_whr1();
        }
        return false;
      }

      /// \brief Application of function symbol \@sqrt_pair_whr1.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@sqrt_pair_whr1 to a number of arguments.
      inline
      application sqrt_pair_whr1(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::sqrt_pair_whr1()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@sqrt_pair_whr1.
      /// \param[out] result The data expression where the \@sqrt_pair_whr1 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_sqrt_pair_whr1(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::sqrt_pair_whr1(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@sqrt_pair_whr1.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol sqrt_pair_whr1 to a
      ///     number of arguments.
      inline
      bool is_sqrt_pair_whr1_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_sqrt_pair_whr1_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@sqrt_pair_whr2.
      /// \return Identifier \@sqrt_pair_whr2.
      inline
      const core::identifier_string& sqrt_pair_whr2_name()
      {
        static core::identifier_string sqrt_pair_whr2_name = core::identifier_string("@sqrt_pair_whr2");
        return sqrt_pair_whr2_name;
      }

      /// \brief Constructor for function symbol \@sqrt_pair_whr2.
      
      /// \return Function symbol sqrt_pair_whr2.
      inline
      const function_symbol& sqrt_pair_whr2()
      {
        static function_symbol sqrt_pair_whr2(sqrt_pair_whr2_name(), make_function_sort_(nat(), nat(), natnatpair()));
        return sqrt_pair_whr2;
      }

      /// \brief Recogniser for function \@sqrt_pair_whr2.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@sqrt_pair_whr2.
      inline
      bool is_sqrt_pair_whr2_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == sqrt_pair_whr2();
        }
        return false;
      }

      /// \brief Application of function symbol \@sqrt_pair_whr2.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@sqrt_pair_whr2 to a number of arguments.
      inline
      application sqrt_pair_whr2(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::sqrt_pair_whr2()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@sqrt_pair_whr2.
      /// \param[out] result The data expression where the \@sqrt_pair_whr2 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_sqrt_pair_whr2(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::sqrt_pair_whr2(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@sqrt_pair_whr2.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol sqrt_pair_whr2 to a
      ///     number of arguments.
      inline
      bool is_sqrt_pair_whr2_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_sqrt_pair_whr2_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@sqrt_pair_whr3.
      /// \return Identifier \@sqrt_pair_whr3.
      inline
      const core::identifier_string& sqrt_pair_whr3_name()
      {
        static core::identifier_string sqrt_pair_whr3_name = core::identifier_string("@sqrt_pair_whr3");
        return sqrt_pair_whr3_name;
      }

      /// \brief Constructor for function symbol \@sqrt_pair_whr3.
      
      /// \return Function symbol sqrt_pair_whr3.
      inline
      const function_symbol& sqrt_pair_whr3()
      {
        static function_symbol sqrt_pair_whr3(sqrt_pair_whr3_name(), make_function_sort_(sort_machine_word::machine_word(), sort_machine_word::machine_word(), natnatpair(), natnatpair()));
        return sqrt_pair_whr3;
      }

      /// \brief Recogniser for function \@sqrt_pair_whr3.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@sqrt_pair_whr3.
      inline
      bool is_sqrt_pair_whr3_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == sqrt_pair_whr3();
        }
        return false;
      }

      /// \brief Application of function symbol \@sqrt_pair_whr3.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@sqrt_pair_whr3 to a number of arguments.
      inline
      application sqrt_pair_whr3(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::sqrt_pair_whr3()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@sqrt_pair_whr3.
      /// \param[out] result The data expression where the \@sqrt_pair_whr3 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_sqrt_pair_whr3(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::sqrt_pair_whr3(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@sqrt_pair_whr3.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol sqrt_pair_whr3 to a
      ///     number of arguments.
      inline
      bool is_sqrt_pair_whr3_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_sqrt_pair_whr3_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@sqrt_pair_whr4.
      /// \return Identifier \@sqrt_pair_whr4.
      inline
      const core::identifier_string& sqrt_pair_whr4_name()
      {
        static core::identifier_string sqrt_pair_whr4_name = core::identifier_string("@sqrt_pair_whr4");
        return sqrt_pair_whr4_name;
      }

      /// \brief Constructor for function symbol \@sqrt_pair_whr4.
      
      /// \return Function symbol sqrt_pair_whr4.
      inline
      const function_symbol& sqrt_pair_whr4()
      {
        static function_symbol sqrt_pair_whr4(sqrt_pair_whr4_name(), make_function_sort_(nat(), nat(), natnatpair()));
        return sqrt_pair_whr4;
      }

      /// \brief Recogniser for function \@sqrt_pair_whr4.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@sqrt_pair_whr4.
      inline
      bool is_sqrt_pair_whr4_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == sqrt_pair_whr4();
        }
        return false;
      }

      /// \brief Application of function symbol \@sqrt_pair_whr4.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \return Application of \@sqrt_pair_whr4 to a number of arguments.
      inline
      application sqrt_pair_whr4(const data_expression& arg0, const data_expression& arg1)
      {
        return sort_nat::sqrt_pair_whr4()(arg0, arg1);
      }

      /// \brief Make an application of function symbol \@sqrt_pair_whr4.
      /// \param[out] result The data expression where the \@sqrt_pair_whr4 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      inline
      void make_sqrt_pair_whr4(data_expression& result, const data_expression& arg0, const data_expression& arg1)
      {
        make_application(result, sort_nat::sqrt_pair_whr4(),arg0, arg1);
      }

      /// \brief Recogniser for application of \@sqrt_pair_whr4.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol sqrt_pair_whr4 to a
      ///     number of arguments.
      inline
      bool is_sqrt_pair_whr4_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_sqrt_pair_whr4_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@sqrt_pair_whr5.
      /// \return Identifier \@sqrt_pair_whr5.
      inline
      const core::identifier_string& sqrt_pair_whr5_name()
      {
        static core::identifier_string sqrt_pair_whr5_name = core::identifier_string("@sqrt_pair_whr5");
        return sqrt_pair_whr5_name;
      }

      /// \brief Constructor for function symbol \@sqrt_pair_whr5.
      
      /// \return Function symbol sqrt_pair_whr5.
      inline
      const function_symbol& sqrt_pair_whr5()
      {
        static function_symbol sqrt_pair_whr5(sqrt_pair_whr5_name(), make_function_sort_(nat(), nat(), nat(), natnatpair()));
        return sqrt_pair_whr5;
      }

      /// \brief Recogniser for function \@sqrt_pair_whr5.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@sqrt_pair_whr5.
      inline
      bool is_sqrt_pair_whr5_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == sqrt_pair_whr5();
        }
        return false;
      }

      /// \brief Application of function symbol \@sqrt_pair_whr5.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@sqrt_pair_whr5 to a number of arguments.
      inline
      application sqrt_pair_whr5(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::sqrt_pair_whr5()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@sqrt_pair_whr5.
      /// \param[out] result The data expression where the \@sqrt_pair_whr5 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_sqrt_pair_whr5(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::sqrt_pair_whr5(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@sqrt_pair_whr5.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol sqrt_pair_whr5 to a
      ///     number of arguments.
      inline
      bool is_sqrt_pair_whr5_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_sqrt_pair_whr5_function_symbol(atermpp::down_cast<application>(e).head());
      }

      /// \brief Generate identifier \@sqrt_pair_whr6.
      /// \return Identifier \@sqrt_pair_whr6.
      inline
      const core::identifier_string& sqrt_pair_whr6_name()
      {
        static core::identifier_string sqrt_pair_whr6_name = core::identifier_string("@sqrt_pair_whr6");
        return sqrt_pair_whr6_name;
      }

      /// \brief Constructor for function symbol \@sqrt_pair_whr6.
      
      /// \return Function symbol sqrt_pair_whr6.
      inline
      const function_symbol& sqrt_pair_whr6()
      {
        static function_symbol sqrt_pair_whr6(sqrt_pair_whr6_name(), make_function_sort_(nat(), nat(), nat(), natnatpair()));
        return sqrt_pair_whr6;
      }

      /// \brief Recogniser for function \@sqrt_pair_whr6.
      /// \param e A data expression.
      /// \return true iff e is the function symbol matching \@sqrt_pair_whr6.
      inline
      bool is_sqrt_pair_whr6_function_symbol(const atermpp::aterm& e)
      {
        if (is_function_symbol(e))
        {
          return atermpp::down_cast<function_symbol>(e) == sqrt_pair_whr6();
        }
        return false;
      }

      /// \brief Application of function symbol \@sqrt_pair_whr6.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      /// \return Application of \@sqrt_pair_whr6 to a number of arguments.
      inline
      application sqrt_pair_whr6(const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        return sort_nat::sqrt_pair_whr6()(arg0, arg1, arg2);
      }

      /// \brief Make an application of function symbol \@sqrt_pair_whr6.
      /// \param[out] result The data expression where the \@sqrt_pair_whr6 expression is put.
      
      /// \param[in] arg0 A data expression.
      /// \param[in] arg1 A data expression.
      /// \param[in] arg2 A data expression.
      inline
      void make_sqrt_pair_whr6(data_expression& result, const data_expression& arg0, const data_expression& arg1, const data_expression& arg2)
      {
        make_application(result, sort_nat::sqrt_pair_whr6(),arg0, arg1, arg2);
      }

      /// \brief Recogniser for application of \@sqrt_pair_whr6.
      /// \param e A data expression.
      /// \return true iff e is an application of function symbol sqrt_pair_whr6 to a
      ///     number of arguments.
      inline
      bool is_sqrt_pair_whr6_application(const atermpp::aterm& e)
      {
        return is_application(e) && is_sqrt_pair_whr6_function_symbol(atermpp::down_cast<application>(e).head());
      }
      /// \brief Give all system defined mappings for nat
      /// \return All system defined mappings for nat
      inline
      function_symbol_vector nat_generate_functions_code()
      {
        function_symbol_vector result;
        result.push_back(sort_nat::most_significant_digit_nat());
        result.push_back(sort_nat::concat_digit_nat());
        result.push_back(sort_nat::equals_zero());
        result.push_back(sort_nat::not_equals_zero());
        result.push_back(sort_nat::equals_one(nat()));
        result.push_back(sort_nat::pos2nat());
        result.push_back(sort_nat::nat2pos());
        result.push_back(sort_nat::succ(nat()));
        result.push_back(sort_nat::maximum(sort_pos::pos(), nat()));
        result.push_back(sort_nat::maximum(nat(), sort_pos::pos()));
        result.push_back(sort_nat::maximum(nat(), nat()));
        result.push_back(sort_nat::minimum(nat(), nat()));
        result.push_back(sort_nat::pred());
        result.push_back(sort_nat::plus(sort_pos::pos(), nat()));
        result.push_back(sort_nat::plus(nat(), sort_pos::pos()));
        result.push_back(sort_nat::plus(nat(), nat()));
        result.push_back(sort_nat::auxiliary_plus_nat());
        result.push_back(sort_nat::times(nat(), nat()));
        result.push_back(sort_nat::natpred());
        result.push_back(sort_nat::monus());
        result.push_back(sort_nat::monus_pos());
        result.push_back(sort_nat::monus_whr());
        result.push_back(sort_nat::swap_zero());
        result.push_back(sort_nat::swap_zero_add());
        result.push_back(sort_nat::swap_zero_min());
        result.push_back(sort_nat::swap_zero_monus());
        result.push_back(sort_nat::first());
        result.push_back(sort_nat::last());
        result.push_back(sort_nat::is_odd());
        result.push_back(sort_nat::div2());
        result.push_back(sort_nat::msd());
        result.push_back(sort_nat::exp(nat(), nat()));
        result.push_back(sort_nat::exp(sort_pos::pos(), nat()));
        result.push_back(sort_nat::exp_aux3n());
        result.push_back(sort_nat::exp_aux4n());
        result.push_back(sort_nat::exp_aux3p());
        result.push_back(sort_nat::exp_aux4p());
        result.push_back(sort_nat::exp_auxtruen());
        result.push_back(sort_nat::exp_auxfalsen());
        result.push_back(sort_nat::exp_auxtruep());
        result.push_back(sort_nat::exp_auxfalsep());
        result.push_back(sort_nat::div());
        result.push_back(sort_nat::mod());
        result.push_back(sort_nat::div_nat());
        result.push_back(sort_nat::mod_nat());
        result.push_back(sort_nat::mod_nat_word());
        result.push_back(sort_nat::divmod_word());
        result.push_back(sort_nat::divmod_word_whr());
        result.push_back(sort_nat::divmod_aux());
        result.push_back(sort_nat::divmod_aux_whr1());
        result.push_back(sort_nat::divmod_aux_whr2());
        result.push_back(sort_nat::divmod_aux_whr3());
        result.push_back(sort_nat::div_bold());
        result.push_back(sort_nat::div_bold_whr1());
        result.push_back(sort_nat::div_bold_whr2());
        result.push_back(sort_nat::div_bold_whr3());
        result.push_back(sort_nat::sqrt());
        result.push_back(sort_nat::sqrt_whr1());
        result.push_back(sort_nat::sqrt_whr2());
        result.push_back(sort_nat::sqrt_whr3());
        result.push_back(sort_nat::sqrt_pair());
        result.push_back(sort_nat::sqrt_pair_whr1());
        result.push_back(sort_nat::sqrt_pair_whr2());
        result.push_back(sort_nat::sqrt_pair_whr3());
        result.push_back(sort_nat::sqrt_pair_whr4());
        result.push_back(sort_nat::sqrt_pair_whr5());
        result.push_back(sort_nat::sqrt_pair_whr6());
        return result;
      }
      
      /// \brief Give all system defined mappings and constructors for nat
      /// \return All system defined mappings for nat
      inline
      function_symbol_vector nat_generate_constructors_and_functions_code()
      {
        function_symbol_vector result=nat_generate_functions_code();
        for(const function_symbol& f: nat_generate_constructors_code())
        {
          result.push_back(f);
        }
        return result;
      }
      
      /// \brief Give all system defined mappings that can be used in mCRL2 specs for nat
      /// \return All system defined mappings for that can be used in mCRL2 specificationis nat
      inline
      function_symbol_vector nat_mCRL2_usable_mappings()
      {
        function_symbol_vector result;
        result.push_back(sort_nat::most_significant_digit_nat());
        result.push_back(sort_nat::concat_digit_nat());
        result.push_back(sort_nat::equals_zero());
        result.push_back(sort_nat::not_equals_zero());
        result.push_back(sort_nat::equals_one(nat()));
        result.push_back(sort_nat::pos2nat());
        result.push_back(sort_nat::nat2pos());
        result.push_back(sort_nat::succ(nat()));
        result.push_back(sort_nat::maximum(sort_pos::pos(), nat()));
        result.push_back(sort_nat::maximum(nat(), sort_pos::pos()));
        result.push_back(sort_nat::maximum(nat(), nat()));
        result.push_back(sort_nat::minimum(nat(), nat()));
        result.push_back(sort_nat::pred());
        result.push_back(sort_nat::plus(sort_pos::pos(), nat()));
        result.push_back(sort_nat::plus(nat(), sort_pos::pos()));
        result.push_back(sort_nat::plus(nat(), nat()));
        result.push_back(sort_nat::auxiliary_plus_nat());
        result.push_back(sort_nat::times(nat(), nat()));
        result.push_back(sort_nat::natpred());
        result.push_back(sort_nat::monus());
        result.push_back(sort_nat::monus_pos());
        result.push_back(sort_nat::monus_whr());
        result.push_back(sort_nat::swap_zero());
        result.push_back(sort_nat::swap_zero_add());
        result.push_back(sort_nat::swap_zero_min());
        result.push_back(sort_nat::swap_zero_monus());
        result.push_back(sort_nat::first());
        result.push_back(sort_nat::last());
        result.push_back(sort_nat::is_odd());
        result.push_back(sort_nat::div2());
        result.push_back(sort_nat::msd());
        result.push_back(sort_nat::exp(nat(), nat()));
        result.push_back(sort_nat::exp(sort_pos::pos(), nat()));
        result.push_back(sort_nat::exp_aux3n());
        result.push_back(sort_nat::exp_aux4n());
        result.push_back(sort_nat::exp_aux3p());
        result.push_back(sort_nat::exp_aux4p());
        result.push_back(sort_nat::exp_auxtruen());
        result.push_back(sort_nat::exp_auxfalsen());
        result.push_back(sort_nat::exp_auxtruep());
        result.push_back(sort_nat::exp_auxfalsep());
        result.push_back(sort_nat::div());
        result.push_back(sort_nat::mod());
        result.push_back(sort_nat::div_nat());
        result.push_back(sort_nat::mod_nat());
        result.push_back(sort_nat::mod_nat_word());
        result.push_back(sort_nat::divmod_word());
        result.push_back(sort_nat::divmod_word_whr());
        result.push_back(sort_nat::divmod_aux());
        result.push_back(sort_nat::divmod_aux_whr1());
        result.push_back(sort_nat::divmod_aux_whr2());
        result.push_back(sort_nat::divmod_aux_whr3());
        result.push_back(sort_nat::div_bold());
        result.push_back(sort_nat::div_bold_whr1());
        result.push_back(sort_nat::div_bold_whr2());
        result.push_back(sort_nat::div_bold_whr3());
        result.push_back(sort_nat::sqrt());
        result.push_back(sort_nat::sqrt_whr1());
        result.push_back(sort_nat::sqrt_whr2());
        result.push_back(sort_nat::sqrt_whr3());
        result.push_back(sort_nat::sqrt_pair());
        result.push_back(sort_nat::sqrt_pair_whr1());
        result.push_back(sort_nat::sqrt_pair_whr2());
        result.push_back(sort_nat::sqrt_pair_whr3());
        result.push_back(sort_nat::sqrt_pair_whr4());
        result.push_back(sort_nat::sqrt_pair_whr5());
        result.push_back(sort_nat::sqrt_pair_whr6());
        return result;
      }


      // The typedef is the sort that maps a function symbol to an function that rewrites it as well as a string of a function that can be used to implement it
      using implementation_map = std::map<function_symbol,std::pair<std::function<void(data_expression&, const data_expression&)>, std::string> >;
      /// \brief Give all system defined mappings that are to be implemented in C++ code for nat
      /// \return A mapping from C++ implementable function symbols to system defined mappings implemented in C++ code for nat
      inline
      implementation_map nat_cpp_implementable_mappings()
      {
        implementation_map result;
        return result;
      }
      ///\brief Function for projecting out argument.
      ///        arg from an application.
      /// \param e A data expression.
      /// \pre arg is defined for e.
      /// \return The argument of e that corresponds to arg.
      inline
      const data_expression& arg(const data_expression& e)
      {
        assert(is_succ_nat_application(e) || is_most_significant_digit_nat_application(e) || is_equals_zero_application(e) || is_not_equals_zero_application(e) || is_equals_one_application(e) || is_pos2nat_application(e) || is_nat2pos_application(e) || is_succ_application(e) || is_pred_application(e) || is_natpred_application(e) || is_first_application(e) || is_last_application(e) || is_is_odd_application(e) || is_div2_application(e) || is_msd_application(e) || is_sqrt_application(e) || is_sqrt_pair_application(e));
        return atermpp::down_cast<application>(e)[0];
      }

      ///\brief Function for projecting out argument.
      ///        arg1 from an application.
      /// \param e A data expression.
      /// \pre arg1 is defined for e.
      /// \return The argument of e that corresponds to arg1.
      inline
      const data_expression& arg1(const data_expression& e)
      {
        assert(is_nnpair_application(e) || is_concat_digit_nat_application(e) || is_monus_whr_application(e) || is_swap_zero_add_application(e) || is_swap_zero_min_application(e) || is_swap_zero_monus_application(e) || is_exp_aux3n_application(e) || is_exp_aux4n_application(e) || is_exp_aux3p_application(e) || is_exp_aux4p_application(e) || is_exp_auxtruen_application(e) || is_exp_auxfalsen_application(e) || is_exp_auxtruep_application(e) || is_exp_auxfalsep_application(e) || is_mod_nat_word_application(e) || is_divmod_word_application(e) || is_divmod_word_whr_application(e) || is_divmod_aux_whr1_application(e) || is_divmod_aux_whr2_application(e) || is_divmod_aux_whr3_application(e) || is_div_bold_whr1_application(e) || is_div_bold_whr2_application(e) || is_div_bold_whr3_application(e) || is_sqrt_whr1_application(e) || is_sqrt_whr2_application(e) || is_sqrt_whr3_application(e) || is_sqrt_pair_whr1_application(e) || is_sqrt_pair_whr3_application(e) || is_sqrt_pair_whr5_application(e) || is_sqrt_pair_whr6_application(e));
        return atermpp::down_cast<application>(e)[0];
      }

      ///\brief Function for projecting out argument.
      ///        arg2 from an application.
      /// \param e A data expression.
      /// \pre arg2 is defined for e.
      /// \return The argument of e that corresponds to arg2.
      inline
      const data_expression& arg2(const data_expression& e)
      {
        assert(is_nnpair_application(e) || is_concat_digit_nat_application(e) || is_monus_whr_application(e) || is_swap_zero_add_application(e) || is_swap_zero_min_application(e) || is_swap_zero_monus_application(e) || is_exp_aux3n_application(e) || is_exp_aux4n_application(e) || is_exp_aux3p_application(e) || is_exp_aux4p_application(e) || is_exp_auxtruen_application(e) || is_exp_auxfalsen_application(e) || is_exp_auxtruep_application(e) || is_exp_auxfalsep_application(e) || is_mod_nat_word_application(e) || is_divmod_word_application(e) || is_divmod_word_whr_application(e) || is_divmod_aux_whr1_application(e) || is_divmod_aux_whr2_application(e) || is_divmod_aux_whr3_application(e) || is_div_bold_whr1_application(e) || is_div_bold_whr2_application(e) || is_div_bold_whr3_application(e) || is_sqrt_whr1_application(e) || is_sqrt_whr2_application(e) || is_sqrt_whr3_application(e) || is_sqrt_pair_whr1_application(e) || is_sqrt_pair_whr3_application(e) || is_sqrt_pair_whr5_application(e) || is_sqrt_pair_whr6_application(e));
        return atermpp::down_cast<application>(e)[1];
      }

      ///\brief Function for projecting out argument.
      ///        left from an application.
      /// \param e A data expression.
      /// \pre left is defined for e.
      /// \return The argument of e that corresponds to left.
      inline
      const data_expression& left(const data_expression& e)
      {
        assert(is_maximum_application(e) || is_minimum_application(e) || is_plus_application(e) || is_auxiliary_plus_nat_application(e) || is_times_application(e) || is_monus_application(e) || is_monus_pos_application(e) || is_swap_zero_application(e) || is_exp_application(e) || is_div_application(e) || is_mod_application(e) || is_div_nat_application(e) || is_mod_nat_application(e) || is_divmod_aux_application(e) || is_div_bold_application(e) || is_sqrt_pair_whr2_application(e) || is_sqrt_pair_whr4_application(e));
        return atermpp::down_cast<application>(e)[0];
      }

      ///\brief Function for projecting out argument.
      ///        right from an application.
      /// \param e A data expression.
      /// \pre right is defined for e.
      /// \return The argument of e that corresponds to right.
      inline
      const data_expression& right(const data_expression& e)
      {
        assert(is_maximum_application(e) || is_minimum_application(e) || is_plus_application(e) || is_auxiliary_plus_nat_application(e) || is_times_application(e) || is_monus_application(e) || is_monus_pos_application(e) || is_swap_zero_application(e) || is_exp_application(e) || is_div_application(e) || is_mod_application(e) || is_div_nat_application(e) || is_mod_nat_application(e) || is_divmod_aux_application(e) || is_div_bold_application(e) || is_sqrt_pair_whr2_application(e) || is_sqrt_pair_whr4_application(e));
        return atermpp::down_cast<application>(e)[1];
      }

      ///\brief Function for projecting out argument.
      ///        arg3 from an application.
      /// \param e A data expression.
      /// \pre arg3 is defined for e.
      /// \return The argument of e that corresponds to arg3.
      inline
      const data_expression& arg3(const data_expression& e)
      {
        assert(is_monus_whr_application(e) || is_swap_zero_add_application(e) || is_swap_zero_min_application(e) || is_swap_zero_monus_application(e) || is_exp_aux3n_application(e) || is_exp_aux4n_application(e) || is_exp_aux3p_application(e) || is_exp_aux4p_application(e) || is_exp_auxtruen_application(e) || is_exp_auxfalsen_application(e) || is_exp_auxtruep_application(e) || is_exp_auxfalsep_application(e) || is_divmod_word_whr_application(e) || is_divmod_aux_whr1_application(e) || is_divmod_aux_whr2_application(e) || is_divmod_aux_whr3_application(e) || is_div_bold_whr1_application(e) || is_div_bold_whr2_application(e) || is_div_bold_whr3_application(e) || is_sqrt_whr1_application(e) || is_sqrt_whr2_application(e) || is_sqrt_whr3_application(e) || is_sqrt_pair_whr1_application(e) || is_sqrt_pair_whr3_application(e) || is_sqrt_pair_whr5_application(e) || is_sqrt_pair_whr6_application(e));
        return atermpp::down_cast<application>(e)[2];
      }

      ///\brief Function for projecting out argument.
      ///        arg4 from an application.
      /// \param e A data expression.
      /// \pre arg4 is defined for e.
      /// \return The argument of e that corresponds to arg4.
      inline
      const data_expression& arg4(const data_expression& e)
      {
        assert(is_monus_whr_application(e) || is_swap_zero_add_application(e) || is_swap_zero_min_application(e) || is_swap_zero_monus_application(e) || is_exp_aux4n_application(e) || is_exp_aux4p_application(e) || is_divmod_aux_whr3_application(e) || is_div_bold_whr2_application(e) || is_sqrt_whr2_application(e) || is_sqrt_whr3_application(e));
        return atermpp::down_cast<application>(e)[3];
      }

      ///\brief Function for projecting out argument.
      ///        arg5 from an application.
      /// \param e A data expression.
      /// \pre arg5 is defined for e.
      /// \return The argument of e that corresponds to arg5.
      inline
      const data_expression& arg5(const data_expression& e)
      {
        assert(is_monus_whr_application(e) || is_sqrt_whr3_application(e));
        return atermpp::down_cast<application>(e)[4];
      }

      /// \brief Give all system defined equations for nat
      /// \return All system defined equations for sort nat
      inline
      data_equation_vector nat_generate_equations_code()
      {
        variable vp("p",sort_pos::pos());
        variable vp1("p1",sort_pos::pos());
        variable vp2("p2",sort_pos::pos());
        variable vn("n",nat());
        variable vn1("n1",nat());
        variable vn2("n2",nat());
        variable vm("m",nat());
        variable vm1("m1",nat());
        variable vm2("m2",nat());
        variable vpr("pr",natnatpair());
        variable vw1("w1",sort_machine_word::machine_word());
        variable vw2("w2",sort_machine_word::machine_word());
        variable vw3("w3",sort_machine_word::machine_word());
        variable vw4("w4",sort_machine_word::machine_word());
        variable voverflow("overflow",sort_machine_word::machine_word());

        data_equation_vector result;
        result.emplace_back(variable_list(), c0(), most_significant_digit_nat(sort_machine_word::zero_word()));
        result.emplace_back(variable_list({vw1}), equals_zero(most_significant_digit_nat(vw1)), sort_machine_word::equals_zero_word(vw1));
        result.emplace_back(variable_list({vp, vw1}), equals_zero(concat_digit_nat(vp, vw1)), sort_bool::false_());
        result.emplace_back(variable_list({vn}), equals_zero(succ_nat(vn)), sort_bool::false_());
        result.emplace_back(variable_list({vw1}), not_equals_zero(most_significant_digit_nat(vw1)), sort_machine_word::not_equals_zero_word(vw1));
        result.emplace_back(variable_list({vp, vw1}), not_equals_zero(concat_digit_nat(vp, vw1)), sort_bool::true_());
        result.emplace_back(variable_list({vn}), not_equals_zero(succ_nat(vn)), sort_bool::true_());
        result.emplace_back(variable_list({vw1}), equals_one(most_significant_digit_nat(vw1)), sort_machine_word::equals_one_word(vw1));
        result.emplace_back(variable_list({vp, vw1}), equals_one(concat_digit_nat(vp, vw1)), sort_bool::false_());
        result.emplace_back(variable_list({vw1}), succ_nat(most_significant_digit_nat(vw1)), if_(sort_machine_word::equals_max_word(vw1), concat_digit_nat(sort_pos::most_significant_digit_pos(sort_machine_word::zero_word()), sort_machine_word::zero_word()), most_significant_digit_nat(sort_machine_word::succ_word(vw1))));
        result.emplace_back(variable_list({vp, vw1}), succ_nat(concat_digit_nat(vp, vw1)), if_(sort_machine_word::equals_max_word(vw1), concat_digit_nat(sort_pos::succpos(vp), sort_machine_word::zero_word()), concat_digit_nat(vp, sort_machine_word::succ_word(vw1))));
        result.emplace_back(variable_list({vw1}), succ(most_significant_digit_nat(vw1)), sort_pos::most_significant_digit_pos(vw1));
        result.emplace_back(variable_list({vp, vw1}), succ(concat_digit_nat(vp, vw1)), sort_pos::concat_digit_pos(vp, vw1));
        result.emplace_back(variable_list({vw1}), pred(sort_pos::most_significant_digit_pos(vw1)), most_significant_digit_nat(vw1));
        result.emplace_back(variable_list({vp, vw1}), pred(sort_pos::concat_digit_pos(vp, vw1)), concat_digit_nat(vp, vw1));
        result.emplace_back(variable_list({vn}), succ(succ_nat(vn)), sort_pos::succpos(succ(vn)));
        result.emplace_back(variable_list({vp}), pred(sort_pos::succpos(vp)), succ_nat(pred(vp)));
        result.emplace_back(variable_list({vw1, vw2}), equal_to(most_significant_digit_nat(vw1), most_significant_digit_nat(vw2)), sort_machine_word::equal_word(vw1, vw2));
        result.emplace_back(variable_list({vp, vw1, vw2}), equal_to(concat_digit_nat(vp, vw1), most_significant_digit_nat(vw2)), sort_bool::false_());
        result.emplace_back(variable_list({vp, vw1, vw2}), equal_to(most_significant_digit_nat(vw1), concat_digit_nat(vp, vw2)), sort_bool::false_());
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2}), equal_to(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw2)), sort_bool::and_(sort_machine_word::equal_word(vw1, vw2), equal_to(vp1, vp2)));
        result.emplace_back(variable_list({vn1, vn2}), equals_zero(vn2), equal_to(succ_nat(vn1), vn2), sort_bool::false_());
        result.emplace_back(variable_list({vn1, vn2}), not_equals_zero(vn2), equal_to(succ_nat(vn1), vn2), equal_to(vn1, natpred(vn2)));
        result.emplace_back(variable_list({vn1, vn2}), equals_zero(vn1), equal_to(vn1, succ_nat(vn2)), sort_bool::false_());
        result.emplace_back(variable_list({vn1, vn2}), not_equals_zero(vn1), equal_to(vn1, succ_nat(vn2)), equal_to(natpred(vn1), vn2));
        result.emplace_back(variable_list({vw1, vw2}), less(most_significant_digit_nat(vw1), most_significant_digit_nat(vw2)), sort_machine_word::less_word(vw1, vw2));
        result.emplace_back(variable_list({vp, vw1, vw2}), less(concat_digit_nat(vp, vw1), most_significant_digit_nat(vw2)), sort_bool::false_());
        result.emplace_back(variable_list({vp, vw1, vw2}), less(most_significant_digit_nat(vw1), concat_digit_nat(vp, vw2)), sort_bool::true_());
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2}), less(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw2)), if_(sort_machine_word::less_word(vw1, vw2), less_equal(vp1, vp2), less(vp1, vp2)));
        result.emplace_back(variable_list({vn1, vn2}), less(succ_nat(vn1), vn2), sort_bool::and_(less(most_significant_digit_nat(sort_machine_word::one_word()), vn2), less(vn1, natpred(vn2))));
        result.emplace_back(variable_list({vn1, vn2}), less(vn1, succ_nat(vn2)), less_equal(vn1, vn2));
        result.emplace_back(variable_list({vm, vn}), less_total(vn, vm), less(vn, vm));
        result.emplace_back(variable_list({vn, vw1}), sort_machine_word::equals_zero_word(vw1), less(vn, most_significant_digit_nat(vw1)), sort_bool::false_());
        result.emplace_back(variable_list({vw1, vw2}), less_equal(most_significant_digit_nat(vw1), most_significant_digit_nat(vw2)), sort_machine_word::less_equal_word(vw1, vw2));
        result.emplace_back(variable_list({vp, vw1, vw2}), less_equal(concat_digit_nat(vp, vw1), most_significant_digit_nat(vw2)), sort_bool::false_());
        result.emplace_back(variable_list({vp, vw1, vw2}), less_equal(most_significant_digit_nat(vw1), concat_digit_nat(vp, vw2)), sort_bool::true_());
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2}), less_equal(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw2)), if_(sort_machine_word::less_equal_word(vw1, vw2), less_equal(vp1, vp2), less(vp1, vp2)));
        result.emplace_back(variable_list({vn1, vn2}), less_equal(succ_nat(vn1), vn2), less(vn1, vn2));
        result.emplace_back(variable_list({vn1, vn2}), less_equal(vn1, succ_nat(vn2)), less_equal(natpred(vn1), vn2));
        result.emplace_back(variable_list({vn, vw1}), sort_machine_word::equals_zero_word(vw1), less_equal(most_significant_digit_nat(vw1), vn), sort_bool::true_());
        result.emplace_back(variable_list({vw1}), pos2nat(sort_pos::most_significant_digit_pos(vw1)), if_(sort_machine_word::equals_max_word(vw1), concat_digit_nat(sort_pos::most_significant_digit_pos(sort_machine_word::zero_word()), sort_machine_word::zero_word()), most_significant_digit_nat(sort_machine_word::succ_word(vw1))));
        result.emplace_back(variable_list({vp, vw1}), pos2nat(sort_pos::concat_digit_pos(vp, vw1)), if_(sort_machine_word::equals_max_word(vw1), concat_digit_nat(sort_pos::succpos(vp), sort_machine_word::zero_word()), concat_digit_nat(vp, sort_machine_word::succ_word(vw1))));
        result.emplace_back(variable_list({vp}), pos2nat(sort_pos::succpos(vp)), succ_nat(pos2nat(vp)));
        result.emplace_back(variable_list({vn}), pos2nat(succ(vn)), succ_nat(vn));
        result.emplace_back(variable_list({vn}), nat2pos(succ_nat(vn)), succ(vn));
        result.emplace_back(variable_list({vw1}), sort_bool::not_(sort_machine_word::equals_zero_word(vw1)), nat2pos(most_significant_digit_nat(vw1)), sort_pos::most_significant_digit_pos(sort_machine_word::pred_word(vw1)));
        result.emplace_back(variable_list({vp, vw1}), nat2pos(concat_digit_nat(vp, vw1)), if_(sort_machine_word::equals_zero_word(vw1), sort_pos::times_base(vp), sort_pos::concat_digit_pos(vp, sort_machine_word::pred_word(vw1))));
        result.emplace_back(variable_list({vn, vp}), maximum(vp, vn), if_(less(pred(vp), vn), nat2pos(vn), vp));
        result.emplace_back(variable_list({vn, vp}), maximum(vn, vp), if_(less(pred(vp), vn), nat2pos(vn), vp));
        result.emplace_back(variable_list({vm, vn}), maximum(vm, vn), if_(less_equal(vm, vn), vn, vm));
        result.emplace_back(variable_list({vm, vn}), minimum(vm, vn), if_(less_equal(vm, vn), vm, vn));
        result.emplace_back(variable_list({vw1}), natpred(most_significant_digit_nat(vw1)), if_(sort_machine_word::equals_zero_word(vw1), most_significant_digit_nat(sort_machine_word::zero_word()), most_significant_digit_nat(sort_machine_word::pred_word(vw1))));
        result.emplace_back(variable_list({vp, vw1}), natpred(concat_digit_nat(vp, vw1)), if_(sort_machine_word::equals_zero_word(vw1), if_(equals_one(vp), most_significant_digit_nat(sort_machine_word::max_word()), concat_digit_nat(sort_pos::pos_predecessor(vp), sort_machine_word::max_word())), concat_digit_nat(vp, sort_machine_word::pred_word(vw1))));
        result.emplace_back(variable_list({vn}), natpred(succ_nat(vn)), vn);
        result.emplace_back(variable_list({vw1, vw2}), plus(most_significant_digit_nat(vw1), most_significant_digit_nat(vw2)), if_(sort_machine_word::add_overflow_word(vw1, vw2), concat_digit_nat(sort_pos::most_significant_digit_pos(sort_machine_word::zero_word()), sort_machine_word::add_word(vw1, vw2)), most_significant_digit_nat(sort_machine_word::add_word(vw1, vw2))));
        result.emplace_back(variable_list({vp1, vw1, vw2}), plus(concat_digit_nat(vp1, vw1), most_significant_digit_nat(vw2)), if_(sort_machine_word::add_overflow_word(vw1, vw2), concat_digit_nat(sort_pos::succpos(vp1), sort_machine_word::add_word(vw1, vw2)), concat_digit_nat(vp1, sort_machine_word::add_word(vw1, vw2))));
        result.emplace_back(variable_list({vp2, vw1, vw2}), plus(most_significant_digit_nat(vw1), concat_digit_nat(vp2, vw2)), if_(sort_machine_word::add_overflow_word(vw1, vw2), concat_digit_nat(sort_pos::succpos(vp2), sort_machine_word::add_word(vw1, vw2)), concat_digit_nat(vp2, sort_machine_word::add_word(vw1, vw2))));
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2}), plus(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw2)), if_(sort_machine_word::add_overflow_word(vw1, vw2), concat_digit_nat(sort_pos::add_with_carry(vp1, vp2), sort_machine_word::add_word(vw1, vw2)), concat_digit_nat(plus(vp1, vp2), sort_machine_word::add_word(vw1, vw2))));
        result.emplace_back(variable_list({vw1, vw2}), plus(most_significant_digit_nat(vw1), sort_pos::most_significant_digit_pos(vw2)), if_(sort_machine_word::add_overflow_word(vw1, vw2), sort_pos::concat_digit_pos(sort_pos::most_significant_digit_pos(sort_machine_word::zero_word()), sort_machine_word::add_word(vw1, vw2)), sort_pos::most_significant_digit_pos(sort_machine_word::add_word(vw1, vw2))));
        result.emplace_back(variable_list({vp1, vw1, vw2}), plus(concat_digit_nat(vp1, vw1), sort_pos::most_significant_digit_pos(vw2)), if_(sort_machine_word::add_overflow_word(vw1, vw2), sort_pos::concat_digit_pos(sort_pos::succpos(vp1), sort_machine_word::add_word(vw1, vw2)), sort_pos::concat_digit_pos(vp1, sort_machine_word::add_word(vw1, vw2))));
        result.emplace_back(variable_list({vp2, vw1, vw2}), plus(most_significant_digit_nat(vw1), sort_pos::concat_digit_pos(vp2, vw2)), if_(sort_machine_word::add_overflow_word(vw1, vw2), sort_pos::concat_digit_pos(sort_pos::succpos(vp2), sort_machine_word::add_word(vw1, vw2)), sort_pos::concat_digit_pos(vp2, sort_machine_word::add_word(vw1, vw2))));
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2}), plus(concat_digit_nat(vp1, vw1), sort_pos::concat_digit_pos(vp2, vw2)), if_(sort_machine_word::add_overflow_word(vw1, vw2), sort_pos::concat_digit_pos(sort_pos::add_with_carry(vp1, vp2), sort_machine_word::add_word(vw1, vw2)), sort_pos::concat_digit_pos(plus(vp1, vp2), sort_machine_word::add_word(vw1, vw2))));
        result.emplace_back(variable_list({vn1, vn2}), plus(vn1, succ(vn2)), succ(plus(vn1, vn2)));
        result.emplace_back(variable_list({vn, vp}), plus(vp, vn), plus(vn, vp));
        result.emplace_back(variable_list({vn1, vn2}), plus(succ_nat(vn1), vn2), succ_nat(plus(vn1, vn2)));
        result.emplace_back(variable_list({vn1, vn2}), plus(vn1, succ_nat(vn2)), succ_nat(plus(vn1, vn2)));
        result.emplace_back(variable_list({vn1, vp2}), plus(succ_nat(vn1), vp2), sort_pos::succpos(plus(vn1, vp2)));
        result.emplace_back(variable_list({vn1, vp2}), plus(vn1, sort_pos::succpos(vp2)), sort_pos::succpos(plus(vn1, vp2)));
        result.emplace_back(variable_list({vn2, vp1}), plus(sort_pos::succpos(vp1), vn2), sort_pos::succpos(plus(vp1, vn2)));
        result.emplace_back(variable_list({vn2, vp1}), plus(vp1, succ_nat(vn2)), sort_pos::succpos(plus(vp1, vn2)));
        result.emplace_back(variable_list({vn1, vn2}), auxiliary_plus_nat(vn1, vn2), plus(vn1, vn2));
        result.emplace_back(variable_list({vw1, vw2}), times(most_significant_digit_nat(vw1), most_significant_digit_nat(vw2)), if_(sort_machine_word::equals_zero_word(sort_machine_word::times_overflow_word(vw1, vw2)), most_significant_digit_nat(sort_machine_word::times_word(vw1, vw2)), concat_digit_nat(sort_pos::most_significant_digit_pos(sort_machine_word::pred_word(sort_machine_word::times_overflow_word(vw1, vw2))), sort_machine_word::times_word(vw1, vw2))));
        result.emplace_back(variable_list({vp2, vw1, vw2}), times(most_significant_digit_nat(vw1), concat_digit_nat(vp2, vw2)), if_(sort_machine_word::equals_zero_word(vw1), most_significant_digit_nat(sort_machine_word::zero_word()), concat_digit_nat(sort_pos::times_overflow(vp2, vw1, sort_machine_word::times_overflow_word(vw1, vw2)), sort_machine_word::times_word(vw1, vw2))));
        result.emplace_back(variable_list({vp1, vw1, vw2}), times(concat_digit_nat(vp1, vw1), most_significant_digit_nat(vw2)), if_(sort_machine_word::equals_zero_word(vw2), most_significant_digit_nat(sort_machine_word::zero_word()), concat_digit_nat(sort_pos::times_overflow(vp1, vw2, sort_machine_word::times_overflow_word(vw1, vw2)), sort_machine_word::times_word(vw1, vw2))));
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2}), times(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw2)), pos2nat(times(nat2pos(concat_digit_nat(vp1, vw1)), nat2pos(concat_digit_nat(vp2, vw2)))));
        result.emplace_back(variable_list({vw1, vw2}), monus(most_significant_digit_nat(vw1), most_significant_digit_nat(vw2)), most_significant_digit_nat(sort_machine_word::monus_word(vw1, vw2)));
        result.emplace_back(variable_list({vp2, vw1, vw2}), monus(most_significant_digit_nat(vw1), concat_digit_nat(vp2, vw2)), most_significant_digit_nat(sort_machine_word::zero_word()));
        result.emplace_back(variable_list({vn2, vw1}), monus(most_significant_digit_nat(vw1), succ_nat(vn2)), monus_pos(succ(most_significant_digit_nat(vw1)), succ(succ_nat(vn2))));
        result.emplace_back(variable_list({vn2, vp1, vw1}), monus(concat_digit_nat(vp1, vw1), vn2), monus_pos(succ(concat_digit_nat(vp1, vw1)), succ(vn2)));
        result.emplace_back(variable_list({vn1, vn2}), monus(succ_nat(vn1), vn2), monus_pos(succ(succ_nat(vn1)), succ(vn2)));
        result.emplace_back(variable_list({vw1, vw2}), monus_pos(sort_pos::most_significant_digit_pos(vw1), sort_pos::most_significant_digit_pos(vw2)), most_significant_digit_nat(sort_machine_word::monus_word(vw1, vw2)));
        result.emplace_back(variable_list({vp2, vw1, vw2}), monus_pos(sort_pos::most_significant_digit_pos(vw1), sort_pos::concat_digit_pos(vp2, vw2)), most_significant_digit_nat(sort_machine_word::zero_word()));
        result.emplace_back(variable_list({vp1, vw1, vw2}), monus_pos(sort_pos::concat_digit_pos(vp1, vw1), sort_pos::most_significant_digit_pos(vw2)), if_(sort_machine_word::less_word(vw1, vw2), if_(equals_one(vp1), most_significant_digit_nat(sort_machine_word::minus_word(vw1, vw2)), concat_digit_nat(sort_pos::pos_predecessor(vp1), sort_machine_word::minus_word(vw1, vw2))), concat_digit_nat(vp1, sort_machine_word::minus_word(vw1, vw2))));
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2}), monus_pos(sort_pos::concat_digit_pos(vp1, vw1), sort_pos::concat_digit_pos(vp2, vw2)), monus_whr(vp1, vw1, vp2, vw2, monus_pos(vp1, vp2)));
        result.emplace_back(variable_list({vm, vp1, vp2, vw1, vw2}), monus_whr(vp1, vw1, vp2, vw2, vm), if_(sort_machine_word::less_word(vw1, vw2), if_(equals_zero(vm), most_significant_digit_nat(sort_machine_word::zero_word()), if_(equals_one(vm), most_significant_digit_nat(sort_machine_word::minus_word(vw1, vw2)), concat_digit_nat(nat2pos(natpred(vm)), sort_machine_word::minus_word(vw1, vw2)))), if_(equals_zero(vm), if_(equal_to(vp1, vp2), most_significant_digit_nat(sort_machine_word::minus_word(vw1, vw2)), most_significant_digit_nat(sort_machine_word::zero_word())), concat_digit_nat(nat2pos(vm), sort_machine_word::minus_word(vw1, vw2)))));
        result.emplace_back(variable_list({vm, vn1}), swap_zero(vm, vn1), if_(equals_zero(vn1), vm, if_(equals_zero(vm), vn1, if_(equal_to(vn1, vm), most_significant_digit_nat(sort_machine_word::zero_word()), vn1))));
        result.emplace_back(variable_list({vm1, vm2, vn1, vn2}), swap_zero_add(vn1, vn2, vm1, vm2), if_(equals_zero(vn1), if_(equals_zero(vn2), plus(vm1, vm2), if_(equals_zero(vm1), vm2, swap_zero(vn2, plus(vm1, swap_zero(vn2, vm2))))), if_(equals_zero(vn2), if_(equals_zero(vm2), vm1, swap_zero(vn1, plus(swap_zero(vn1, vm1), vm2))), swap_zero(plus(vn1, vn2), plus(swap_zero(vn1, vm1), swap_zero(vn2, vm2))))));
        result.emplace_back(variable_list({vm1, vm2, vn1, vn2}), swap_zero_min(vn1, vn2, vm1, vm2), if_(equals_zero(vn1), if_(equals_zero(vn2), minimum(vm1, vm2), if_(equals_zero(vm1), most_significant_digit_nat(sort_machine_word::zero_word()), minimum(vm1, swap_zero(vn2, vm2)))), if_(equals_zero(vn2), if_(equals_zero(vm2), most_significant_digit_nat(sort_machine_word::zero_word()), minimum(swap_zero(vn1, vm1), vm2)), swap_zero(minimum(vn1, vn2), minimum(swap_zero(vn1, vm1), swap_zero(vn2, vm2))))));
        result.emplace_back(variable_list({vm1, vm2, vn1, vn2}), swap_zero_monus(vn1, vn2, vm1, vm2), if_(equals_zero(vn1), if_(equals_zero(vn2), monus(vm1, vm2), if_(equals_zero(vm1), most_significant_digit_nat(sort_machine_word::zero_word()), monus(vm1, swap_zero(vn2, vm2)))), if_(equals_zero(vn2), if_(equals_zero(vm2), vm1, swap_zero(vn1, monus(swap_zero(vn1, vm1), vm2))), swap_zero(monus(vn1, vn2), monus(swap_zero(vn1, vm1), swap_zero(vn2, vm2))))));
        result.emplace_back(variable_list({vm1, vm2, vn1, vn2}), equal_to(nnpair(vn1, vn2), nnpair(vm1, vm2)), sort_bool::and_(equal_to(vn1, vm1), equal_to(vn2, vm2)));
        result.emplace_back(variable_list({vm1, vm2, vn1, vn2}), less(nnpair(vn1, vn2), nnpair(vm1, vm2)), sort_bool::or_(less(vn1, vm1), sort_bool::and_(equal_to(vn1, vm1), less(vn2, vm2))));
        result.emplace_back(variable_list({vm1, vm2, vn1, vn2}), less_equal(nnpair(vn1, vn2), nnpair(vm1, vm2)), sort_bool::or_(less(vn1, vm1), sort_bool::and_(equal_to(vn1, vm1), less_equal(vn2, vm2))));
        result.emplace_back(variable_list({vm, vn}), first(nnpair(vm, vn)), vm);
        result.emplace_back(variable_list({vm, vn}), last(nnpair(vm, vn)), vn);
        result.emplace_back(variable_list({vw1}), is_odd(most_significant_digit_nat(vw1)), sort_machine_word::rightmost_bit(vw1));
        result.emplace_back(variable_list({vp, vw1}), is_odd(concat_digit_nat(vp, vw1)), sort_machine_word::rightmost_bit(vw1));
        result.emplace_back(variable_list({vw1}), div2(most_significant_digit_nat(vw1)), most_significant_digit_nat(sort_machine_word::shift_right(sort_bool::false_(), vw1)));
        result.emplace_back(variable_list({vp, vw1}), div2(concat_digit_nat(vp, vw1)), if_(equals_zero(div2(pos2nat(vp))), most_significant_digit_nat(sort_machine_word::shift_right(is_odd(pos2nat(vp)), vw1)), concat_digit_nat(nat2pos(div2(pos2nat(vp))), sort_machine_word::shift_right(is_odd(pos2nat(vp)), vw1))));
        result.emplace_back(variable_list({vw1}), msd(most_significant_digit_nat(vw1)), vw1);
        result.emplace_back(variable_list({vp, vw1}), msd(concat_digit_nat(vp, vw1)), msd(pos2nat(vp)));
        result.emplace_back(variable_list({vn, vw1}), exp(vn, most_significant_digit_nat(vw1)), exp_aux3n(sort_machine_word::rightmost_bit(vw1), vn, vw1));
        result.emplace_back(variable_list({vn, vp, vw1}), exp(vn, concat_digit_nat(vp, vw1)), exp_aux4n(sort_machine_word::rightmost_bit(vw1), vn, pos2nat(vp), vw1));
        result.emplace_back(variable_list({vn, vw1}), exp_aux3n(sort_bool::true_(), vn, vw1), if_(sort_machine_word::equals_one_word(vw1), vn, times(vn, exp_aux3n(sort_machine_word::rightmost_bit(sort_machine_word::shift_right(sort_bool::false_(), vw1)), times(vn, vn), sort_machine_word::shift_right(sort_bool::false_(), vw1)))));
        result.emplace_back(variable_list({vn, vw1}), exp_aux3n(sort_bool::false_(), vn, vw1), if_(sort_machine_word::equals_zero_word(vw1), most_significant_digit_nat(sort_machine_word::one_word()), exp_aux3n(sort_machine_word::rightmost_bit(sort_machine_word::shift_right(sort_bool::false_(), vw1)), times(vn, vn), sort_machine_word::shift_right(sort_bool::false_(), vw1))));
        result.emplace_back(variable_list({vn, vn1, vw1}), exp_aux4n(sort_bool::true_(), vn, vn1, vw1), exp_auxtruen(vn, div2(vn1), sort_machine_word::shift_right(is_odd(vn1), vw1)));
        result.emplace_back(variable_list({vn, vn1, vw1}), exp_auxtruen(vn, vn1, vw1), if_(equals_zero(vn1), times(vn, exp_aux3n(sort_machine_word::rightmost_bit(vw1), times(vn, vn), vw1)), times(vn, exp_aux4n(sort_machine_word::rightmost_bit(vw1), times(vn, vn), vn1, vw1))));
        result.emplace_back(variable_list({vn, vn1, vw1}), exp_aux4n(sort_bool::false_(), vn, vn1, vw1), exp_auxfalsen(vn, div2(vn1), sort_machine_word::shift_right(is_odd(vn1), vw1)));
        result.emplace_back(variable_list({vn, vn1, vw1}), exp_auxfalsen(vn, vn1, vw1), if_(equals_zero(vn1), exp_aux3n(sort_machine_word::rightmost_bit(vw1), times(vn, vn), vw1), exp_aux4n(sort_machine_word::rightmost_bit(vw1), times(vn, vn), vn1, vw1)));
        result.emplace_back(variable_list({vp, vw1}), exp(vp, most_significant_digit_nat(vw1)), exp_aux3p(sort_machine_word::rightmost_bit(vw1), vp, vw1));
        result.emplace_back(variable_list({vp, vp1, vw1}), exp(vp, concat_digit_nat(vp1, vw1)), exp_aux4p(sort_machine_word::rightmost_bit(vw1), vp, pos2nat(vp1), vw1));
        result.emplace_back(variable_list({vp, vw1}), exp_aux3p(sort_bool::true_(), vp, vw1), if_(sort_machine_word::equals_one_word(vw1), vp, times(vp, exp_aux3p(sort_machine_word::rightmost_bit(sort_machine_word::shift_right(sort_bool::false_(), vw1)), times(vp, vp), sort_machine_word::shift_right(sort_bool::false_(), vw1)))));
        result.emplace_back(variable_list({vp, vw1}), exp_aux3p(sort_bool::false_(), vp, vw1), if_(sort_machine_word::equals_zero_word(vw1), sort_pos::most_significant_digit_pos(sort_machine_word::zero_word()), exp_aux3p(sort_machine_word::rightmost_bit(sort_machine_word::shift_right(sort_bool::false_(), vw1)), times(vp, vp), sort_machine_word::shift_right(sort_bool::false_(), vw1))));
        result.emplace_back(variable_list({vn1, vp, vw1}), exp_aux4p(sort_bool::true_(), vp, vn1, vw1), exp_auxtruep(vp, div2(vn1), sort_machine_word::shift_right(is_odd(vn1), vw1)));
        result.emplace_back(variable_list({vn1, vp, vw1}), exp_auxtruep(vp, vn1, vw1), if_(equals_zero(vn1), times(vp, exp_aux3p(sort_machine_word::rightmost_bit(vw1), times(vp, vp), vw1)), times(vp, exp_aux4p(sort_machine_word::rightmost_bit(vw1), times(vp, vp), vn1, vw1))));
        result.emplace_back(variable_list({vn1, vp, vw1}), exp_aux4p(sort_bool::false_(), vp, vn1, vw1), exp_auxfalsep(vp, div2(vn1), sort_machine_word::shift_right(is_odd(vn1), vw1)));
        result.emplace_back(variable_list({vn1, vp, vw1}), exp_auxfalsep(vp, vn1, vw1), if_(equals_zero(vn1), exp_aux3p(sort_machine_word::rightmost_bit(vw1), times(vp, vp), vw1), exp_aux4p(sort_machine_word::rightmost_bit(vw1), times(vp, vp), vn1, vw1)));
        result.emplace_back(variable_list({vw1, vw2}), div(most_significant_digit_nat(vw1), sort_pos::most_significant_digit_pos(vw2)), most_significant_digit_nat(sort_machine_word::div_pos_word(vw1, vw2)));
        result.emplace_back(variable_list({vp2, vw1, vw2}), div(most_significant_digit_nat(vw1), sort_pos::concat_digit_pos(vp2, vw2)), most_significant_digit_nat(sort_machine_word::zero_word()));
        result.emplace_back(variable_list({vp, vw1}), div(most_significant_digit_nat(vw1), sort_pos::succpos(vp)), div_nat(most_significant_digit_nat(vw1), pos2nat(sort_pos::succpos(vp))));
        result.emplace_back(variable_list({vw1, vw2, vw3}), div(concat_digit_nat(sort_pos::most_significant_digit_pos(vw3), vw1), sort_pos::most_significant_digit_pos(vw2)), if_(sort_machine_word::less_word(vw3, vw2), most_significant_digit_nat(sort_machine_word::div_pos_doubleword(vw3, vw1, vw2)), concat_digit_nat(sort_pos::most_significant_digit_pos(sort_machine_word::div_pos_doubleword_overflow(vw3, vw1, vw2)), sort_machine_word::div_pos_doubleword(vw3, vw1, vw2))));
        result.emplace_back(variable_list({vp1, vw1, vw2, vw3}), div(concat_digit_nat(sort_pos::concat_digit_pos(vp1, vw3), vw1), sort_pos::most_significant_digit_pos(vw2)), div_nat(concat_digit_nat(sort_pos::concat_digit_pos(vp1, vw3), vw1), pos2nat(sort_pos::most_significant_digit_pos(vw2))));
        result.emplace_back(variable_list({vp1, vw1, vw2}), div(concat_digit_nat(sort_pos::succpos(vp1), vw1), sort_pos::most_significant_digit_pos(vw2)), div_nat(concat_digit_nat(sort_pos::succpos(vp1), vw1), pos2nat(sort_pos::most_significant_digit_pos(vw2))));
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2}), div(concat_digit_nat(vp1, vw1), sort_pos::concat_digit_pos(vp2, vw2)), div_nat(concat_digit_nat(vp1, vw1), pos2nat(sort_pos::concat_digit_pos(vp2, vw2))));
        result.emplace_back(variable_list({vp1, vp2, vw1}), div(concat_digit_nat(vp1, vw1), sort_pos::succpos(vp2)), div_nat(concat_digit_nat(vp1, vw1), pos2nat(sort_pos::succpos(vp2))));
        result.emplace_back(variable_list({vn, vp}), div(succ_nat(vn), vp), div_nat(succ_nat(vn), pos2nat(vp)));
        result.emplace_back(variable_list({vw1, vw2}), mod(most_significant_digit_nat(vw1), sort_pos::most_significant_digit_pos(vw2)), most_significant_digit_nat(sort_machine_word::mod_pos_word(vw1, vw2)));
        result.emplace_back(variable_list({vp2, vw1, vw2}), mod(most_significant_digit_nat(vw1), sort_pos::concat_digit_pos(vp2, vw2)), most_significant_digit_nat(vw1));
        result.emplace_back(variable_list({vp, vw1}), mod(most_significant_digit_nat(vw1), sort_pos::succpos(vp)), mod_nat(most_significant_digit_nat(vw1), pos2nat(sort_pos::succpos(vp))));
        result.emplace_back(variable_list({vw1, vw2, vw3}), mod(concat_digit_nat(sort_pos::most_significant_digit_pos(vw3), vw1), sort_pos::most_significant_digit_pos(vw2)), most_significant_digit_nat(sort_machine_word::mod_pos_doubleword(vw3, vw1, vw2)));
        result.emplace_back(variable_list({vp1, vw1, vw2, vw3}), mod(concat_digit_nat(sort_pos::concat_digit_pos(vp1, vw3), vw1), sort_pos::most_significant_digit_pos(vw2)), mod_nat(concat_digit_nat(sort_pos::concat_digit_pos(vp1, vw3), vw1), pos2nat(sort_pos::most_significant_digit_pos(vw2))));
        result.emplace_back(variable_list({vp1, vw1, vw2}), mod(concat_digit_nat(sort_pos::succpos(vp1), vw1), sort_pos::most_significant_digit_pos(vw2)), mod_nat(concat_digit_nat(sort_pos::succpos(vp1), vw1), pos2nat(sort_pos::most_significant_digit_pos(vw2))));
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2}), mod(concat_digit_nat(vp1, vw1), sort_pos::concat_digit_pos(vp2, vw2)), mod_nat(concat_digit_nat(vp1, vw1), pos2nat(sort_pos::concat_digit_pos(vp2, vw2))));
        result.emplace_back(variable_list({vp1, vp2, vw1}), mod(concat_digit_nat(vp1, vw1), sort_pos::succpos(vp2)), mod_nat(concat_digit_nat(vp1, vw1), pos2nat(sort_pos::succpos(vp2))));
        result.emplace_back(variable_list({vn, vp}), mod(succ_nat(vn), vp), mod_nat(succ_nat(vn), pos2nat(vp)));
        result.emplace_back(variable_list({vw1, vw2}), div_nat(most_significant_digit_nat(vw1), most_significant_digit_nat(vw2)), most_significant_digit_nat(sort_machine_word::div_word(vw1, vw2)));
        result.emplace_back(variable_list({vp2, vw1, vw2}), div_nat(most_significant_digit_nat(vw1), concat_digit_nat(vp2, vw2)), most_significant_digit_nat(sort_machine_word::zero_word()));
        result.emplace_back(variable_list({vp1, vw1, vw2}), div_nat(concat_digit_nat(vp1, vw1), most_significant_digit_nat(vw2)), first(divmod_word(concat_digit_nat(vp1, vw1), vw2)));
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2}), div_nat(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw2)), if_(less(pos2nat(vp1), concat_digit_nat(vp2, vw2)), most_significant_digit_nat(div_bold(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw2))), first(divmod_aux(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw2)))));
        result.emplace_back(variable_list({vw1, vw2}), mod_nat(most_significant_digit_nat(vw1), most_significant_digit_nat(vw2)), most_significant_digit_nat(sort_machine_word::mod_word(vw1, vw2)));
        result.emplace_back(variable_list({vp2, vw1, vw2}), mod_nat(most_significant_digit_nat(vw1), concat_digit_nat(vp2, vw2)), most_significant_digit_nat(vw1));
        result.emplace_back(variable_list({vp1, vw1, vw2}), mod_nat(concat_digit_nat(vp1, vw1), most_significant_digit_nat(vw2)), if_(sort_machine_word::equals_zero_word(vw2), concat_digit_nat(vp1, vw1), most_significant_digit_nat(mod_nat_word(concat_digit_nat(vp1, vw1), vw2))));
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2}), mod_nat(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw2)), if_(less(pos2nat(vp1), concat_digit_nat(vp2, vw2)), monus(concat_digit_nat(vp1, vw1), times(concat_digit_nat(vp2, vw2), most_significant_digit_nat(div_bold(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw2))))), last(divmod_aux(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw2)))));
        result.emplace_back(variable_list({vw1, vw2}), mod_nat_word(most_significant_digit_nat(vw1), vw2), sort_machine_word::mod_word(vw1, vw2));
        result.emplace_back(variable_list({vp, vw1, vw2}), mod_nat_word(concat_digit_nat(vp, vw1), vw2), sort_machine_word::mod_doubleword(mod_nat_word(pos2nat(vp), vw2), vw1, vw2));
        result.emplace_back(variable_list({vw1, vw2}), divmod_word(most_significant_digit_nat(vw1), vw2), nnpair(most_significant_digit_nat(sort_machine_word::div_word(vw1, vw2)), most_significant_digit_nat(sort_machine_word::mod_word(vw1, vw2))));
        result.emplace_back(variable_list({vp, vw1, vw2}), divmod_word(concat_digit_nat(vp, vw1), vw2), divmod_word_whr(vw1, vw2, divmod_word(pos2nat(vp), vw2)));
        result.emplace_back(variable_list({vpr, vw1, vw2}), divmod_word_whr(vw1, vw2, vpr), nnpair(if_(equals_zero(first(vpr)), most_significant_digit_nat(sort_machine_word::div_doubleword(msd(last(vpr)), vw1, vw2)), concat_digit_nat(nat2pos(first(vpr)), sort_machine_word::div_doubleword(msd(last(vpr)), vw1, vw2))), most_significant_digit_nat(sort_machine_word::mod_doubleword(msd(last(vpr)), vw1, vw2))));
        result.emplace_back(variable_list({vp2, vw1, vw2}), divmod_aux(most_significant_digit_nat(vw1), concat_digit_nat(vp2, vw2)), nnpair(most_significant_digit_nat(sort_machine_word::zero_word()), most_significant_digit_nat(vw1)));
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2}), divmod_aux(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw2)), divmod_aux_whr1(concat_digit_nat(vp2, vw2), divmod_aux(pos2nat(vp1), concat_digit_nat(vp2, vw2)), vw1));
        result.emplace_back(variable_list({vm, vpr, vw1}), divmod_aux_whr1(vm, vpr, vw1), divmod_aux_whr2(vm, first(vpr), if_(equals_zero(last(vpr)), most_significant_digit_nat(vw1), concat_digit_nat(nat2pos(last(vpr)), vw1))));
        result.emplace_back(variable_list({vm, vn, vn1}), divmod_aux_whr2(vm, vn, vn1), divmod_aux_whr3(vm, vn, vn1, div_bold(vn1, vm)));
        result.emplace_back(variable_list({vm, vn, vn1, vw1}), divmod_aux_whr3(vm, vn, vn1, vw1), nnpair(if_(equals_zero(vn), most_significant_digit_nat(vw1), concat_digit_nat(nat2pos(vn), vw1)), monus(vn1, times(vm, most_significant_digit_nat(vw1)))));
        result.emplace_back(variable_list({vp2, vw1, vw3}), div_bold(most_significant_digit_nat(vw1), concat_digit_nat(vp2, vw3)), sort_machine_word::zero_word());
        result.emplace_back(variable_list({vp1, vp2, vw1, vw3}), div_bold(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw3)), div_bold_whr1(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw3), pos2nat(vp2)));
        result.emplace_back(variable_list({vp1, vp2, vw1, vw2, vw3}), div_bold_whr1(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw3), most_significant_digit_nat(vw2)), div_bold_whr2(pos2nat(vp1), vw1, vw2, vw3));
        result.emplace_back(variable_list({vp, vp1, vp2, vw1, vw2, vw3}), div_bold_whr1(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw3), concat_digit_nat(vp, vw2)), if_(less_equal(concat_digit_nat(vp2, sort_machine_word::zero_word()), pos2nat(vp1)), sort_machine_word::max_word(), div_bold_whr3(concat_digit_nat(vp1, vw1), concat_digit_nat(vp2, vw3), div_bold(pos2nat(vp1), concat_digit_nat(vp, vw2)))));
        result.emplace_back(variable_list({voverflow, vw1, vw2, vw3}), div_bold_whr2(most_significant_digit_nat(voverflow), vw1, vw2, vw3), sort_machine_word::div_double_doubleword(voverflow, vw1, vw2, vw3));
        result.emplace_back(variable_list({voverflow, vp, vw1, vw2, vw3}), div_bold_whr2(concat_digit_nat(vp, voverflow), vw1, vw2, vw3), sort_machine_word::div_triple_doubleword(msd(pos2nat(vp)), voverflow, vw1, vw2, vw3));
        result.emplace_back(variable_list({vm, vn, voverflow}), div_bold_whr3(vn, vm, voverflow), if_(less(vn, times(most_significant_digit_nat(voverflow), vm)), sort_machine_word::pred_word(voverflow), voverflow));
        result.emplace_back(variable_list({vw1}), sqrt(most_significant_digit_nat(vw1)), most_significant_digit_nat(sort_machine_word::sqrt_word(vw1)));
        result.emplace_back(variable_list({vw1, vw2}), sqrt(concat_digit_nat(sort_pos::most_significant_digit_pos(vw1), vw2)), if_(sort_machine_word::equals_max_word(vw1), concat_digit_nat(sort_pos::most_significant_digit_pos(sort_machine_word::zero_word()), sort_machine_word::zero_word()), most_significant_digit_nat(sort_machine_word::sqrt_pos_doubleword(vw1, vw2))));
        result.emplace_back(variable_list({vp, vw1, vw2}), sqrt(concat_digit_nat(sort_pos::concat_digit_pos(vp, vw1), vw2)), sqrt_whr1(concat_digit_nat(sort_pos::concat_digit_pos(vp, vw1), vw2), pos2nat(sort_pos::concat_digit_pos(vp, vw1)), vw2));
        result.emplace_back(variable_list({vp, vw2}), sqrt(concat_digit_nat(sort_pos::succpos(vp), vw2)), sqrt_whr1(concat_digit_nat(sort_pos::succpos(vp), vw2), pos2nat(sort_pos::succpos(vp)), vw2));
        result.emplace_back(variable_list({vn, vw1, vw2}), sqrt_whr1(vn, most_significant_digit_nat(vw1), vw2), most_significant_digit_nat(sort_machine_word::sqrt_doubleword(vw1, vw2)));
        result.emplace_back(variable_list({vn, vp, vw2, vw3}), sqrt_whr1(vn, concat_digit_nat(vp, vw2), vw3), sqrt_whr2(vn, pos2nat(vp), vw2, vw3));
        result.emplace_back(variable_list({vn, vw1, vw2, vw3}), sqrt_whr2(vn, most_significant_digit_nat(vw1), vw2, vw3), if_(sort_machine_word::equals_zero_word(sort_machine_word::sqrt_tripleword_overflow(vw1, vw2, vw3)), most_significant_digit_nat(sort_machine_word::sqrt_tripleword(vw1, vw2, vw3)), concat_digit_nat(sort_pos::most_significant_digit_pos(sort_machine_word::pred_word(sort_machine_word::sqrt_tripleword_overflow(vw1, vw2, vw3))), sort_machine_word::sqrt_tripleword(vw1, vw2, vw3))));
        result.emplace_back(variable_list({vn, vp, vw1, vw2, vw3}), sqrt_whr2(vn, concat_digit_nat(vp, vw1), vw2, vw3), sqrt_whr3(vn, pos2nat(vp), vw1, vw2, vw3));
        result.emplace_back(variable_list({vn, vw1, vw2, vw3, vw4}), sqrt_whr3(vn, most_significant_digit_nat(vw4), vw1, vw2, vw3), if_(sort_machine_word::equals_zero_word(sort_machine_word::sqrt_quadrupleword_overflow(vw4, vw1, vw2, vw3)), most_significant_digit_nat(sort_machine_word::sqrt_quadrupleword(vw4, vw1, vw2, vw3)), concat_digit_nat(sort_pos::most_significant_digit_pos(sort_machine_word::pred_word(sort_machine_word::sqrt_quadrupleword_overflow(vw4, vw1, vw2, vw3))), sort_machine_word::sqrt_quadrupleword(vw4, vw1, vw2, vw3))));
        result.emplace_back(variable_list({vn, vp, vw1, vw2, vw3, vw4}), sqrt_whr3(vn, concat_digit_nat(vp, vw4), vw1, vw2, vw3), first(sqrt_pair(vn)));
        result.emplace_back(variable_list({vw1}), sqrt_pair(most_significant_digit_nat(vw1)), nnpair(most_significant_digit_nat(sort_machine_word::sqrt_word(vw1)), most_significant_digit_nat(sort_machine_word::minus_word(vw1, sort_machine_word::times_word(sort_machine_word::sqrt_word(vw1), sort_machine_word::sqrt_word(vw1))))));
        result.emplace_back(variable_list({vp, vw2}), sqrt_pair(concat_digit_nat(vp, vw2)), sqrt_pair_whr1(concat_digit_nat(vp, vw2), pos2nat(vp), vw2));
        result.emplace_back(variable_list({vn, vw1, vw2}), sqrt_pair_whr1(vn, most_significant_digit_nat(vw1), vw2), sqrt_pair_whr2(vn, most_significant_digit_nat(sort_machine_word::sqrt_doubleword(vw1, vw2))));
        result.emplace_back(variable_list({vn, vp, vw1, vw2}), sqrt_pair_whr1(vn, concat_digit_nat(vp, vw1), vw2), if_(less(pos2nat(vp), concat_digit_nat(sort_pos::most_significant_digit_pos(sort_machine_word::max_word()), sort_machine_word::zero_word())), sqrt_pair_whr2(vn, sqrt(vn)), sqrt_pair_whr3(vw1, vw2, sqrt_pair(pos2nat(vp)))));
        result.emplace_back(variable_list({vn, vn1}), sqrt_pair_whr2(vn, vn1), nnpair(vn1, monus(vn, times(vn1, vn1))));
        result.emplace_back(variable_list({vpr, vw1, vw2}), sqrt_pair_whr3(vw1, vw2, vpr), sqrt_pair_whr4(if_(equals_zero(first(vpr)), most_significant_digit_nat(sort_machine_word::zero_word()), concat_digit_nat(nat2pos(first(vpr)), sort_machine_word::zero_word())), if_(equals_zero(if_(equals_zero(last(vpr)), most_significant_digit_nat(vw1), concat_digit_nat(nat2pos(last(vpr)), vw1))), most_significant_digit_nat(vw2), concat_digit_nat(nat2pos(if_(equals_zero(last(vpr)), most_significant_digit_nat(vw1), concat_digit_nat(nat2pos(last(vpr)), vw1))), vw2))));
        result.emplace_back(variable_list({vn, vn1}), sqrt_pair_whr4(vn, vn1), sqrt_pair_whr5(vn, vn1, div_nat(vn1, plus(vn, vn))));
        result.emplace_back(variable_list({vm, vn, vn1}), sqrt_pair_whr5(vn, vn1, vm), sqrt_pair_whr6(vn, vn1, if_(less(vn1, times(plus(plus(vn, vn), vm), vm)), natpred(vm), vm)));
        result.emplace_back(variable_list({vm, vn, vn1}), sqrt_pair_whr6(vn, vn1, vm), nnpair(plus(vn, vm), monus(vn1, times(plus(plus(vn, vn), vm), vm))));
        return result;
      }

} // namespace mcrl2::data::sort_nat

#endif // MCRL2_DATA_NAT64_H

// Author(s): Maurice Laveaux
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//

#include "cleave.h"

#include "mcrl2/data/parse.h"
#include "mcrl2/data/join.h"
#include "mcrl2/data/replace.h"
#include "mcrl2/data/rewriter.h"
#include "mcrl2/lps/detail/instantiate_global_variables.h"
#include "mcrl2/lps/io.h"
#include "mcrl2/utilities/input_output_output_tool.h"

#include "lpscleave_utility.h"

#include <queue>

namespace mcrl2
{

using lps::stochastic_specification;
using mcrl2::utilities::tools::input_output_output_tool;

class lpscleave_tool : public input_output_output_tool
{
  using super = input_output_output_tool;

public:
  lpscleave_tool() : super(
      "lpscleave",
      "Maurice Laveaux",
      "Cleaves LPSs",
      "Decomposes the data parameters of the linear process specification (LPS) "
      "in INFILE and write the result of the left component to OUTFILE1 and the right"
      "component to OUTFILE2. If INFILE is not present, stdin is used.")
  {}

  bool run() override
  {
    stochastic_specification spec;

    if (input_filename().empty())
    {
      load_lps(spec, std::cin);
    }
    else
    {
      load_lps(spec, input_filename());
    }

    if (m_parameters.empty())
    {
      // Print the parameters and exit
      mCRL2log(log::log_level_t::info) << "Process parameters: ";
      print_names(log::log_level_t::info, spec.process().process_parameters());
      mCRL2log(log::log_level_t::info) << "\n";


      mCRL2log(log::log_level_t::info) << "Number of summands: " << spec.process().summand_count() << "\n";
    }
    else
    {
      // Instantiate the global variables once, so that both components use the same values for them. Otherwise,
      // the tools that are applied to the components each choose a value, and these values need not be the same,
      // for example for global variables that occur in the synchronising actions.
      if (!spec.global_variables().empty())
      {
        mCRL2log(log::log_level_t::verbose) << "Instantiating " << spec.global_variables().size()
                                            << " global variables." << std::endl;
        lps::detail::instantiate_global_variables(spec);
      }

      // Here, we should decide on a good cleaving, but for now the parameters are given by the user.
      auto parameters = project_parameters(spec.process().process_parameters(), m_parameters);

      // Cleave the process, requires the indices to be sorted.
      m_indices.sort();
      m_indices.unique();

      // Compute the projection V.
      auto duplicated = project_parameters(spec.process().process_parameters(), m_duplicated);
      auto left_parameters = parameters + duplicated;

      // Take the complement of the parameters for the projection W.
      parameters = get_other_parameters(spec.process(), parameters);
      auto right_parameters = parameters;

      // Ensure that parameters are unique.
      for (const data::variable& param : duplicated)
      {
        if (std::find(right_parameters.begin(), right_parameters.end(), param) == right_parameters.end())
        {
          right_parameters.push_front(param);
        }
      }

      mCRL2log(log::log_level_t::verbose) << "Left parameters: ";
      print_names(log::log_level_t::verbose, left_parameters);
      mCRL2log(log::log_level_t::verbose) << "\nRight parameters: ";
      print_names(log::log_level_t::verbose, right_parameters);
      mCRL2log(log::log_level_t::verbose) << "\n";

      // Load the invariant.
      data::data_expression invariant;

      if (!m_invariant_filename.empty())
      {
        std::ifstream instream(m_invariant_filename.c_str());

        if (!instream.is_open())
        {
          throw mcrl2::runtime_error("cannot open input file '" + m_invariant_filename + "'");
        }

        mCRL2log(log::log_level_t::verbose) << "parsing input file '" <<  m_invariant_filename << "'..." << std::endl;
        invariant = data::parse_data_expression(instream, spec.process().process_parameters(), spec.data());

        // The invariant strengthens the conditions, which only preserves the behaviour when it holds in every
        // reachable state, so in particular in the initial state.
        check_invariant_in_initial_state(spec, invariant);
      }

      // Split the summands based on disjunctive conditions.
      if (m_split_summands)
      {
        std::vector<lps::stochastic_action_summand> summands;
        for (const lps::stochastic_action_summand& summand : spec.process().action_summands())
        {
          for (const data::data_expression& clause : split_or(summand.condition()))
          {
            summands.emplace_back(summand.summation_variables(), clause, summand.multi_action(), summand.assignments(), summand.distribution());
          }
        }
        
        spec = lps::stochastic_specification(spec.data(), 
          spec.action_labels(), 
          spec.global_variables(), 
          lps::stochastic_linear_process(spec.process().process_parameters(), spec.process().deadlock_summands(), summands), 
          spec.initial_process());
      }

      // The resulting LPSs
      stochastic_specification left_spec;
      stochastic_specification right_spec;
      std::tie(left_spec, right_spec) = cleave(spec, left_parameters, right_parameters, m_indices, invariant, m_action_prefix, m_split_condition, m_split_action, m_merge_heuristic, m_use_next_state);

      // Save the resulting components.
      lps::save_lps(left_spec, output_filename1());
      lps::save_lps(right_spec, output_filename2());
    }

    return true;
  }

protected:
  /// \brief Throws an exception if the invariant does not rewrite to true in the initial state of spec.
  static void check_invariant_in_initial_state(const stochastic_specification& spec, const data::data_expression& invariant)
  {
    data::mutable_map_substitution<> sigma;
    const data::variable_list& parameters = spec.process().process_parameters();
    const data::data_expression_list& values = spec.initial_process().expressions();
    auto value = values.begin();
    for (const data::variable& parameter : parameters)
    {
      sigma[parameter] = *value++;
    }

    data::rewriter rewr(spec.data());
    const data::data_expression initial_invariant = rewr(data::replace_variables(invariant, sigma));
    if (initial_invariant != data::sort_bool::true_())
    {
      throw mcrl2::runtime_error("The invariant does not hold in the initial state, it rewrites to "
                                 + data::pp(initial_invariant) + ".");
    }
  }

  void add_options(utilities::interface_description& desc) override
  {
    super::add_options(desc);

    desc.add_option("parameters", utilities::make_mandatory_argument("PARAMS"), "A comma separated list of PARAMS that are used for the left process of the cleave.", 'p');
    desc.add_option("shared", utilities::make_mandatory_argument("PARAMS"), "A comma separated list of shared PARAMS that occur in both processes of the cleave.", 's');
    desc.add_option("summands", utilities::make_mandatory_argument("INDICES"), "A comma separated list of INDICES of summands where the left process generates the action.", 'l');
    desc.add_option("split-condition", "Enable heuristics to split the condition expression of each summand.", 'c');
    desc.add_option("split-action", "Enable heuristics to split the action expression of each summand, where the indices in INDICES are used as a fallback (if no optimal choice is available).", 'a');
    desc.add_option("split-summands", "Split each summand with a disjunctive condition into one summand per clause", 't');
    desc.add_option("merge-heuristic", "Enable heuristics to merge synchronization indices of summands.", 'm');
    desc.add_option("invariant", utilities::make_mandatory_argument("FILE"), "A FILE which contains a data expression to strengthen the condition expressions.", 'i');
    desc.add_option("use-next-state", "Apply the invariant to the parameter values after the update instead of the current value", 'u');
    desc.add_option("prefix", utilities::make_mandatory_argument("PREFIX"),"Add a prefix to the synchronisation action labels to ensure that do not already occur in the specification", 'f');
  }

  void parse_options(const utilities::command_line_parser& parser) override
  {
    super::parse_options(parser);

    if (parser.options.count("parameters"))
    {
      m_parameters = utilities::split_actions(parser.option_argument("parameters"));
    }

    if (parser.options.count("shared"))
    {
      m_duplicated = utilities::split_actions(parser.option_argument("shared"));
    }

    if (parser.options.count("summands"))
    {
      std::list<std::string> indices = utilities::split_actions(parser.option_argument("summands"));
      for (auto& string : indices)
      {
        m_indices.emplace_back(std::stoul(string));
      }
    }

    if (parser.options.count("invariant"))
    {
      m_invariant_filename = parser.option_argument_as< std::string >("invariant");
    }

    m_use_next_state = parser.options.count("use-next-state") > 0;
    if (m_use_next_state && m_invariant_filename.empty())
    {
      parser.error("The --use-next-state (-u) option requires an invariant file to be passed with --invariant=FILE.");
    }

    if (parser.options.count("prefix"))
    {
      m_action_prefix = parser.option_argument_as< std::string >("prefix");
    }

    m_split_condition = parser.options.count("split-condition") > 0;
    m_split_action = parser.options.count("split-action") > 0;
    m_split_summands = parser.options.count("split-summands") > 0;
    m_merge_heuristic = parser.options.count("merge-heuristic") > 0;
  }

private:
  std::list<std::string> m_parameters;
  std::list<std::string> m_duplicated;
  std::list<std::size_t> m_indices;
  std::string m_invariant_filename;
  std::string m_action_prefix;
  bool m_use_next_state = false;
  bool m_split_condition = false;
  bool m_split_action = false;
  bool m_split_summands = false;
  bool m_merge_heuristic = false;
};

} // namespace mcrl2

int main(int argc, char** argv)
{
  return mcrl2::lpscleave_tool().execute(argc, argv);
}

// Author(s): Jan Friso Groote, Jeroen Keiren, Wieger Wesselink
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file lps2lts.cpp
/// \brief This tool transforms an .lps file into a labelled transition system.
///        Optionally, it can be run with multiple treads.

#include <csignal>
#include <memory>
#include "mcrl2/utilities/input_output_tool.h"
#include "mcrl2/utilities/text_utility.h"
#include "mcrl2/utilities/parallel_tool.h"
#include "mcrl2/data/rewriter_tool.h"
#include "mcrl2/lps/is_stochastic.h"
#include "mcrl2/lts/lts_io.h"
#include "mcrl2/lts/stochastic_lts_builder.h"
#include "mcrl2/lts/state_space_generator.h"

#ifdef MCRL2_USE_CONTROL_FLOW
#include "mcrl2/lps/explorer_control_flow.h"
#endif

using namespace mcrl2;
using utilities::tools::input_output_tool;
using utilities::tools::parallel_tool;
using data::tools::rewriter_tool;

class lps2lts_tool: public parallel_tool<rewriter_tool<input_output_tool>>
{
  using super = parallel_tool<rewriter_tool<input_output_tool>>;

  lps::explorer_options options{};
  lts::lts_type output_format = lts::lts_type::lts_none;
  lps::abortable* current_explorer = nullptr;
  std::set<std::string> multiaction_strings;

#ifdef MCRL2_USE_CONTROL_FLOW
  pbes_system::pbesstategraph_options stategraph_options{};
  bool compute_marking = false;
#endif

  public:
    lps2lts_tool()
      : super("lps2lts",
              "Wieger Wesselink",
              "generates an LTS from an LPS",
              "Transforms the LPS in INFILE and writes a corresponding LTS "
              " to OUTFILE. If OUTFILE is not present or '-' and an output format is specified, stdout is used. "
              "If INFILE is not present or '-', stdin is used."
             )
    {}

    void add_options(utilities::interface_description& desc) override
    {
      super::add_options(desc);
      desc.add_hidden_option("global-cache", "use a global cache");
      desc.add_hidden_option("no-remove-unused-rewrite-rules", "do not remove unused rewrite rules. ", 'u');
      desc.add_hidden_option("no-one-point-rule-rewrite", "do not apply the one point rule rewriter");
      desc.add_hidden_option("no-replace-constants-by-variables", "do not move constant expressions to a substitution");
      desc.add_option("no-probability-checking", "do not check if probabilities in stochastic specifications have sensible values");
      desc.add_hidden_option("dfs-recursive", "use recursive depth first search for divergence detection");
      desc.add_option("cached", "use enumeration caching techniques to speed up state space generation. ");
      desc.add_option("project", "use read/write projections ");
#ifdef MCRL2_USE_CONTROL_FLOW
      desc.add_option("control-flow", "use control flow based summand pruning");
#endif
      desc.add_option("todo-max", utilities::make_mandatory_argument("NUM"),
                 "keep at most NUM states in the todo list; this option is only relevant for "
                 "highway search, where NUM is the maximum number of states per level per thread. ");
      desc.add_option("nondeterminism", "report nondeterministic states, i.e. states with outgoing transitions"
                 " with the same label to different states. The flag --trace can be used to generate traces to these nondeterministic states.", 'n');
      desc.add_option("deadlock", "report deadlocks (i.e. states with no outgoing transitions). "
                 "The flag --trace can be used to generate traces to these deadlocks.", 'D');
      desc.add_option("divergence",
                   "report divergences (i.e. states with a tau loop). "
                   "The algorithm to detect divergences is linear for every state, "
                   "so state space exploration becomes quadratic with this option enabled."
                   "The flag --trace can be used to generate traces to these divergences.", 'F');
      desc.add_option("action",
        utilities::make_mandatory_argument("NAMES"),
        "report actions in the transition system that occur in the "
        "comma-separated list of action names NAMES; the name tau reports internal transitions. "
        "The flag --trace can be used to generate traces to these actions.",
        'a');
      desc.add_option("multiaction",
        utilities::make_mandatory_argument("MULTIACTIONS"),
        "report transitions labelled with one of the multi-actions in the comma-separated list "
        "MULTIACTIONS, e.g. 'a(1),b|c(true)'. Works like --action, except that multi-actions "
        "are matched exactly, including data parameters but ignoring time. The flag --trace can be used "
        "to generate traces to these multi-actions.",
        'm');
      desc.add_hidden_option("error-trace",
                 "if an error occurs during exploration, save a trace to the state that could "
                 "not be explored.");
      desc.add_option("trace",
        utilities::make_optional_argument("NUM", std::to_string(std::numeric_limits<std::size_t>::max())),
        "write a trace to states that are reported using one of the flags "
        "--action, --deadlock, --divergence, --multiaction or --nondeterminism. "
        "Each of these checks writes at most NUM traces; --action and --multiaction count as one check. "
        "State space generation stops as soon as one check has written NUM traces, so with several "
        "checks more than NUM traces can be written in total. If NUM is not supplied"
        " the number of traces is not limited. "
        "For each trace a unique file with extension .trc (trace) "
        "will be created containing a shortest trace starting from the initial state. "
        "The traces can be pretty printed and converted to other formats using tracepp. "
        "There is no guarantee that the traces are fully contained in the partial state space.",
        't');
      desc.add_option("max", utilities::make_mandatory_argument("NUM"), "explore at most NUM states", 'l');
      desc.add_option("confluence", utilities::make_optional_argument("NAME", "ctau"),
                 "apply prioritization of transitions with the action label NAME (default 'ctau'). "
                 "To give priority "
                 "to tau use the flag -ctau. Only if the linear process is tau-confluent, the generated "
                 "state space is branching bisimilar to the state space of the lps. The generation "
                 "algorithm that is used does not require the linear process to be tau convergent. ", 'c');
      desc.add_option("out", utilities::make_mandatory_argument("FORMAT"), "save the output in the specified FORMAT. ", 'o');
      desc.add_option("tau",
        utilities::make_mandatory_argument("NAMES"),
        "consider actions that occur in the comma-separated list of action names "
        "NAMES to be internal when checking for divergences; requires --divergence. "
        "These actions are then also hidden for --action and --multiaction: they are left out "
        "of a multi-action before it is checked, and a multi-action that consists of such "
        "actions only counts as tau. Reported transitions and traces show the original "
        "multi-actions. The actions to detect must not be hidden.");
      desc.add_option("strategy", utilities::make_enum_argument<lps::exploration_strategy>("NAME")
                   .add_value_short(lps::exploration_strategy::es_breadth, "b", true)
                   .add_value_short(lps::exploration_strategy::es_depth, "d")
                   .add_value_short(lps::exploration_strategy::es_highway, "h")
        , "explore the state space using strategy NAME:"
        , 's');
      desc.add_option("suppress","in verbose mode, do not print progress messages indicating the number of visited states and transitions.");
      desc.add_option("save-at-end", "delay saving of the generated LTS until the end. "
                 "This option only applies to .aut and .lts files, which are by default saved on the fly.");
      desc.add_option("no-info", "do not add state label information to OUTFILE. This option only applies to .lts files.");

#ifdef MCRL2_PREPROCESS
      desc.add_option("preprocess","apply some preprocessing, which sometimes benefits.");
      desc.add_option("mcrl2file", utilities::make_mandatory_argument<std::string>("FILE"), "A .mcrl2 file");
#endif

#ifdef MCRL2_USE_CONTROL_FLOW
      //--- stategraph options ---//
      desc.add_hidden_option("no-simplify", "do not simplify the PBES during reduction (works only in combination with -g)");
      desc.add_hidden_option("disable-cache-marking-updates", "disable caching of rewriter calls in marking updates");
      desc.add_option("compute-marking", "compute the marking of the control flow graph");
      desc.add_option("marking-algorithm", utilities::make_optional_argument("NAME", "0"), "specifies the algorithm that is used for the marking computation 0 (default), 1 or 2. In certain cases this choice can have a significant impact on the performance.");
      desc.add_hidden_option("use-alternative-lcfp-criterion", "use an alternative criterion for local control flow parameter computation");
      desc.add_hidden_option("use-alternative-gcfp-relation", "use an alternative global control flow parameter relation");
      desc.add_hidden_option("use-alternative-gcfp-consistency", "use an alternative global control flow parameter consistency");
#endif
    }

    // Parses the multi-actions of --multiaction.
    void parse_multiactions(const data::data_specification& dataspec, const process::action_label_list& action_labels)
    {
      for (const std::string& s: multiaction_strings)
      {
        try
        {
          options.multiactions_to_detect.insert(mcrl2::lps::parse_multi_action(s, action_labels, dataspec));
        }
        catch (mcrl2::runtime_error& e)
        {
          throw mcrl2::runtime_error(std::string("Multi-action ") + s + " does not exist: " + e.what());
        }
        mCRL2log(log::log_level_t::verbose) << "Checking for action \"" << s << "\"\n";
      }
    }

    // Returns true if name is tau or the name of one of the action labels.
    static bool is_declared(const core::identifier_string& name, const process::action_label_list& action_labels)
    {
      return std::string(name) == "tau"
             || std::any_of(action_labels.begin(),
               action_labels.end(),
               [&](const process::action_label& label) { return label.name() == name; });
    }

    // Checks that the names of --tau and --action are declared, and that the actions of --action and
    // --multiaction are not hidden by --tau, as a hidden action can never be detected.
    void check_actions(const process::action_label_list& action_labels) const
    {
      using utilities::detail::contains;
      for (const core::identifier_string& name: options.actions_internal_for_divergencies)
      {
        if (std::string(name) == "tau")
        {
          throw mcrl2::runtime_error("Action tau cannot be given to --tau, because it is always hidden.");
        }
        if (!is_declared(name, action_labels))
        {
          throw mcrl2::runtime_error("Action label " + core::pp(name) + " is not declared.");
        }
      }
      for (const core::identifier_string& name: options.action_names_to_detect)
      {
        if (!is_declared(name, action_labels))
        {
          throw mcrl2::runtime_error("Action label " + core::pp(name) + " is not declared.");
        }
        if (contains(options.actions_internal_for_divergencies, name))
        {
          throw mcrl2::runtime_error(
            "Action " + core::pp(name) + " cannot be detected, because it is hidden by --tau.");
        }
        mCRL2log(log::log_level_t::verbose) << "Checking for action " << name << "\n";
      }
      for (const lps::multi_action& a: options.multiactions_to_detect)
      {
        for (const process::action& a_i: a.actions())
        {
          if (contains(options.actions_internal_for_divergencies, a_i.label().name()))
          {
            throw mcrl2::runtime_error("Multi-action " + lps::pp(a) + " cannot be detected, because "
                                       + core::pp(a_i.label().name()) + " is hidden by --tau.");
          }
        }
      }
    }

    void parse_options(const utilities::command_line_parser& parser) override
    {
      super::parse_options(parser);
      options.save_at_end                           = parser.has_option("save-at-end");
      options.cached                                = parser.has_option("cached");
      options.global_cache                          = parser.has_option("global-cache");
      options.confluence                            = parser.has_option("confluence");
      options.use_projections                       = parser.has_option("project");
#ifdef MCRL2_USE_CONTROL_FLOW
      options.use_control_flow                      = parser.has_option("control-flow");
#endif
      options.one_point_rule_rewrite                = !parser.has_option("no-one-point-rule-rewrite");
      options.remove_unused_rewrite_rules           = !parser.has_option("no-remove-unused-rewrite-rules");
      options.replace_constants_by_variables        = !parser.has_option("no-replace-constants-by-variables");
      options.check_probabilities                   = !parser.has_option("no-probability-checking");
      options.detect_deadlock                       = parser.has_option("deadlock");
      options.detect_nondeterminism                 = parser.has_option("nondeterminism");
      options.detect_divergence                     = parser.has_option("divergence");
      options.save_error_trace                      = parser.has_option("error-trace");
      options.suppress_progress_messages            = parser.has_option("suppress");
      options.dfs_recursive                         = parser.has_option("dfs-recursive");
      options.discard_lts_state_labels              = parser.has_option("no-info");
      options.search_strategy = parser.option_argument_as<lps::exploration_strategy>("strategy");
      options.number_of_threads = number_of_threads();
      bool to_stdout = output_filename().empty() || output_filename() == "-";
      // highway search
      if (parser.has_option("todo-max"))
      {
        options.highway_todo_max = parser.option_argument_as<std::size_t>("todo-max");
      }
      if (options.search_strategy == lps::exploration_strategy::es_highway && !parser.has_option("todo-max"))
      {
        parser.error("Search strategy 'highway' requires that the option todo-max is set.");
      }
      if (options.search_strategy != lps::exploration_strategy::es_highway && parser.has_option("todo-max"))
      {
        parser.error("Option 'todo-max' can only be used in combination with highway search.");
      }

      if (parser.has_option("out"))
      {
        output_format = lts::detail::parse_format(parser.option_argument("out"));
        if (output_format == lts::lts_type::lts_none)
        {
          parser.error("Format '" + parser.option_argument("out") + "' is not recognised.");
        }
      }

      if (output_format == lts::lts_type::lts_none && !to_stdout)
      {
        output_format = lts::detail::guess_format(output_filename());
        if (output_format == lts::lts_type::lts_none)
        {
          mCRL2log(log::log_level_t::warning) << "No output format set or detected; using default (lts)." << std::endl;
          output_format = lts::lts_type::lts_lts;
        }
      }

      if (parser.has_option("action"))
      {
        for (const std::string& s: utilities::split_actions(parser.option_argument("action")))
        {
          options.action_names_to_detect.insert(core::identifier_string(s));
        }
      }

      if (parser.has_option("multiaction"))
      {
        std::list<std::string> actions = utilities::split_actions(parser.option_argument("multiaction"));
        multiaction_strings.insert(actions.begin(), actions.end());
      }

      if (parser.has_option("trace"))
      {
        options.generate_traces = true;
        options.max_traces = parser.option_argument_as<std::size_t>("trace");
      }

      if (parser.options.count("max"))
      {
        options.max_states = parser.option_argument_as<std::size_t>("max");
      }

      if (parser.has_option("tau"))
      {
        if (!parser.has_option("divergence"))
        {
          parser.error("Option --tau requires the option --divergence.");
        }
        std::list<std::string> actions = utilities::split_actions(parser.option_argument("tau"));
        for (const std::string& s: actions)
        {
          options.actions_internal_for_divergencies.insert(core::identifier_string(s));
        }
      }

      if (parser.has_option("confluence"))
      {
        options.confluence_action = parser.option_argument("confluence");
      }

      if (2 < parser.arguments.size())
      {
        parser.error("Too many file arguments.");
      }

      options.rewrite_strategy = rewrite_strategy();

      if (options.save_at_end && (output_format != lts::lts_type::lts_aut && output_format != lts::lts_type::lts_lts))
      {
        parser.error("Option '--save-at-end' requires that the output is in .aut or .lts format.");
      }

      if (output_format == lts::lts_type::lts_aut && to_stdout && !options.save_at_end)
      {
        // The aut file contains the total number of states and transition in the header.
        // We cannot stream it to an output stream which does not support seeking as we do not know this beforehand.
        parser.error("The .aut output format requires option '--save-at-end' to be set for stdout.");
      }

      if (options.discard_lts_state_labels && (to_stdout || output_format != lts::lts_type::lts_lts))
      {
        parser.error("Option '--no-info' requires that the output is in .lts format.");
      }
      if (options.number_of_threads>1)
      {
         if (options.save_error_trace)
         {
           parser.error("Option 'error-trace' can only be used in single thread mode.");
         }
         if (options.generate_traces)
         {
           parser.error("Option 'trace' can only be used in single thread mode.");
         }
         if (options.detect_divergence)
         {
           parser.error("Option 'divergence' can only be used in single thread mode.");
         }
      }

      options.rewrite_actions = output_format != lts::lts_type::lts_none || options.save_error_trace
                                || options.generate_traces || !options.action_names_to_detect.empty()
                                || !multiaction_strings.empty();

      if (parser.has_option("project") && (parser.has_option("cached") || parser.has_option("global-cache")))
      {
        parser.error("Option --project cannot be combined with --cached or --global-cache.");
      }

#ifdef MCRL2_USE_CONTROL_FLOW
      stategraph_options.rewrite_strategy = mcrl2::data::rewrite_strategy::jitty; // The stategraph algorithm constructs its own rewriter.
      stategraph_options.simplify = !parser.has_option("no-simplify");
      stategraph_options.use_global_variant = false;
      stategraph_options.print_influence_graph = false;
      stategraph_options.cache_marking_updates = !parser.has_option("disable-cache-marking-updates");
      compute_marking = parser.has_option("compute-marking");
      stategraph_options.marking_algorithm = parser.option_argument_as<int>("marking-algorithm");
      if (stategraph_options.marking_algorithm < 0 || stategraph_options.marking_algorithm > 2)
      {
        throw mcrl2::runtime_error("invalid value for marking-algorithm!");
      }
      stategraph_options.use_alternative_lcfp_criterion = parser.has_option("use-alternative-lcfp-criterion");
      stategraph_options.use_alternative_gcfp_relation = parser.has_option("use-alternative-gcfp-relation");
      stategraph_options.use_alternative_gcfp_consistency = parser.has_option("use-alternative-gcfp-consistency");
      stategraph_options.timer = &timer();
#endif
    }

    template <bool Stochastic, bool Timed, typename Specification, typename LTSBuilder>
    bool generate_state_space(const Specification& lpsspec,
                              LTSBuilder& builder
#ifdef MCRL2_USE_CONTROL_FLOW
                              , const pbes_system::pbesstategraph_options& stategraph_options = {}
                              , bool compute_marking = false
#endif
                             )
    {
      data::rewriter rewr = lps::construct_rewriter(lpsspec,
        options.rewrite_strategy,
        options.remove_unused_rewrite_rules,
        lps::find_function_symbols(options.multiactions_to_detect));
      lps::explorer<Stochastic, Timed, Specification> explorer(lpsspec,
                                                               options,
                                                               rewr
#ifdef MCRL2_USE_CONTROL_FLOW
                                                               , stategraph_options
                                                               , compute_marking
#endif
      );
      lts::state_space_generator<Stochastic, Timed, Specification> generator(lpsspec, options, explorer);
      current_explorer = &generator.explorer;
      
      bool result = generator.explore(builder);
      builder.save(output_filename());
      return result;
    }

    bool run() override
    {
      mCRL2log(log::log_level_t::debug) << options << std::endl;
      options.trace_prefix = input_filename();
      lps::stochastic_specification stochastic_lpsspec;
      lps::load_lps(stochastic_lpsspec, input_filename());
      parse_multiactions(stochastic_lpsspec.data(), stochastic_lpsspec.action_labels());
      check_actions(stochastic_lpsspec.action_labels());
      bool is_timed = stochastic_lpsspec.process().has_time();
      bool result = true;

      if (lps::is_stochastic(stochastic_lpsspec))
      {
        if (options.use_projections) {
            options.use_projections = false;
            mCRL2log(log::log_level_t::warning) << "Projections are currently not supported for stochastic specifications. "
                                   << "Projections have been disabled.\n";
        }
        if (options.confluence)
        {
          options.confluence = false;
          mCRL2log(log::log_level_t::warning) << "Confluence reduction is currently not supported for stochastic "
                                              << "specifications. It has been disabled.\n";
        }

        auto builder = create_stochastic_lts_builder(stochastic_lpsspec, options, output_format);
        if (is_timed)
        {
          result = generate_state_space<true, true>(stochastic_lpsspec, *builder);
        }
        else
        {
          result = generate_state_space<true, false>(stochastic_lpsspec, *builder);
        }
      }
      else
      {
        lps::specification lpsspec = lps::remove_stochastic_operators(stochastic_lpsspec);
        auto builder = create_lts_builder(lpsspec, options, output_format, output_filename());
        if (is_timed)
        {
          result = generate_state_space<false, true>(
            lpsspec,
            *builder
#ifdef MCRL2_USE_CONTROL_FLOW
            , stategraph_options
            , compute_marking
#endif
          );
        }
        else
        {
          result = generate_state_space<false, false>(
            lpsspec,
            *builder
#ifdef MCRL2_USE_CONTROL_FLOW
            , stategraph_options
            , compute_marking
#endif
          );
        }
      }

      return result;
    }

    void abort()
    {
      current_explorer->abort();
    }
};

std::unique_ptr<lps2lts_tool> tool_instance;

static void premature_termination_handler(int)
{
  // Reset signal handlers.
  signal(SIGABRT, nullptr);
  signal(SIGINT, nullptr);
  tool_instance->abort();
}

int main(int argc, char** argv)
{
  tool_instance = std::make_unique<lps2lts_tool>();
  signal(SIGABRT, premature_termination_handler);
  signal(SIGINT, premature_termination_handler); // At ^C invoke the termination handler.
  return tool_instance->execute(argc, argv);
}

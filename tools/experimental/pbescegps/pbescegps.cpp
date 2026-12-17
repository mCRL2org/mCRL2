// Author(s): Jore Booy
// Copyright: see the accompanying file COPYING or copy at
// https://github.com/mCRL2org/mCRL2/blob/master/COPYING
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
/// \file pbescegps.cpp

#include "mcrl2/pbes/tools/pbescegps.h"
#include "mcrl2/data/rewriter_tool.h"
#include "mcrl2/pbes/pbes_input_tool.h"
#include "mcrl2/pbes/pbes_rewriter_tool.h"
#include "mcrl2/utilities/command_line_interface.h"
#include "mcrl2/utilities/input_tool.h"
#include "mcrl2/utilities/parallel_tool.h"

using namespace mcrl2;
using namespace mcrl2::log;
using namespace mcrl2::pbes_system;
using namespace mcrl2::core;
using namespace mcrl2::utilities;
using namespace mcrl2::utilities::tools;
using data::tools::rewriter_tool;
using pbes_system::tools::pbes_input_tool;
using pbes_system::tools::pbes_rewriter_tool;

#ifdef MCRL2_ENABLE_SYLVAN
#include <exception>
#include <lace.h>

namespace mcrl2::pbes_system
{

struct pbescegps_lazy_task_args
{
  const std::string* input_filename;
  const utilities::file_format* input_format;
  const pbescegps_options* options;
  bool result;
  std::exception_ptr error;
};

TASK_DECL_1(bool, pbescegps_lazy_task, pbescegps_lazy_task_args*);
#define pbescegps_lazy_task(a) RUN(pbescegps_lazy_task, a)

// Runs load + CEGAR on a Lace worker so all aterm reference variables stay on
// one thread.
TASK_IMPL_1(bool, pbescegps_lazy_task, pbescegps_lazy_task_args*, args)
{
  try
  {
    pbes p;
    load_pbes(p, *args->input_filename, *args->input_format);
    pbes_system::algorithms::normalize(p);
    pbescegps_iterator iterator;
    args->result = iterator.run_cegps_algorithm(p, *args->options);
  }
  catch (...)
  {
    args->error = std::current_exception();
  }
  return true;
}

bool pbescegps_lazy(const std::string& input_filename,
  const utilities::file_format& input_format,
  const pbescegps_options& options)
{
  const pbessolvesymbolic_settings settings
    = parse_solve_symbolic_args(options.solve_symbolic_args, options.rewrite_strategy);
  detail::sylvan_runtime runtime(settings.runtime.threads.value_or(options.number_of_threads),
    settings.runtime.memory_limit,
    settings.runtime.initial_ratio,
    settings.runtime.table_ratio,
    settings.runtime.lace_dqsize,
    settings.runtime.lace_stacksize);
  pbescegps_lazy_task_args args{.input_filename = &input_filename,
    .input_format = &input_format,
    .options = &options,
    .result = false,
    .error = nullptr};
  std::optional<mcrl2::log::scoped_reporting_level> reporting_level_scope;
  if (mcrl2::log::logger::get_reporting_level() > mcrl2::log::log_level_t::verbose)
  {
    reporting_level_scope.emplace(mcrl2::log::log_level_t::verbose);
  }
  pbescegps_lazy_task(&args);
  reporting_level_scope.reset();
  if (args.error)
  {
    std::rethrow_exception(args.error);
  }
  return args.result;
}

} // namespace mcrl2::pbes_system
#endif

class pbescegps_tool : public parallel_tool<pbes_input_tool<pbes_rewriter_tool<rewriter_tool<input_tool>>>>
{
protected:
  using super = parallel_tool<pbes_input_tool<pbes_rewriter_tool<rewriter_tool<input_tool>>>>;

  pbescegps_options m_options;

  void parse_options(const command_line_parser& parser) override
  {
    super::parse_options(parser);
    m_options.init_control_flow = parser.has_option("init-cfp");
    m_options.instantiate_infinite_quantifier_guards = parser.has_option("instantiate-infinite-quantifier-guards");
    m_options.rules_ideal = parser.has_option("rules-ideal");
    m_options.solve_symbolic = parser.has_option("solve-symbolic-args");
    m_options.solve_symbolic_lazy = parser.has_option("symbolic-structure-graph-lazy");
    m_options.stategraph = parser.has_option("stategraph");
    m_options.no_constelm = parser.has_option("no-constelm");
    m_options.remove_unused_rewrite_rules = !parser.has_option("no-remove-unused-rewrite-rules");
    m_options.solve_symbolic_args = parser.option_argument_as<std::string>("solve-symbolic-args");
    if (parser.has_option("long-strategy"))
    {
      m_options.optimization = parser.option_argument_as<partial_solve_strategy>("long-strategy");
    }
    else
    {
      m_options.optimization = partial_solve_strategy_from_short(parser.option_argument_as<int>("optimization"));
    }
    m_options.number_of_threads = number_of_threads();
    m_options.initial_state_file = parser.option_argument_as<std::string>("initial-state");
    m_options.ruling_file = parser.option_argument("ruling");
    m_options.minimum_ruling_strength = parser.option_argument_as<double>("minimum-ruling-strength");

    m_options.var_choice = parser.option_argument_as<var_choice_strategy>("var-choice");
  }

  void add_options(interface_description& desc) override
  {
    super::add_options(desc);
    desc.add_option("init-cfp", "Use the (global) control flow parameters as initial parameters.", 'c');
    desc.add_option("rules-ideal",
      "Enforce the order-ideal invariant: if a gate parameter is abstracted, "
      "all data parameters it rules must also be abstracted.");
    desc.add_option("instantiate-infinite-quantifier-guards",
      "Do not abstract parameters that occur in the guards of predicate variable instances in the scope of an "
      "infinite quantifier, to prevent infinitely many vertices in the structure graph.",
      'g');
    desc.add_option("stategraph", "Use stategraph for each under and overapproximation.");
    desc.add_hidden_option("no-constelm",
      "Do not apply constelm to the under- and overapproximations. Pareto elimination (parelm) is still applied. "
      "This is a debugging option.");
    desc.add_hidden_option("no-remove-unused-rewrite-rules",
      "Do not remove unused rewrite rules. This is a debugging option.",
      'u');
    desc.add_option("optimization",
      utilities::make_enum_argument<int>("STRATEGY")
        .add_value_desc(0, "No on-the-fly solving is applied", true)
        .add_value_desc(1, "Propagate solved equations using an attractor.")
        .add_value_desc(2, "Detect winning loops.")
        .add_value_desc(3, "Solve subgames using a fatal attractor.")
        .add_value_desc(4, "Solve subgames using the solver."),
      "Use optimization STRATEGY while solving approximations. Strategies 1-4 periodically apply on-the-fly "
      "solving, which may lead to early termination.",
      's');
    desc.add_hidden_option("long-strategy",
      utilities::make_enum_argument<partial_solve_strategy>("STRATEGY")
        .add_value_desc(partial_solve_strategy::no_optimisation, "Do not apply any optimizations.")
        .add_value_desc(partial_solve_strategy::remove_self_loops, "Remove self loops.")
        .add_value_desc(partial_solve_strategy::propagate_solved_equations_using_substitution,
          "Propagate solved equations using substitution.")
        .add_value_desc(partial_solve_strategy::propagate_solved_equations_using_attractor,
          "Propagate solved equations using an attractor.")
        .add_value_desc(partial_solve_strategy::detect_winning_loops_using_fatal_attractor,
          "Detect winning loops using a fatal attractor.")
        .add_value_desc(partial_solve_strategy::solve_subgames_using_fatal_attractor_local,
          "Solve subgames using a fatal attractor (local version).")
        .add_value_desc(partial_solve_strategy::solve_subgames_using_fatal_attractor_original,
          "Solve subgames using a fatal attractor (original version).")
        .add_value_desc(partial_solve_strategy::solve_subgames_using_solver, "Solve subgames using the solver.")
        .add_value_desc(partial_solve_strategy::detect_winning_loops_original,
          "Detect winning loops (original version)."),
      "use strategy STRATEGY (N.B. This is a developer option that overrides --optimization)",
      'l');
    desc.add_option("solve-symbolic-args",
      utilities::make_optional_argument("STR", ""),
      "Solve the PBES symbolically using the following arguments. Without "
      "--symbolic-structure-graph-lazy they are passed verbatim to pbessolvesymbolic; the outer -r/--rewriter option "
      "is not forwarded there, so the rewriter for the symbolic solver must be set here explicitly (e.g. -rjittyc); it "
      "defaults to the rewriter of pbessolvesymbolic itself. With --symbolic-structure-graph-lazy the same arguments "
      "are parsed in-process instead: they configure the in-process symbolic solver, the outer -r/--rewriter is their "
      "default, --threads sets the number of Lace workers, and options that only a spawned pbessolvesymbolic can act "
      "on (--file, --evidence-file, --structure-graph-*, --info) are rejected.");
    desc.add_option("symbolic-structure-graph-lazy",
      "Solve each approximation in-process (one Sylvan runtime for the whole run) and let refinement "
      "lazily query the symbolic winning region instead of materialising a structure graph. This is the "
      "in-process symbolic refinement mode. It does not spawn pbessolvesymbolic; --solve-symbolic-args are "
      "parsed in-process instead, where options that only a spawned pbessolvesymbolic can act on are rejected. ");
    desc.add_option("var-choice",
      utilities::make_enum_argument<var_choice_strategy>("STRATEGY")
        .add_value_desc(var_choice_strategy::lhs, "The variable order of the left-hand side of the equation.", true)
        .add_value_desc(var_choice_strategy::rhs, "The variable order of the right-hand side of the equation.")
        .add_value_desc(var_choice_strategy::count,
          "The free variable that occurs most often (excluding data expressions in predicate variable "
          "instantiations).")
        .add_value_desc(var_choice_strategy::all, "Un-abstract all variables that occur on iteration.")
        .add_value_desc(var_choice_strategy::ruling,
          "Prioritize based on the ruled-by ordering: pick the variable that rules the most others."),
      "Choose the method of choosing a variable on iteration.");
    desc.add_option("minimum-ruling-strength",
      utilities::make_optional_argument("PERCENT", "0"),
      "Require a ruler to guard at least this percentage of a parameter's changes before adding a ruling edge. "
      "The value must be between 0 and 100; the default is 0.");
    desc.add_option("initial-state",
      utilities::make_mandatory_argument("FILE"),
      "Read the initial set of abstracted parameters from FILE instead of abstracting all parameters. FILE contains "
      "one line per equation as printed by the tool, e.g. 'Abstracted parameters for X0: value_ValueBool57 "
      "value_ValueReal5'. Lines can also use parameter indices instead of names, and equations that are not mentioned "
      "in FILE are not abstracted.",
      'a');
    desc.add_hidden_option("ruling",
      utilities::make_optional_argument("FILE", ""),
      "save the ruling relation in text format");
  }

public:
  pbescegps_tool()
    : super("pbescegps",
        "Jore Booy",
        "Iteratively solve PBES by under- and overapproximating relevant parameters.",
        "Reads a file containing a PBES. If OUTFILE "
        "is not present, standard output is used. If INFILE is not present, standard input is used.")
  {}

  bool run() override
  {
    mCRL2log(log::log_level_t::verbose) << "pbescegps parameters:" << std::endl;
    mCRL2log(log::log_level_t::verbose) << "  input file:         " << m_input_filename << std::endl;

    m_options.rewrite_strategy = rewrite_strategy();
#ifdef MCRL2_ENABLE_SYLVAN
    if (m_options.solve_symbolic_lazy)
    {
      const bool result = pbescegps_lazy(input_filename(), pbes_input_format(), m_options);
      mCRL2log(log::log_level_t::info) << (result ? "true" : "false") << std::endl;
      return true;
    }
#endif
    pbescegps(input_filename(), pbes_input_format(), m_options);

    return true;
  }
};

int main(int argc, char* argv[])
{
  return pbescegps_tool().execute(argc, argv);
}

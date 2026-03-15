#include <benchmark/benchmark.h>

#include "../src/Parser.h"
#include "../src/solvers/BFSSolver.h"
#include "../src/state/Simple2x2State.h"


// Replace this with your real generator
static Simple2x2State generate_problem(int difficulty) {
    switch (difficulty) {
        case 3:
            return CubeParser::parse("GROBYWGOBRYWYWBRGOYWBROG");
    }
    Simple2x2State s = CubeParser::parse("YYROBYBWBGRWWGBYOOGOGRWR");

    return s;
}

static void basic_generator_BFS(benchmark::State& state) {
    const int difficulty = state.range(0);

    // Generate once per benchmark run (NOT per iteration)
    const Simple2x2State base_problem = generate_problem(difficulty);

    for (auto _ : state)
    {
        Simple2x2State problem = base_problem;  // copy
        BFSSolver<SimpleMoveGenerator> solver;

        auto result = solver.solve(problem);

        benchmark::DoNotOptimize(result);
    }
}

BENCHMARK(basic_generator_BFS)
    ->Arg(3)
    // ->Arg(8)
    ->Arg(9)
;

static void smart_generator_BFS(benchmark::State& state) {
    const int difficulty = state.range(0);

    // Generate once per benchmark run (NOT per iteration)
    const Simple2x2State base_problem = generate_problem(difficulty);

    for (auto _ : state)
    {
        Simple2x2State problem = base_problem;  // copy
        BFSSolver<SmartMoveGenerator> solver;

        auto result = solver.solve(problem);

        benchmark::DoNotOptimize(result);
    }
}

BENCHMARK(smart_generator_BFS)
    ->Arg(3)
    // ->Arg(8)
    ->Arg(9);

BENCHMARK_MAIN();
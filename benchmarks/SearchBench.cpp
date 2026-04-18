#include <benchmark/benchmark.h>

#include "../src/Parser.h"
#include "../src/solvers/BFSSolver.h"
#include "../src/state/State2.h"


// Replace this with your real generator
static State2 generate_problem(int difficulty) {
    switch (difficulty) {
        case 3:
            return CubeParser::parse("GROBYWGOBRYWYWBRGOYWBROG");
    }
    State2 s = CubeParser::parse("YYROBYBWBGRWWGBYOOGOGRWR");

    return s;
}


static void simple_gen_simple_state(benchmark::State& state) {
    const int difficulty = state.range(0);

    const State2 base_problem = generate_problem(difficulty);

    for (auto _ : state) {
        State2 problem = base_problem;  // copy
        BFSSolver<SimpleMoveGenerator<State2>> solver;

        auto result = solver.solve(problem);

        benchmark::DoNotOptimize(result);
    }
}

BENCHMARK(simple_gen_simple_state)
    ->Arg(3)
    // ->Arg(8)
    ->Arg(9)
;

static void smart_gen_simple_state(benchmark::State& state) {
    const int difficulty = state.range(0);

    const State2 base_problem = generate_problem(difficulty);

    for (auto _ : state) {
        State2 problem = base_problem;  // copy
        BFSSolver<SmartMoveGenerator<State2>> solver;

        auto result = solver.solve(problem);

        benchmark::DoNotOptimize(result);
    }
}

BENCHMARK(smart_gen_simple_state)
    ->Arg(3)
    // ->Arg(8)
    ->Arg(9);


static void simple_gen_smart_state(benchmark::State& state) {
    const int difficulty = state.range(0);

    auto problem = generate_problem(difficulty);
    problem.normalize();
    const NCState2 base_problem = NCState2(problem);

    for (auto _ : state) {
        NCState2 problem = base_problem;  // copy
        BFSSolver<SimpleMoveGenerator<NCState2>> solver;

        auto result = solver.solve(problem);

        benchmark::DoNotOptimize(result);
    }
}

BENCHMARK(simple_gen_smart_state)
    ->Arg(3)
    // ->Arg(8)
    ->Arg(9)
;

static void smart_gen_smart_state(benchmark::State& state) {
    const int difficulty = state.range(0);

    auto problem = generate_problem(difficulty);
    problem.normalize();
    const NCState2 base_problem = NCState2(problem);

    for (auto _ : state) {
        NCState2 problem = base_problem;  // copy
        BFSSolver<SmartMoveGenerator<NCState2>> solver;

        auto result = solver.solve(problem);

        benchmark::DoNotOptimize(result);
    }
}

BENCHMARK(smart_gen_smart_state)
    ->Arg(3)
    // ->Arg(8)
    ->Arg(9);


static void smart_gen_smart_state_tree_cache(benchmark::State& state) {
    const int difficulty = state.range(0);

    auto problem = generate_problem(difficulty);
    problem.normalize();

    for (auto _ : state) {
        const State2 problem = problem;
        CacheSolver<std::set<NCState2>> solver;

        auto result = solver.solve(problem);

        benchmark::DoNotOptimize(result);
    }
}


BENCHMARK(smart_gen_smart_state_tree_cache)
    ->Arg(3)
    // ->Arg(8)
    ->Arg(9);

static void smart_gen_smart_state_hash_cache(benchmark::State& state) {
    const int difficulty = state.range(0);

    auto problem = generate_problem(difficulty);
    problem.normalize();

    for (auto _ : state) {
        const State2 problem = problem;
        CacheSolver<std::unordered_set<NCState2>> solver;

        auto result = solver.solve(problem);

        benchmark::DoNotOptimize(result);
    }
}

BENCHMARK(smart_gen_smart_state_hash_cache)
    ->Arg(3)
    // ->Arg(8)
    ->Arg(9);

BENCHMARK_MAIN();
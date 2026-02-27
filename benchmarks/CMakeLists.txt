include(FetchContent)

set(BENCHMARK_ENABLE_TESTING OFF)

FetchContent_Declare(
        benchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG v1.8.3
)

FetchContent_MakeAvailable(benchmark)

add_executable( CubeBenchmarks
        SearchBench.cpp
)

target_link_libraries( CubeBenchmarks
        PRIVATE
        cube_solver_lib
        benchmark::benchmark
)
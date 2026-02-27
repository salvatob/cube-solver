include(FetchContent)

set(BENCHMARK_ENABLE_TESTING OFF)

FetchContent_Declare(
        benchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG v1.8.3
)

FetchContent_MakeAvailable(benchmark)

add_executable(final_project_bench
        SearchBench.cpp
)

target_link_libraries(final_project_bench
        PRIVATE
        final_project_lib
        benchmark::benchmark
)
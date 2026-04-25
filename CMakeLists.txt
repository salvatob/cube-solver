cmake_minimum_required(VERSION 3.20)

project( CubeSolver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Option to enable benchmarks
option(FINAL_PROJECT_BUILD_BENCHMARKS "Build benchmarks" ON)


include(FetchContent)

FetchContent_Declare(
        args
        GIT_REPOSITORY https://github.com/Taywee/args.git
        GIT_TAG master
)

FetchContent_MakeAvailable(args)

add_subdirectory(app)
add_subdirectory(src)

#target_link_libraries(CubeSolver PRIVATE args)

if(FINAL_PROJECT_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()

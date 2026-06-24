# CubeSolver

CubeSolver is a C++23 application designed to solve Rubik's Cubes (both 2x2 and 3x3) using efficient search algorithms. It provides a library for cube state representation and a command-line application to find solutions for given scrambles.

## Features

- **2x2 and 3x3 Support**: Dedicated state representations and solvers for both pocket and standard cubes.
- **BFS Solver**: Implements a Breadth-First Search algorithm to find the shortest path to the solved state.
- **Flexible Parser**: Handles cube configurations via a uniform notation string.
- **Benchmarks**: Includes performance benchmarks using Google Benchmark.
- **Doxygen Documentation**: Ready for generating API documentation.

## Technologies Used

- **Language**: C++23
- **Build System**: CMake (minimum 3.20)
- **Benchmarking**: Google Benchmark
- **Documentation**: Doxygen

## Project Structure

- `app/`: Contains the main entry point for the CubeSolver application.
- `src/`: The core library (`cube_solver_lib`).
  - `state/`: Cube state representations for 2x2 and 3x3.
  - `solvers/`: Implementation of BFS and other search logic.
- `benchmarks/`: Performance testing suite.
- `docs/`: Documentation resources.

## Building the Project

Ensure you have a C++23 compatible compiler and CMake installed.

```powershell
mkdir build
cd build
cmake ..
cmake --build .
```

To build without benchmarks, use:
```powershell
cmake -DFINAL_PROJECT_BUILD_BENCHMARKS=OFF ..
```

## How to run

Running the application is very easy. It accepts only one argument, which is the scramble in a uniform notation.

The notation can be obtained by visiting [this site for a 2x2 Cube](https://rubiks-cube-solver.com/2x2/) or [this for a 3x3 Cube](https://rubiks-cube-solver.com/3x3/).

### Obtaining the Scramble String

1. Visit the solver sites mentioned above.
2. After selecting your scramble, paste [this script](colorPicker.js) into the developer console (F12) and run it.
3. It will print a scramble string that the application understands.

### Running the Application

```powershell
./path_to_the_executable/CubeSolverApp [scramble]
```

### Example Inputs

- **2x2**: `RBWOBGOGRBRRYOWOWYWYYBGG`
- **2x2**: `GROBYWGOBRYWYWBRGOYWBROG`
- **3x3**: `RRWRRORROGGGGGGGGGWWBWWWWWYYYOYYYRYWYBBRBBRBBOOBOOBOOY`
- **3x3**: `RWGWWWWWOGRROOOOOOBGWGGGGGGBBWRRRRRROOWBBBBBBYYYYYYYYY`

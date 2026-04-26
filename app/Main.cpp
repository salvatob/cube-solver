
#include <iostream>
#include <ostream>

#include "../src/Parser.h"
// #include "../src/state/2x2/NCState2.h"
// #include "../src/state/3x3/State3.h"
#include "../src/solvers/BFSSolver.h"


void test3x3Solver() {
    auto state = State3::initial();
    // std::cout << "lololo" << std::endl;

    // state.print();
    executeMoves(state, "U R U' R'");
    state.printStickers();
    // executeMoves(state, "B R' D2 U' F' R'");
    // executeMoves(state, "R U R' U' R' F R2 U' R' U'");
    // state.print();


    auto solution = BFSSolver<State3>::solve(state);
    std::cout << "I wanna see solution: " << std::endl << "R U R' U'" << std::endl;
    std::cout << solution.size() << " moves" << std::endl;

    for (auto move: solution) {
        std::cout << move << " ";
    }
    std::cout << std::endl;
}


void tryParseAndSolve(const std::string_view input) {
    try {
        State2 state = CubeParser::parse<State2>(input);
        auto solution = BFSSolver<State2>::getSolution(state);
        std::cout << solution;
        return;
    } catch (const invalid_format& e) {
        // okay, means input is not of State2 format, we can try to parse State3 instead
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
        return;
    }

    try {
        auto state = CubeParser::parse<State3>(input);
        auto solution = BFSSolver<State3>::getSolution(state);
        std::cout << solution;
        return;
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    std::cout << "The input format is not in a format that can be parsed into either 2x2 nor 3x3 cube.";
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Input string has not been provided." << std::endl;
        return 1;
    }
    // test3x3Solver();
    tryParseAndSolve(argv[1]);

    return 0;
}


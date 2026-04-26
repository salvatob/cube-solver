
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


    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " input_file" << std::endl;
    }

    tryParseAndSolve(argv[1]);

    test3x3Solver();
    return 0;
}
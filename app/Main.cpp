#include <iostream>
#include <ostream>

#include "../src/Parser.h"
#include "../src/solvers/BFSSolver.h"



bool tryParseAndSolve(const std::string_view input) {
    try {
        State2 state = CubeParser::parse<State2>(input);
        auto solution = BFSSolver<State2>::getSolution(state);
        std::cout << solution;
        return true;
    } catch (const invalid_format& e) {
        // okay, means input is not of State2 format, we can try to parse State3 instead
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
        return false;
    }

    try {
        auto state = CubeParser::parse<State3>(input);
        auto solution = BFSSolver<State3>::getSolution(state);
        std::cout << solution;
        return true;
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    std::cout << "The input format is not in a format that can be parsed into either 2x2 nor 3x3 cube.";
    return false;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Input string has not been provided." << std::endl;
        return 1;
    }
    auto success = tryParseAndSolve(argv[1]);

    return success ? 0 : 1;
}


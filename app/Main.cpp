
#include <iostream>
#include <ostream>

#include "../src/Parser.h"
#include "../src/solvers/BFSSolver.h"
#include "../src/state/Simple2x2State.h"

void trySearch() {
    auto initial = Simple2x2State::initial();
    BFSNode currNode = {initial};

    auto moves = SimpleMoveGenerator(currNode);
    for (auto& move : moves) {
        move.state.print();

    }
}

void checkFilteredMoveLookup() {
    auto moves = {CubeFace::RIGHT, CubeFace::UP, CubeFace::FRONT};

    for (auto m : moves) {
        std::cout << (int)(m) << std::endl;
        auto filtered = filteredMovesLookup(m);
        for (auto f : filtered) {
            std::cout << f << " ";
        }
        std::cout << std::endl;
    }
}

int main() {
    // trySearch();

    // checkFilteredMoveLookup();
    // return 0;

    auto str = "YYROBYBWBGRWWGBYOOGOGRWR";
    // auto str = "YYYYORRRGBGGROOOBGBBWWWW"; //  Y-perm 11 moves
    std::cout << str << std::endl;
    Simple2x2State s = CubeParser::parse(str);
    s.print();

    // BFSSolver<SimpleMoveGenerator> solver;
    BFSSolver<SmartMoveGenerator> solver;
    std::vector<Move> solution;
    try {
        solution = solver.solve(s);

    } catch (std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    std::cout << solution.size() << " moves" << std::endl;

    for (Move move: solution) {
        std::cout << move << " ";
    }
    std::cout << std::endl;
}
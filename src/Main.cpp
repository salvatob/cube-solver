
#include <iostream>
#include <ostream>

#include "Parser.h"
#include "State2.h"
#include "solvers/BFSSolver.h"

void trySearch() {
    auto initial = State2::initial();
    BFSState currNode = {initial};

    auto moves = SimpleMoveGenerator(currNode);
    for (auto& move : moves) {
        move.state.print();

    }
}


int main() {
    // trySearch();

    // return 0;

    auto str = "BYGRWYWRRBBOWOGRBOGOYYGW";
    std::cout << str << std::endl;
    State2 s = CubeParser::parse(str);
    s.print();

    BFSSolver<SmartMoveGenerator> solver;
    // BFSSolver<SimpleMoveGenerator> solver;
    auto solution = solver.solve(s);

    for (Move move: solution) {
        std::cout << move << std::endl;
    }
}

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

    BFSSolver<State3> solver;
    auto solution = solver.solve(state);
    std::cout << "I wanna see solution: " << std::endl << "R U R' U'" << std::endl;
    std::cout << solution.size() << " moves" << std::endl;

    for (auto move: solution) {
        std::cout << move << " ";
    }
    std::cout << std::endl;
}

int main() {
    // auto state = State3::initial();
    //
    // BFSNode<State3> node {state, Move3::F2, 0};
    // for (auto&& n : SmartMoveGenerator<State3>(node)) {
    //
    // }

    // return 0;

    // std::cout << "here" << std::endl;
    test3x3Solver();
    return 0;
    // auto str = "BYRGRGRWYOGWYBOORWYWOBGB";
    // auto str = "GROBYWGOBRYWYWBRGOYWBROG";
    auto str = "RYGOGOGWYBOWYRBBGWYWBROR"; // 3 moves
    // auto str = "YYROBYBWBGRWWGBYOOGOGRWR"; // 9 moves
    // auto str = "YYYYORRRGBGGROOOBGBBWWWW"; //  Y-perm 11 moves
    // std::cout << str << std::endl;

    State2 s = CubeParser::parse2(str);
    // s.print();
    // s.normalize();
    // s.print();
    // auto fs = NCState2(s);

    // auto node = BFSNode(fs);


    // BFSSolver<SimpleMoveGenerator<NCState2>> solver;
    // BFSSolver<SmartMoveGenerator<NCState2>> solver;
    // CacheSolver<std::set, NCState2> solver;

    // auto gen = SmartMoveGenerator(node);
    //
    // std::vector<Move2> solution;
    // try {
    //     solution = solver.solve(s);
    //
    // } catch (std::exception& e) {
    //     std::cout << e.what() << std::endl;
    // }
    //
    // std::cout << solution.size() << " moves" << std::endl;
    //
    // for (Move2 move: solution) {
    //     std::cout << move << " ";
    // }
    // std::cout << std::endl;
}
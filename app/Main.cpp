
#include <iostream>
#include <ostream>

#include "../src/Parser.h"
#include "../src/solvers/BFSSolver.h"
#include "../src/state/NCState2.h"
#include "../src/state/State2.h"

void trySearch() {
    auto initial = State2::initial();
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

void testNCState() {
    auto empty = State2::initial();
    // auto empty = State2{Color::B};


    // empty.face(CubeFace::UP)[0] = Color::B;
    // empty.face(CubeFace::UP)[1] = Color::R;
    // empty.face(CubeFace::LEFT)[2] = Color::W;

    empty.print();
    std::cout << "----------------------" << std::endl;
    NCState2 s(empty);
    // s.print();
    // s.FMove();
    // s.print();
    // s.printBits();
}

void testNormalization() {
    auto str = "WYRGRBYBWOYBYRWWGGGOROBO";
    // auto str = "YYROBYBWBGRWWGBYOOGOGRWR"; // 9 moves
    // auto str = "YYYYORRRGBGGROOOBGBBWWWW"; //  Y-perm 11 moves
    // std::cout << str << std::endl;
    State2 s = CubeParser::parse(str);
    // State2 s = State2::initial();
    s.print();
    std::cout << s.isNormalized() << std::endl;
    s.normalize();
    s.print();
    std::cout << s.isNormalized() << std::endl;
}

int main() {

    testNCState();
    // testNormalization();
    return 0;
    // trySearch();

    // checkFilteredMoveLookup();
    // return 0;

    auto str = "GORRWBOOWYBOBYWYGRGBWGYR";
    // auto str = "YYROBYBWBGRWWGBYOOGOGRWR"; // 9 moves
    // auto str = "YYYYORRRGBGGROOOBGBBWWWW"; //  Y-perm 11 moves
    std::cout << str << std::endl;
    // State2 s = CubeParser::parse(str);
    State2 s = State2::initial();

    // s.print();
    // s.rotateZ();
    // s.print();
    return 0;
    // State2 s = CubeParser::parse(str);
    s.print();

    // BFSSolver<SmartMoveGenerator> solver;
    // BFSSolver<SimpleMoveGenerator> solver;
    // std::vector<Move> solution;
    // try {
    //     solution = solver.solve(s);
    //
    // } catch (std::exception& e) {
    //     std::cout << e.what() << std::endl;
    // }
    //
    // std::cout << solution.size() << " moves" << std::endl;
    //
    // for (Move move: solution) {
    //     std::cout << move << " ";
    // }
    // std::cout << std::endl;
}
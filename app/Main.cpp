
#include <iostream>
#include <ostream>

#include "../src/Parser.h"
#include "../src/NCState.h"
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

void testNCState() {
    State2 empty;

    empty.face(CubeFace::UP)[0] = Color::B;
    empty.face(CubeFace::UP)[1] = Color::R;
    empty.face(CubeFace::LEFT)[2] = Color::W;

    empty.print();

    NCState s(empty);

    s.print();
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

    testNormalization();
    return 0;
    // trySearch();

    // checkFilteredMoveLookup();
    // testNCState();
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
    Simple2x2State s = CubeParser::parse(str);
    s.print();

    BFSSolver<SmartMoveGenerator> solver;
    // BFSSolver<SimpleMoveGenerator> solver;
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
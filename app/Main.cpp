
#include <iostream>
#include <ostream>

#include "../src/Parser.h"
#include "../src/solvers/BFSSolver.h"
#include "../src/state/2x2/NCState2.h"
#include "../src/state/3x3/State3.h"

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
    State2 initial = State2::initial();
    initial.face(CubeFace::FRONT)[0] = Color::R;
    initial.face(CubeFace::FRONT)[1] = Color::W;
    initial.face(CubeFace::FRONT)[2] = Color::G;
    initial.face(CubeFace::FRONT)[3] = Color::Y;

    NCState2 fast_initial(initial);

    initial.print();

    std::cout << (initial == fast_initial ? "identical": "DIFFERENT")   <<std::endl;


    auto moves = "R F U' R2 U R' F' U2 F2 R2 F' U' R'";
    // auto moves = "R F U' R2";
    executeMoves(initial, moves);
    executeMoves(fast_initial, moves);

    initial.print();
    fast_initial.print();

    if (initial == fast_initial) {
        std::cout << "states are identical" << std::endl;
    } else {
        std::cout << "states are different" << std::endl;
    }

}

void testNormalization() {
    auto str = "WYRGRBYBWOYBYRWWGGGOROBO";
    // auto str = "YYROBYBWBGRWWGBYOOGOGRWR"; // 9 moves
    // auto str = "YYYYORRRGBGGROOOBGBBWWWW"; //  Y-perm 11 moves
    // std::cout << str << std::endl;
    State2 s = CubeParser::parse2(str);
    // State2 s = State2::initial();
    s.print();
    std::cout << s.isNormalized() << std::endl;
    s.normalize();
    s.print();
    std::cout << s.isNormalized() << std::endl;
}

void idk() {
    auto s = State2::initial();
    auto fs = NCState2(s);
    fs.printBits();
    std::cout << (fs.isSolved() ? "yes" : "no") << std::endl;
}

void testState3() {
    auto initial = State3::initial();
    initial.print();

    // initial.makeMove(Move3::U);
    std::string moves = "B' R' L F R U L' D F' R' B2 R' F2 L' D2 B2 R F2 L' F2 L'";

    executeMoves(initial, moves);

    initial.print();
    initial.makeRotation(RotationMove::Xp);
    initial.print();
    initial.makeRotation(RotationMove::Z);
    initial.print();
    initial.makeRotation(RotationMove::X2);
    initial.print();
    initial.makeRotation(RotationMove::Y2);
    initial.print();
    initial.makeRotation(RotationMove::Xp);
    initial.print();
}

void testParser() {
    auto str = "BYRGRGRWYOGWYBOORWYWOBGB";
    try {
        auto s1 = CubeParser::parse<State2>(str);
        auto s2 = CubeParser::parse<State3>(str);

    } catch (std::exception &e) {
        std::cout << e.what() << std::endl;
    }
}

int main() {
    testParser();
    return 0;
    // testState3();
    // return 0;
    // auto initial = State3::initial();
    // initial.print();
    //
    // return 0;
    // idk();
    // testNCState();
    // testNormalization();
    // return 0;
    // trySearch();

    // checkFilteredMoveLookup();
    // return 0;

    // auto str = "BYRGRGRWYOGWYBOORWYWOBGB";
    // auto str = "GROBYWGOBRYWYWBRGOYWBROG";
    // auto str = "RYGOGOGWYBOWYRBBGWYWBROR"; // 3 moves
    auto str = "YYROBYBWBGRWWGBYOOGOGRWR"; // 9 moves
    // auto str = "YYYYORRRGBGGROOOBGBBWWWW"; //  Y-perm 11 moves
    // std::cout << str << std::endl;

    State2 s = CubeParser::parse2(str);
    s.print();
    s.normalize();
    s.print();
    auto fs = NCState2(s);

    auto node = BFSNode(fs);


    // BFSSolver<SimpleMoveGenerator<NCState2>> solver;
    // BFSSolver<SmartMoveGenerator<NCState2>> solver;
    CacheSolver<std::set<NCState2>> solver;

    // auto gen = SmartMoveGenerator(node);

    std::vector<Move2> solution;
    try {
        solution = solver.solve(s);

    } catch (std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    std::cout << solution.size() << " moves" << std::endl;

    for (Move2 move: solution) {
        std::cout << move << " ";
    }
    std::cout << std::endl;
}
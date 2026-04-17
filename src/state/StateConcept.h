#ifndef CPPCLASS_STATECONCEPT_H
#define CPPCLASS_STATECONCEPT_H
#include "../Move.h"
#include <ranges>

// forward declaration of the simple 2x2 State class
class State2;

template<typename State>
concept State2x2 = requires(State s, const State cs, Move m) {
    { cs.isSolved() } -> std::same_as<bool>;

    { s.makeMove(m) } -> std::same_as<void>;
    { s.RMove() } -> std::same_as<void>;
    { s.UMove() } -> std::same_as<void>;
    { s.FMove() } -> std::same_as<void>;
    { s.R2Move() } -> std::same_as<void>;
    { s.U2Move() } -> std::same_as<void>;
    { s.F2Move() } -> std::same_as<void>;
    { s.RpMove() } -> std::same_as<void>;
    { s.UpMove() } -> std::same_as<void>;
    { s.FpMove() } -> std::same_as<void>;

    {cs.toSimple()} -> std::same_as<State2>;
};

template<State2x2 A, State2x2 B>
bool operator==(const A& a, const B& b) {
    return a.toSimple() == b.toSimple();
}


template<State2x2 State, std::ranges::input_range R>
// requires State2x2<State>
void executeMoves(State& s, R moves) {
    for (auto m: moves) {
        s.makeMove(m);
    }
}

// template<typename State>
// requires State2x2<State>
template<State2x2 State>
void executeMoves(State& s, std::string moves) {
    auto split = moves |
        std::ranges::views::split(' ') |
        std::ranges::views::transform([](auto&& m) -> Move {return parseMove(std::string_view(m));});

    executeMoves(s, split);
}

#endif // CPPCLASS_STATECONCEPT_H

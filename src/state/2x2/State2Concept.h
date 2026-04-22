#ifndef CPPCLASS_STATECONCEPT_H
#define CPPCLASS_STATECONCEPT_H
#include <ranges>
#include "../../Move.h"


template<typename State>
concept SolvableState = requires(State &s, const State &cs, typename State::move_t m) {
    // TODO add requirement for MOVE GENERATION injection in the state
    typename State::move_t;
    { cs.isSolved() } -> std::same_as<bool>;
    { s.makeMove(m) } -> std::same_as<void>;
};


// forward declaration of the simple 2x2 State class
class State2;

template<typename State>
concept State2x2 = requires(State &s, const State &cs, Move2 m) {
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




#endif // CPPCLASS_STATECONCEPT_H

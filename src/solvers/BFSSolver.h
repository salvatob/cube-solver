#ifndef CPPCLASS_BFSSOLVER_H
#define CPPCLASS_BFSSOLVER_H
#include <queue>
#include <vector>


#include "../State2.h"
#include "MoveGenerator.h"


struct BFSState {
    const State2 state;
    const std::vector<Move> moves;
};

template<Rubiks2x2MoveGenerator MoveGenerator>
class BFSSolver {
    std::queue<BFSState> moveQueue_;

    bool bfs(State2 &state2);

public:
    std::vector<Move> solve(State2 state);
};


template<Rubiks2x2MoveGenerator MoveGenerator>
bool BFSSolver<MoveGenerator>::bfs(State2 &state) {
    if (state.isSolved()) return true;

    for (auto&& nextState: MoveGenerator{state}) {

    }
    return false;
}

template<Rubiks2x2MoveGenerator MoveGenerator>
std::vector<Move> BFSSolver<MoveGenerator>::solve(State2 state) {
    moveQueue_.emplace(state); // set initial state

    while (!moveQueue_.empty()) {
        for (auto errlist: _sys_errlist) {

        }
    }

    return {};
}


#endif // CPPCLASS_BFSSOLVER_H

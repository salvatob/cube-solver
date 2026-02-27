#ifndef CPPCLASS_BFSSOLVER_H
#define CPPCLASS_BFSSOLVER_H
#include <queue>
#include <vector>


#include "../State2.h"
#include "MoveGenerator.h"



template<Rubiks2x2MoveGenerator>
class BFSSolver {
    std::queue<BFSState> moveQueue_;

public:
    std::vector<Move> solve(State2 state);
};



template<Rubiks2x2MoveGenerator MoveGenerator>
std::vector<Move> BFSSolver<MoveGenerator>::solve(State2 state) {
    moveQueue_.emplace(state); // set initial state

    while (!moveQueue_.empty()) {
        BFSState currState = std::move(moveQueue_.front());
        moveQueue_.pop();

        for (auto& nextState : MoveGenerator(currState)) {
            if (nextState.state.isSolved())
                return nextState.moves;

            moveQueue_.emplace(std::move(nextState));
        }

    }

    return {};
}


#endif // CPPCLASS_BFSSOLVER_H

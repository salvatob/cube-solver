#ifndef CPPCLASS_BFSSOLVER_H
#define CPPCLASS_BFSSOLVER_H
#include <queue>
#include <vector>


#include "../state/Simple2x2State.h"
#include "MoveGenerator.h"



template<Rubiks2x2MoveGenerator Generator>
class BFSSolver {
    std::queue<BFSNode<typename Generator::state_type>> moveQueue_;

public:
    std::vector<Move> solve(Generator::state_type state);
};



template<Rubiks2x2MoveGenerator MoveGenerator>
std::vector<Move> BFSSolver<MoveGenerator>::solve(typename MoveGenerator::state_type state) {
    moveQueue_.emplace(state); // set initial state

    while (!moveQueue_.empty()) {
        BFSNode currState = std::move(moveQueue_.front());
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

#ifndef CPPCLASS_BFSSOLVER_H
#define CPPCLASS_BFSSOLVER_H
#include <queue>
#include <vector>


#include "../state/Simple2x2State.h"
#include "MoveGenerator.h"



template<Rubiks2x2MoveGenerator<Simple2x2State>, State2x2 Simple2x2State>
class BFSSolver {
    std::queue<BFSNode<Simple2x2State>> moveQueue_;

public:
    std::vector<Move> solve(Simple2x2State state);
};



template<Rubiks2x2MoveGenerator MoveGenerator>
std::vector<Move> BFSSolver<MoveGenerator>::solve(Simple2x2State state) {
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

#ifndef CPPCLASS_BFSSOLVER_H
#define CPPCLASS_BFSSOLVER_H
#include <queue>
#include <vector>


#include "../State2.h"
#include "MoveGenerator.h"



template<Rubiks2x2MoveGenerator MoveGenerator>
class BFSSolver {
    std::queue<BFSState> moveQueue_;

    bool bfs(State2 &state2);

public:
    std::vector<Move> solve(State2 state);
};



template<Rubiks2x2MoveGenerator MoveGenerator>
std::vector<Move> BFSSolver<MoveGenerator>::solve(State2 state) {
    moveQueue_.emplace(state); // set initial state


    size_t counter = 0;
    for (auto&& nextState: MoveGenerator{state}) {
        BFSState currNode = std::move(moveQueue_.front());
        moveQueue_.pop();

        for (auto& move : MoveGenerator{currNode}) {

            std::cout << "Counter: " << counter++ << std::endl;
            move.state.print();
            if (move.isSolved())
                return move.moves;


        }

    }

    return {};
}


#endif // CPPCLASS_BFSSOLVER_H

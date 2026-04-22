#ifndef CPPCLASS_BFSSOLVER_H
#define CPPCLASS_BFSSOLVER_H
#include <queue>
#include <set>
#include <unordered_set>
#include <vector>


#include "../state/2x2/State2.h"
#include "MoveGenerator.h"



template<Rubiks2x2MoveGenerator Generator>
class BFSSolver {
    std::queue<BFSNode<typename Generator::state_type>> moveQueue_;

public:
    std::vector<Move2> solve(Generator::state_type state);
};



template<Rubiks2x2MoveGenerator MoveGenerator>
std::vector<Move2> BFSSolver<MoveGenerator>::solve(typename MoveGenerator::state_type state) {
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

template <typename C, typename T>
concept SeenCache =
    requires(C c, const C cc, T value)
{
    { c.insert(value) };
    { c.contains(value) } -> std::convertible_to<bool>;
    { cc.size() } -> std::same_as<size_t>;
};

// TODO try to make some solver classes final and then test that
template <typename Cache>
requires SeenCache<Cache, NCState2>
class CacheSolver {
    std::queue<BFSNode<NCState2>> moveQueue_;
    // std::set<NCState2> visited_;
    // std::unordered_set<NCState2> visited_;
    Cache visited_;
public:
    std::vector<Move2> solve(State2 initial);

};


template <typename Cache>
requires SeenCache<Cache, NCState2>
std::vector<Move2> CacheSolver<Cache>::solve(State2 initial) {
    if (initial.isSolved()) return {};
    initial.normalize();
    auto fastInitial = NCState2(initial);

    moveQueue_.emplace(fastInitial); // set initial state

    while (!moveQueue_.empty()) {
        BFSNode currState = std::move(moveQueue_.front());
        moveQueue_.pop();

        for (auto& nextState : SmartMoveGenerator(currState)) {
            if (nextState.state.isSolved()) {
                // std::cout << visited_.size() << " nodes have been visited." << std::endl;
                return nextState.moves;
            }

            if (visited_.contains(nextState.state))
                continue;
            visited_.insert(nextState.state);
            moveQueue_.emplace(std::move(nextState));
        }

    }

    return {};
}

static_assert(SeenCache<std::set<NCState2>, NCState2>);

static_assert(SeenCache<std::unordered_set<NCState2>, NCState2>);


#endif // CPPCLASS_BFSSOLVER_H

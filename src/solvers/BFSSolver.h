#ifndef CPPCLASS_BFSSOLVER_H
#define CPPCLASS_BFSSOLVER_H
#include <queue>
#include <set>
#include <unordered_set>
#include <vector>


#include "../state/2x2/State2.h"
#include "MoveGenerator.h"



template<RubiksMoveGenerator Generator>
class BFSSolver {
    std::queue<BFSNode<typename Generator::state_t>> moveQueue_;
public:
    std::vector<typename  Generator::state_t::move_t> solve(Generator::state_t state);
};



template<RubiksMoveGenerator MoveGenerator>
std::vector<typename  MoveGenerator::state_t::move_t>
BFSSolver<MoveGenerator>::solve(typename MoveGenerator::state_t state) {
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

/// Template of a data structure, that can be used as a cache of visited elements for a BFS algorithm
/// Standard types that are satisfying would ba std::set and std::unordered_set
template <template<typename...> typename C, typename T>
concept SeenCache =
    requires(C<T> c, const C<T> cc, T value)
{
    { c.insert(value) };
    { cc.contains(value) } -> std::convertible_to<bool>;
    { cc.size() } -> std::same_as<std::size_t>;
};

// TODO try to make some solver classes final and then test that

/// Solver that will keep track of visited nodes and not process them again
/// Currently only implemented for 2x2 Cube
template <template<typename...> typename Cache, SolvableState State>
requires SeenCache<Cache, State>
class CacheSolver {
    std::queue<BFSNode<State>> moveQueue_;
    Cache<State> visited_;

public:
    std::vector<typename State::move_t> solve(State2 initial, bool verbose=false);
};

static_assert(SeenCache<std::set, NCState2>);
static_assert(SeenCache<std::unordered_set, NCState2>);


template <template<typename...> typename Cache, SolvableState State>
requires SeenCache<Cache, State>
std::vector<typename State::move_t>
// auto
CacheSolver<Cache, State>::solve(State2 initial, bool verbose) {
    if (initial.isSolved()) return {};
    // todo return the rotations as a part of the solution
    auto normalizationRotation = initial.normalize();
    auto fastInitial = NCState2(initial);

    moveQueue_.emplace(fastInitial); // set initial state

    while (!moveQueue_.empty()) {
        BFSNode currState = std::move(moveQueue_.front());
        moveQueue_.pop();

        for (auto& nextState : SmartMoveGenerator(currState)) {
            if (nextState.state.isSolved()) {
                if (verbose)
                    std::cout << visited_.size() << " nodes have been visited." << std::endl;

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


#endif // CPPCLASS_BFSSOLVER_H

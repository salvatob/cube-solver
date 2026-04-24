// ReSharper disable CppRedundantTypenameKeyword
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
public:
    using state_t = typename Generator::state_t;
    using node_t = BFSNode<state_t>;
    using move_t = typename state_t::move_t;
private:
    std::vector<BFSNode<state_t>> moveQueue_;
    size_t head_ = 0;

    [[nodiscard]] std::vector<move_t> retracePath(size_t nodeIndex);
public:
    std::vector<move_t> solve(state_t state);
};


// TODO this deosn't work
template<RubiksMoveGenerator Generator>
std::vector<typename BFSSolver<Generator>::move_t> BFSSolver<Generator>::retracePath(size_t nodeIndex) {
    std::vector<move_t> path;
    size_t lastIndex = nodeIndex;
    bool lastMoveFound = false;
    while (lastIndex > 0) {
        auto lastNode = moveQueue_[lastIndex];
        path.push_back(lastNode.lastMove);
        lastIndex = lastNode.parentNodeIndex;

        // if (lastMoveFound) break;
        // if (lastIndex == 0) lastMoveFound = true;
    }
    std::ranges::reverse(path);
    return path;
}

template<RubiksMoveGenerator Generator>
std::vector<typename BFSSolver<Generator>::move_t>
BFSSolver<Generator>::solve(state_t state) {
    static_assert(SolvableState<state_t>);
    if (state.isSolved) return {};
    moveQueue_.push_back(state); // set initial state

    while (!moveQueue_.empty()) {
        const node_t &currState = moveQueue_[head_];

        for (BFSNode<state_t>& nextNode : SmartMoveGenerator<state_t>(currState)) {

            nextNode.parentNodeIndex = head_;
            moveQueue_.emplace_back(std::move(nextNode));
            // check after enqueuing, so the retrace path
            if (nextNode.state.isSolved())
                return retracePath(moveQueue_.size()-1);
        }

        ++head_;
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
//
// /// Solver that will keep track of visited nodes and not process them again
// /// Currently only implemented for 2x2 Cube
// template <template<typename...> typename Cache, SolvableState State>
// requires SeenCache<Cache, State>
// class CacheSolver {
//     std::queue<BFSNode<State>> moveQueue_;
//     Cache<State> visited_;
//
// public:
//     std::vector<typename State::move_t> solve(State2 initial, bool verbose=false);
// };
//
// static_assert(SeenCache<std::set, NCState2>);
// static_assert(SeenCache<std::unordered_set, NCState2>);
//
//
// template <template<typename...> typename Cache, SolvableState State>
// requires SeenCache<Cache, State>
// std::vector<typename State::move_t>
// // auto
// CacheSolver<Cache, State>::solve(State2 initial, bool verbose) {
//     if (initial.isSolved()) return {};
//     // todo return the rotations as a part of the solution
//     auto normalizationRotation = initial.normalize();
//     auto fastInitial = NCState2(initial);
//
//     moveQueue_.emplace(fastInitial); // set initial state
//
//     while (!moveQueue_.empty()) {
//         BFSNode currState = std::move(moveQueue_.front());
//         moveQueue_.pop();
//
//         for (auto& nextState : SmartMoveGenerator(currState)) {
//             if (nextState.state.isSolved()) {
//                 if (verbose)
//                     std::cout << visited_.size() << " nodes have been visited." << std::endl;
//
//                 return nextState.moves;
//             }
//
//             if (visited_.contains(nextState.state))
//                 continue;
//             visited_.insert(nextState.state);
//             moveQueue_.emplace(std::move(nextState));
//         }
//     }
//     return {};
// }


#endif // CPPCLASS_BFSSOLVER_H

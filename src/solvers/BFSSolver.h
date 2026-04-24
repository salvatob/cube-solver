// ReSharper disable CppRedundantTypenameKeyword
#ifndef CPPCLASS_BFSSOLVER_H
#define CPPCLASS_BFSSOLVER_H
#include <set>
#include <vector>


#include "../state/2x2/State2.h"
#include "MoveGenerator.h"



template<SolvableState State>
class BFSSolver {
public:
    using node_t = BFSNode<State>;
    using move_t = typename State::move_t;
private:
    std::vector<BFSNode<State>> moveQueue_;
    size_t head_ = 0;
    std::set<State> visited_;

    [[nodiscard]] std::vector<move_t> retracePath(size_t nodeIndex);
    std::optional<move_t> initQueue(State &initialState);
public:
    std::vector<move_t> solve(State state);
};


template<SolvableState State>
std::vector<typename BFSSolver<State>::move_t> BFSSolver<State>::retracePath(size_t nodeIndex) {
    std::cout << moveQueue_.size() << " nodes have been visited." << std::endl;
    std::vector<move_t> path;
    size_t lastIndex = nodeIndex;
    while (lastIndex > 0) {
        auto lastNode = moveQueue_[lastIndex];
        path.push_back(lastNode.lastMove);
        lastIndex = lastNode.parentNodeIndex;

    }
    std::ranges::reverse(path);
    return path;
}

template<SolvableState State>
std::optional<typename State::move_t> BFSSolver<State>::initQueue(State &initialState) {
    moveQueue_.emplace_back(initialState, static_cast<move_t>(0), 0); // set very first state

    for (BFSNode<State> nextNode : SimpleMoveGenerator<State>(moveQueue_.front())) {
        nextNode.parentNodeIndex = head_;
        visited_.insert(nextNode.state);
        moveQueue_.emplace_back(std::move(nextNode));
        // check after enqueuing, so the retrace path
        if (nextNode.state.isSolved())
            return nextNode.lastMove;
    }

    ++head_;

    return {};
}

template<SolvableState State>
std::vector<typename BFSSolver<State>::move_t>
BFSSolver<State>::solve(State state) {
    if (state.isSolved()) return {};
    visited_.insert(state);
    // in case we solve the whole cube during preparation of the first state layer
    auto oneMoveSolution = initQueue(state);
    if (oneMoveSolution.has_value()) {
        return {oneMoveSolution.value()};
    }

    while (head_ < moveQueue_.size()) {
        const node_t &currState = moveQueue_[head_];

        for (BFSNode<State> nextNode : SmartMoveGenerator<State>(currState)) {
            if (visited_.contains(nextNode.state)) continue;
            visited_.insert(nextNode.state);

            nextNode.parentNodeIndex = head_;
            moveQueue_.emplace_back(std::move(nextNode));

            // check after enqueuing, so the retrace path contains the current node as well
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

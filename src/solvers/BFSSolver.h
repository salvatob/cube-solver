// ReSharper disable CppRedundantTypenameKeyword
#ifndef CPPCLASS_BFSSOLVER_H
#define CPPCLASS_BFSSOLVER_H
#include <deque>
#include <set>
#include <unordered_set>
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
    // std::deque<BFSNode<State>> moveQueue_;
    size_t head_ = 0;
    // std::set<State> visited_;
    std::unordered_set<State> visited_;

    [[nodiscard]] std::vector<move_t> retracePath(size_t nodeIndex);
    std::optional<move_t> initQueue(State &initialState);
public:
    std::vector<move_t> solve(State state);
};




template<SolvableState State>
std::vector<typename BFSSolver<State>::move_t> BFSSolver<State>::retracePath(size_t nodeIndex) {
    // std::cout << moveQueue_.size() << " nodes have been visited." << std::endl;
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
            // weird trick to check for occurence and insert at the same time
            if (!visited_.insert(nextNode.state).second) continue;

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

#endif // CPPCLASS_BFSSOLVER_H

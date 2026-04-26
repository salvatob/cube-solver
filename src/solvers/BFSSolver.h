// ReSharper disable CppRedundantTypenameKeyword
#ifndef CPPCLASS_BFSSOLVER_H
#define CPPCLASS_BFSSOLVER_H

#include "../state/2x2/State2.h"
#include "MoveGenerator.h"

#include <deque>
#include <unordered_set>
#include <vector>

class not_solvable : public std::invalid_argument {
public:
    using std::invalid_argument::invalid_argument;
};

/// Solver using a BFS algorithm to find solution for any SolvableState
template<SolvableState State>
class BFSSolver {
public:
    using node_t = BFSNode<State>;
    using move_t = typename State::move_t;

    template<SolvableState>
    friend class BFSSolver;

private:
    std::vector<BFSNode<State>> moveQueue_;
    size_t head_ = 0;
    std::unordered_set<State> visited_;

    [[nodiscard]] std::vector<move_t> retracePath(size_t nodeIndex) const;
    std::optional<move_t> initQueue(const State &initialState);
    BFSSolver() = default;

    std::vector<move_t> search(const State &state);

public:
    /// Solves a SolvableState instance. \n
    /// Should only be called on a fresh instance \n
    /// Meant for more direct usage. For a simple way to solva a cube see getSolution()
    static std::vector<move_t> solve(const State &state);

    /// Generates a solution in the best possible way
    static Solution<typename State::move_t> getSolution(const State &s) = delete;
};


template<SolvableState State>
std::vector<typename BFSSolver<State>::move_t> BFSSolver<State>::retracePath(size_t nodeIndex) const {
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
std::optional<typename State::move_t> BFSSolver<State>::initQueue(const State &initialState) {
    moveQueue_.emplace_back(initialState, static_cast<move_t>(0), 0); // set very first state

    for (BFSNode<State> nextNode: SimpleMoveGenerator<State>(moveQueue_.front())) {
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
std::vector<typename BFSSolver<State>::move_t> BFSSolver<State>::search(const State &state) {
    if (state.isSolved())
        return {};
    visited_.insert(state);
    // in case we solve the whole cube during preparation of the first state layer
    auto oneMoveSolution = initQueue(state);
    if (oneMoveSolution.has_value()) {
        return {oneMoveSolution.value()};
    }

    while (head_ < moveQueue_.size()) {
        const node_t &currState = moveQueue_[head_];

        for (BFSNode<State> nextNode: SmartMoveGenerator<State>(currState)) {
            // weird trick to check for occurence and insert at the same time
            if (!visited_.insert(nextNode.state).second) continue;

            nextNode.parentNodeIndex = head_;
            moveQueue_.emplace_back(std::move(nextNode));

            // check after enqueuing, so the retrace path contains the current node as well
            if (nextNode.state.isSolved())
                return retracePath(moveQueue_.size() - 1);
        }
        ++head_;
    }
    throw not_solvable("State is not solvable, most probably due to incorrect format");
}

template<SolvableState State>
std::vector<typename BFSSolver<State>::move_t> BFSSolver<State>::solve(const State &state) {
    BFSSolver<State> solver;
    return solver.search(state);
}


template<>
inline Solution<typename State2::move_t> BFSSolver<State2>::getSolution(const State2 &s) {
    State2 copy = s;
    auto rotations = copy.normalize();

    NCState2 fast{copy};
    BFSSolver<NCState2> solver;
    auto moves = solver.search(fast);

    Solution solution{rotations, moves};
    return solution;
}

template<>
inline Solution<typename State3::move_t> BFSSolver<State3>::getSolution(const State3 &s) {

    auto copy = s;
    auto rotations = copy.normalize();
    BFSSolver solver;
    auto moves = solver.search(s);

    Solution<State3::move_t> solution;
    solution.Moves = moves;
    solution.Rotations = rotations;
    return solution;
}


#endif // CPPCLASS_BFSSOLVER_H

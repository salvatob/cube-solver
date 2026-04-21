
#ifndef CPPCLASS_MOVEGENERATOR_H
#define CPPCLASS_MOVEGENERATOR_H

#include "../state/2x2/NCState2.h"

template<State2x2 State>
struct BFSNode {
    State state;
    std::vector<Move2> moves;
};


/// Represents a class, that is able to generate new states from an initial one
template<typename Generator>
concept Rubiks2x2MoveGenerator =
    requires {
    typename Generator::state_type;
    } &&
    std::constructible_from<
        Generator,
        const BFSNode<typename Generator::state_type>&
        > &&
    std::ranges::input_range<Generator> &&
    std::same_as<
        std::ranges::range_value_t<Generator>,
        BFSNode<typename Generator::state_type>
    >;



template<State2x2 StateType>
class SimpleMoveGenerator {
public:
    using state_type = StateType;

private:
    const BFSNode<StateType> &initial_;
    static constexpr size_t count_ = POSSIBLE_MOVES.size();
    std::array<BFSNode<StateType>, count_> nextStates_;


public:
    explicit SimpleMoveGenerator(const BFSNode<StateType> &state) : initial_(state) {
        for (int i = 0; i < count_; ++i) {
            Move2 move = POSSIBLE_MOVES[i];
            auto newState = initial_.state;
            newState.makeMove(move);
            auto newMoves = initial_.moves;
            newMoves.push_back(move);

            nextStates_[i] = {newState, std::move(newMoves)};;
        }
    }

    auto begin() { return nextStates_.begin(); }
    auto end() { return nextStates_.end(); }
    auto cbegin() const { return nextStates_.begin(); }
    auto cend() const { return nextStates_.end(); }
};

static_assert(Rubiks2x2MoveGenerator<SimpleMoveGenerator<State2>>);
static_assert(Rubiks2x2MoveGenerator<SimpleMoveGenerator<NCState2>>);


template<State2x2 StateType>
class SmartMoveGenerator {
public:
    using state_type = StateType;

private:
    const BFSNode<StateType> &initial_;
    std::vector<BFSNode<StateType>> nextStates_;

    void initiateNextStates();
    std::span<const Move2> getPossibleMoves();

public:
    explicit SmartMoveGenerator(const BFSNode<StateType> &state);

    auto begin() { return nextStates_.begin(); }
    auto end() { return nextStates_.end(); }
    auto cbegin() const { return nextStates_.begin(); }
    auto cend() const { return nextStates_.end(); }
};

template<State2x2 StateType>
std::span<const Move2> SmartMoveGenerator<StateType>::getPossibleMoves() {
    if (initial_.moves.empty())
        return POSSIBLE_MOVES;

    const CubeFace lastMoveLayer = layer(initial_.moves.back());

    return filteredMovesLookup(lastMoveLayer);
}


template<State2x2 StateType>
void SmartMoveGenerator<StateType>::initiateNextStates() {
    const auto possibleMoves = getPossibleMoves();

    for (auto move : possibleMoves) {
        auto newState = initial_.state;
        newState.makeMove(move);
        auto newMoves = initial_.moves;
        newMoves.push_back(move);

        nextStates_.emplace_back( newState, std::move(newMoves));
    }
}


template<State2x2 StateType>
SmartMoveGenerator<StateType>::SmartMoveGenerator(const BFSNode<StateType> &state) : initial_(state) {
    initiateNextStates();
}

static_assert(Rubiks2x2MoveGenerator<SmartMoveGenerator<State2>>);
static_assert(Rubiks2x2MoveGenerator<SmartMoveGenerator<NCState2>>);

#endif // CPPCLASS_MOVEGENERATOR_H

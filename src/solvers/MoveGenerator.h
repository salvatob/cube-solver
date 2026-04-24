
#ifndef CPPCLASS_MOVEGENERATOR_H
#define CPPCLASS_MOVEGENERATOR_H

#include "../state/2x2/NCState2.h"
#include "../state/3x3/State3.h"

template<SolvableState State>
struct BFSNode {
    State state;
    std::vector<typename State::move_t> moves;
};


/// Represents a class, that is able to generate new states from an initial one
template<typename Generator>
concept RubiksMoveGenerator =
    requires {
    typename Generator::state_t;
    } &&
    std::constructible_from<
        Generator,
        const BFSNode<typename Generator::state_t>&
        > &&
    std::ranges::input_range<Generator> &&
    std::same_as<
        std::ranges::range_value_t<Generator>,
        BFSNode<typename Generator::state_t>
    >;



template<SolvableState StateType>
class SimpleMoveGenerator {
public:
    using state_t = StateType;

private:
    const BFSNode<StateType> &initial_;
    static constexpr size_t count_ = getAllMoves<typename StateType::move_t>().size();
    std::array<BFSNode<StateType>, count_> nextStates_;


public:
    explicit SimpleMoveGenerator(const BFSNode<StateType> &state) : initial_(state) {
        for (int i = 0; i < count_; ++i) {
            typename state_t::move_t move = getAllMoves<typename StateType::move_t>()[i];
            auto newState = initial_.state;
            newState.makeMove(move);
            auto newMoves = initial_.moves;
            newMoves.push_back(move);

            nextStates_[i] = { newState, std::move(newMoves) };;
        }
    }

    auto begin() { return nextStates_.begin(); }
    auto end() { return nextStates_.end(); }
    auto cbegin() const { return nextStates_.begin(); }
    auto cend() const { return nextStates_.end(); }
};

static_assert(RubiksMoveGenerator<SimpleMoveGenerator<State2>>);
static_assert(RubiksMoveGenerator<SimpleMoveGenerator<NCState2>>);
static_assert(RubiksMoveGenerator<SimpleMoveGenerator<State3>>);


template<SolvableState StateType>
class SmartMoveGenerator {
public:
    using state_t = StateType;

private:
    const BFSNode<StateType> &initial_;
    std::vector<BFSNode<StateType>> nextStates_;

    void initiateNextStates();
    std::span<const typename StateType::move_t> getPossibleMoves() const;

public:
    explicit SmartMoveGenerator(const BFSNode<StateType> &state);

    auto begin() { return nextStates_.begin(); }
    auto end() { return nextStates_.end(); }
    auto cbegin() const { return nextStates_.begin(); }
    auto cend() const { return nextStates_.end(); }
};

template<SolvableState StateType>
std::span<const typename StateType::move_t> SmartMoveGenerator<StateType>::getPossibleMoves() const {
    if (initial_.moves.empty())
        return getAllMoves<typename StateType::move_t>();

    return getFilteredMoves(initial_.moves.back());
}


template<SolvableState StateType>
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


template<SolvableState StateType>
SmartMoveGenerator<StateType>::SmartMoveGenerator(const BFSNode<StateType> &state) : initial_(state) {
    initiateNextStates();
}

static_assert(RubiksMoveGenerator<SmartMoveGenerator<State2>>);
static_assert(RubiksMoveGenerator<SmartMoveGenerator<NCState2>>);
static_assert(RubiksMoveGenerator<SmartMoveGenerator<State3>>);

#endif // CPPCLASS_MOVEGENERATOR_H

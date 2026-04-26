
#ifndef CPPCLASS_MOVEGENERATOR_H
#define CPPCLASS_MOVEGENERATOR_H

#include "../state/2x2/NCState2.h"
#include "../state/3x3/State3.h"


/// Class used for encapsulation the State in BFSSolver internal methods
template<SolvableState State>
struct BFSNode {
    State state;
    State::move_t lastMove;
    size_t parentNodeIndex;
};


/**
 *  Represents a class, that is able to generate new states from an initial one
 *  Works as a iterator.
 *  Intended usage is:
 *  BFSNode<StateType> initial;
 *  for (const auto& nextNode : RubiksMoveGenerator(initial)) {
 *      handleNode(nextNode)
 *  }
 */
template<typename Generator>
concept RubiksMoveGenerator =
    requires { typename Generator::state_t; } &&
    SolvableState<typename Generator::state_t> &&
    std::constructible_from<Generator, const BFSNode<typename Generator::state_t> &> &&
  std::ranges::input_range<Generator> &&
  std::same_as<std::ranges::range_value_t<Generator>, BFSNode<typename Generator::state_t>>;


template<typename Derived, SolvableState StateType, size_t N>
class MoveGeneratorBase {
public:
    using state_t = StateType;
    using move_t = typename StateType::move_t;

protected:
    const BFSNode<StateType> &initial_;
    std::array<BFSNode<StateType>, N> nextStates_;

    void generate() {
        auto &derived = static_cast<const Derived &>(*this);
        auto moves = derived.getMoves(initial_);

        size_t i = 0;
        for (auto move: moves) {
            auto newState = initial_.state;
            newState.makeMove(move);

            nextStates_[i++] = BFSNode<StateType>{std::move(newState), move, static_cast<size_t>(-1)};
        }
    }

public:
    explicit MoveGeneratorBase(const BFSNode<StateType> &state) : initial_(state) { generate(); }

    auto begin() { return nextStates_.begin(); }
    auto end() { return nextStates_.end(); }

    auto cbegin() const { return nextStates_.cbegin(); }
    auto cend() const { return nextStates_.cend(); }
};


template<SolvableState StateType>
class SimpleMoveGenerator : public MoveGeneratorBase<SimpleMoveGenerator<StateType>, StateType,
                                                     getAllMoves<typename StateType::move_t>().size()> {

    using Base = MoveGeneratorBase<SimpleMoveGenerator, StateType, getAllMoves<typename StateType::move_t>().size()>;

public:
    using Base::Base;

    static constexpr auto getMoves(const BFSNode<StateType> &) {
        return getAllMoves<typename StateType::move_t>();
    }
};

template<SolvableState StateType>
class SmartMoveGenerator :
public MoveGeneratorBase<
    SmartMoveGenerator<StateType>,
    StateType,
    getFilteredMovesSize<typename StateType::move_t>()
> {
    using Base = MoveGeneratorBase<SmartMoveGenerator, StateType, getFilteredMovesSize<typename StateType::move_t>()>;

public:
    using Base::Base;

    static constexpr auto getMoves(const BFSNode<StateType> &node) {
        return getFilteredMoves(node.lastMove);
    }
};

static_assert(RubiksMoveGenerator<SimpleMoveGenerator<State2>>);
static_assert(RubiksMoveGenerator<SimpleMoveGenerator<NCState2>>);
static_assert(RubiksMoveGenerator<SimpleMoveGenerator<State3>>);

static_assert(RubiksMoveGenerator<SmartMoveGenerator<State2>>);
static_assert(RubiksMoveGenerator<SmartMoveGenerator<NCState2>>);
static_assert(RubiksMoveGenerator<SmartMoveGenerator<State3>>);

#endif // CPPCLASS_MOVEGENERATOR_H


#ifndef CPPCLASS_MOVEGENERATOR_H
#define CPPCLASS_MOVEGENERATOR_H

#include "../State2.h"

struct BFSState {
    State2 state;
    std::vector<Move> moves;
};


/// Represents a class, that is able to generate new states from an initial one
template<typename Generator>
concept Rubiks2x2MoveGenerator =
    std::constructible_from<Generator, const BFSState&> &&
    std::ranges::input_range<Generator> &&
    std::same_as<std::ranges::range_value_t<Generator>, BFSState>;


class SimpleMoveGenerator {

    const BFSState &initial_;
    static constexpr size_t count_ = POSSIBLE_MOVES.size();
    std::array<BFSState, count_> nextStates_;


public:
    explicit SimpleMoveGenerator(const BFSState &state) : initial_(state) {
        for (int i = 0; i < count_; ++i) {
            Move move = POSSIBLE_MOVES[i];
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
    // WARNING: wanted to try warning comment

};

static_assert(Rubiks2x2MoveGenerator<SimpleMoveGenerator>);


#endif // CPPCLASS_MOVEGENERATOR_H

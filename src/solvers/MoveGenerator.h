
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



class SmartMoveGenerator {
    const BFSState &initial_;
    std::vector<BFSState> nextStates_;

    void initiateNextStates();
    std::span<const Move> getPossibleMoves();

public:
    explicit SmartMoveGenerator(const BFSState &state);

    auto begin() { return nextStates_.begin(); }
    auto end() { return nextStates_.end(); }
    auto cbegin() const { return nextStates_.begin(); }
    auto cend() const { return nextStates_.end(); }
};


inline std::span<const Move> SmartMoveGenerator::getPossibleMoves() {
    if (initial_.moves.empty())
        return POSSIBLE_MOVES;

    const CubeFace lastMoveLayer = layer(initial_.moves.back());

    return filteredMovesLookup(lastMoveLayer);
}

inline void SmartMoveGenerator::initiateNextStates() {
    const auto possibleMoves = getPossibleMoves();

    for (auto move : possibleMoves) {
        auto newState = initial_.state;
        newState.makeMove(move);
        auto newMoves = initial_.moves;
        newMoves.push_back(move);

        nextStates_.emplace_back( newState, std::move(newMoves));
    }
}


inline SmartMoveGenerator::SmartMoveGenerator(const BFSState &state) : initial_(state) {
    initiateNextStates();
}

static_assert(Rubiks2x2MoveGenerator<SmartMoveGenerator>);

#endif // CPPCLASS_MOVEGENERATOR_H


#ifndef CPPCLASS_MOVEGENERATOR_H
#define CPPCLASS_MOVEGENERATOR_H

#include "../State2.h"

template<typename Generator>
concept Rubiks2x2MoveGenerator =
    std::constructible_from<Generator, const State2&> &&
    std::ranges::range<State2>;

constexpr std::array<Move, 9> possibleMoves_ = {
    Move::R,
    Move::R2,
    Move::Rp,
    Move::U,
    Move::U2,
    Move::Up,
    Move::F,
    Move::F2,
    Move::Fp
};


class SimpleMoveGenerator {
private:
    const State2 &initial_;
    static constexpr size_t count_ = possibleMoves_.size();
    std::array<State2, count_> nextMoves_;
public:
    explicit SimpleMoveGenerator(const State2 &state) : initial_(state) {
        for (int i = 0; i < count_; ++i) {
            auto newMove = initial_;
            newMove.makeMove(possibleMoves_[i]);
            nextMoves_[i] = newMove;
        }
    }

    auto begin() { return nextMoves_.begin(); }
    auto end() { return nextMoves_.begin(); }
    auto cbegin() const { return nextMoves_.begin(); }
    auto cend() const { return nextMoves_.begin(); }
    // WARNING: wanted to try warning comment

};


#endif // CPPCLASS_MOVEGENERATOR_H

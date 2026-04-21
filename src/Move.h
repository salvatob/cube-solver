
#ifndef CPPCLASS_MOVE_H
#define CPPCLASS_MOVE_H
#include <cassert>
#include <cstdint>
#include <vector>


enum class CubeFace {
    // Ordering is VERY important
    UP = 0,
    LEFT,
    FRONT,
    RIGHT,
    BACK,
    DOWN
};

enum class Color : std::uint8_t {
    UNKNOWN = 0,
    R,
    G,
    W,
    Y,
    B,
    O
};

constexpr Color bitsToColor(size_t bits) {
    assert(bits < 0b111);
    return static_cast<Color>(bits);
}

enum class Move : std::uint8_t {
    R, R2, Rp,
    U, U2, Up,
    F, F2, Fp
};

enum class RotationMove : std::uint8_t {
    Identity, // Identity must be first because it is the default value
    X, X2, Xp,
    Y, Y2, Yp,
    Z, Z2, Zp
};

std::ostream& operator<<(std::ostream& os, const Move& m);


inline Move parseMove(std::string_view move) {
    if (move == "R") return Move::R;
    if (move == "R2") return Move::R2;
    if (move == "Rp" || move == "R'") return Move::Rp;

    if (move == "U") return Move::U;
    if (move == "U2") return Move::U2;
    if (move == "Up" || move == "U'") return Move::Up;

    if (move == "F") return Move::F;
    if (move == "F2") return Move::F2;
    if (move == "Fp" || move == "F'") return Move::Fp;
    throw std::invalid_argument("invalid move signature");
}

constexpr std::array POSSIBLE_MOVES = {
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

constexpr CubeFace layer(Move m) {
    switch (m) {
        case Move::R:   return CubeFace::RIGHT;
        case Move::R2:  return CubeFace::RIGHT;
        case Move::Rp:  return CubeFace::RIGHT;
        case Move::U:   return CubeFace::UP;
        case Move::U2:  return CubeFace::UP;
        case Move::Up:  return CubeFace::UP;
        case Move::F:   return CubeFace::FRONT;
        case Move::F2:  return CubeFace::FRONT;
        case Move::Fp:  return CubeFace::FRONT;
    }
    throw std::invalid_argument("Move is not supported for function \"layer()\"");
}


constexpr size_t FILTERED_MOVES_SIZE = POSSIBLE_MOVES.size() - 3;

/// Returns all moves, that would move different layer that m
constexpr auto filteredMoves(Move m) {
    auto forbiddenLayer = layer(m);

    size_t i = 0;
    std::array<Move, FILTERED_MOVES_SIZE> result{};
    for (auto move : POSSIBLE_MOVES) {
        if (layer(move) != forbiddenLayer) {
            result[i++] = move;
        }
    }

    return result;
}

static_assert(layer(Move::F2) == CubeFace::FRONT);
constexpr auto withoutF = filteredMoves(Move::F);
static_assert(std::ranges::find(withoutF, Move::F) == withoutF.end());
static_assert(std::ranges::find(withoutF, Move::R) != withoutF.end());



constexpr std::array<std::array<Move, FILTERED_MOVES_SIZE>, 3> FILTERED_MOVES_LOOKUP = [] {
    std::array<std::array<Move, FILTERED_MOVES_SIZE>, 3> result{};
    result[0] = filteredMoves(Move::R);
    result[1] = filteredMoves(Move::U);
    result[2] = filteredMoves(Move::F);
    return result;
}();

constexpr const std::array<Move, FILTERED_MOVES_SIZE>& filteredMovesLookup(CubeFace layer) {
    switch (layer) {
        case CubeFace::RIGHT:   return FILTERED_MOVES_LOOKUP[0];
        case CubeFace::UP:      return FILTERED_MOVES_LOOKUP[1];
        case CubeFace::FRONT:   return FILTERED_MOVES_LOOKUP[2];
        default:
            throw std::invalid_argument("This layer has no filtered moves lookup.");
    }
}


#endif // CPPCLASS_MOVE_H

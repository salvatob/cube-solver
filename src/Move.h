#ifndef CPPCLASS_MOVE_H
#define CPPCLASS_MOVE_H
#include <array>
#include <cassert>
#include <cstdint>
#include <iosfwd>
#include <stdexcept>
#include <vector>

/// Enum representing cube faces/layers
enum class CubeFace {
    // Ordering is VERY important
    UP = 0,
    LEFT,
    FRONT,
    RIGHT,
    BACK,
    DOWN
};


/// Enum representing all colors of the cube stricker
enum class Color : std::uint8_t {
    UNKNOWN = 0,
    R,
    G,
    W,
    Y,
    B,
    O
};

std::ostream &operator<<(std::ostream &os, Color c);
std::ostream &printShort(std::ostream &os, Color c);

constexpr Color bitsToColor(size_t bits) {
    assert(bits < 0b111);
    return static_cast<Color>(bits);
}

/// Enum representing all possible moves for a 2x2 cube
enum class Move2 : std::uint8_t {
    R, R2, Rp,
    U, U2, Up,
    F, F2, Fp
};

/// Enum representing all possible moves for a 2x2 cube
enum class RotationMove : std::uint8_t {
    Identity, // Identity must be first because it is the default value
    X, X2, Xp, // Do not change ordering
    Y, Y2, Yp,
    Z, Z2, Zp
};

std::ostream &operator<<(std::ostream &os, const RotationMove &m);
std::ostream &operator<<(std::ostream &os, const Move2 &m);


constexpr std::array POSSIBLE_2x2_MOVES = {
    Move2::R,
    Move2::R2,
    Move2::Rp,
    Move2::U,
    Move2::U2,
    Move2::Up,
    Move2::F,
    Move2::F2,
    Move2::Fp
};

constexpr CubeFace layer(Move2 m) {
    switch (m) {
        case Move2::R:   return CubeFace::RIGHT;
        case Move2::R2:  return CubeFace::RIGHT;
        case Move2::Rp:  return CubeFace::RIGHT;
        case Move2::U:   return CubeFace::UP;
        case Move2::U2:  return CubeFace::UP;
        case Move2::Up:  return CubeFace::UP;
        case Move2::F:   return CubeFace::FRONT;
        case Move2::F2:  return CubeFace::FRONT;
        case Move2::Fp:  return CubeFace::FRONT;
    }
    throw std::invalid_argument("Move is not supported for function \"layer()\"");
}


/// Enum representing all possible moves for a 3x3 cube
enum class Move3 : std::uint8_t {
// WARNING - DO NOT CHANGE ORDERING because of serialization
    U, U2, Up,
    L, L2, Lp,
    F, F2, Fp,
    R, R2, Rp,
    B, B2, Bp,
    D, D2, Dp
};

std::ostream &operator<<(std::ostream &os, const Move3 &m);


/// Deconstructs a move into face/layer index, and how much to turn (1 means 90° clockwise...)
constexpr std::tuple<uint8_t, uint8_t> deconstructMove(Move3 m) {
    auto i = static_cast<uint8_t>(m);
    return {i / 3, i % 3 + 1};
}

/// Deconstructs a rotationMove into direction index, and how much to turn (1 means 90° ...)
constexpr std::tuple<uint8_t, uint8_t> deconstructRotation(RotationMove r) {
    if (r == RotationMove::Identity)
        throw std::invalid_argument("deconstructRotation(RotationMove) - cannot destruct Identity rotation");
    auto i = static_cast<uint8_t>(r) - 1; // - 1 because first RotationMove is Identity
    return {i / 3, i % 3 + 1};
}


// TODO I am pretty proud of this template magic
/// Template method that parses the expected move from a string. Deleted by default, needs explicit type implementation
template<typename MoveType>
MoveType parseMove(const std::string_view move) = delete;


template<>
constexpr Move2 parseMove<Move2>(const std::string_view move) {
    if (move == "R") return Move2::R;
    if (move == "R2") return Move2::R2;
    if (move == "Rp" || move == "R'") return Move2::Rp;

    if (move == "U") return Move2::U;
    if (move == "U2") return Move2::U2;
    if (move == "Up" || move == "U'") return Move2::Up;

    if (move == "F") return Move2::F;
    if (move == "F2") return Move2::F2;
    if (move == "Fp" || move == "F'") return Move2::Fp;
    throw std::invalid_argument("Invalid move signature : {" + std::string(move) + "}");
}

template<>
constexpr Move3 parseMove<Move3>(const std::string_view str) {
    static constexpr std::string_view layers = "ULFRBD";

    if (str.empty() || str.length() > 2)
        throw std::invalid_argument("Invalid Move3 string");

    char layer = str[0];
    size_t layerIndex = layers.find(layer);

    if (layerIndex == std::string::npos)
        throw std::invalid_argument("Invalid Move3 string");

    uint8_t offset = 0;
    if (str.length() == 2) {
        switch (str[1]) {
            case '2' : offset = 1; break;
            case '\'': offset = 2; break;
            default : throw std::invalid_argument("Invalid Move3 string");
        }
    }

    uint8_t move = layerIndex * 3 + offset;
    return Move3{move};
}

constexpr size_t FILTERED_2x2_MOVES_SIZE = POSSIBLE_2x2_MOVES.size() - 3;
constexpr uint8_t FILTERED_3x3_MOVES_SIZE = 18 - 3;

namespace moveLookupSetup {

    /// Returns all moves, that would move different layer that m
    constexpr auto filteredMoves(CubeFace layer) {
        auto layerIndex = static_cast<size_t>(layer);
        std::array<Move3, FILTERED_3x3_MOVES_SIZE> moves{};
        for (int i = 0; i < FILTERED_3x3_MOVES_SIZE; ++i) {
            if (i >= layerIndex * 3)
                moves[i] = static_cast<Move3>(i + 3);
            else
                moves[i] = static_cast<Move3>(i);
        }
        return moves;
    }

    constexpr auto make_lookup() -> std::array<std::array<Move3, FILTERED_3x3_MOVES_SIZE>, 6> {
        std::array<std::array<Move3, FILTERED_3x3_MOVES_SIZE>, 6> result{};
        for (int i = 0; i < 6; ++i) {
            result[i] = filteredMoves(static_cast<CubeFace>(i));
        }
        return result;
    }

    constexpr auto FILTERED_3x3_MOVES_LOOKUP = make_lookup();


    /// Returns all moves, that would move different layer that m
    constexpr auto filteredMoves(Move2 m) {
        auto forbiddenLayer = layer(m);

        size_t i = 0;
        std::array<Move2, FILTERED_2x2_MOVES_SIZE> result{};
        for (auto move: POSSIBLE_2x2_MOVES) {
            if (layer(move) != forbiddenLayer) {
                result[i++] = move;
            }
        }
        return result;
    }

    static_assert(layer(Move2::F2) == CubeFace::FRONT);
    constexpr auto withoutF = filteredMoves(Move2::F);
    static_assert(std::ranges::find(withoutF, Move2::F) == withoutF.end());
    static_assert(std::ranges::find(withoutF, Move2::R) != withoutF.end());


    constexpr std::array<std::array<Move2, FILTERED_2x2_MOVES_SIZE>, 3> FILTERED_2x2_MOVES_LOOKUP = [] {
        std::array<std::array<Move2, FILTERED_2x2_MOVES_SIZE>, 3> result{};
        result[0] = filteredMoves(Move2::R);
        result[1] = filteredMoves(Move2::U);
        result[2] = filteredMoves(Move2::F);
        return result;
    }();

    [[nodiscard]] constexpr auto generateAllMove3() {
        std::array<Move3, 18> result{};

        for (size_t i = 0; i < 18; ++i) {
            result[i] = static_cast<Move3>(i);
        }

        return result;
    }

    inline constexpr std::array<Move3, 18> POSSIBLE_3X3_MOVES = generateAllMove3();
} // namespace moveLookupSetup

constexpr const auto &getFilteredMoves(Move2 m) {
    auto l = layer(m);
    switch (l) {
        case CubeFace::RIGHT:   return moveLookupSetup::FILTERED_2x2_MOVES_LOOKUP[0];
        case CubeFace::UP:      return moveLookupSetup::FILTERED_2x2_MOVES_LOOKUP[1];
        case CubeFace::FRONT:   return moveLookupSetup::FILTERED_2x2_MOVES_LOOKUP[2];
        default:
            throw std::invalid_argument("This layer has no filtered moves lookup.");
    }
}

/// Dereference a static lookup table for filtered moves. Deleted by default, must be explicitely implemented for each
/// new type
template<typename>
constexpr size_t getFilteredMovesSize() = delete;

template<>
constexpr size_t getFilteredMovesSize<Move2>() {
    return FILTERED_2x2_MOVES_SIZE;
}

template<>
constexpr size_t getFilteredMovesSize<Move3>() {
    return FILTERED_3x3_MOVES_SIZE;
}


/// Returns all moves, that would move a different layer that the move m
constexpr const auto &getFilteredMoves(Move3 m) {
    auto [layerIndex, _] = deconstructMove(m);
    return moveLookupSetup::FILTERED_3x3_MOVES_LOOKUP[layerIndex];
}

/// Dereference a static lookup table for all possible moves. Deleted by default, must be explicitely implemented for each new type
template <typename M>
constexpr const auto& getAllMoves() = delete;

template<>
constexpr const auto &getAllMoves<Move2>() {
    return POSSIBLE_2x2_MOVES;
}

template<>
constexpr const auto &getAllMoves<Move3>() {
    return moveLookupSetup::POSSIBLE_3X3_MOVES;
}


#endif // CPPCLASS_MOVE_H

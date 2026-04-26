#ifndef CPPCLASS_STATESHARED_H
#define CPPCLASS_STATESHARED_H
#include <concepts>
#include <ostream>
#include <ranges>
#include "../Move.h"

namespace StateShared {
    /// Requires a state to be able to be rotated
    template<typename S>
    concept NormalizableState = requires(const S &cs, S &s, const RotationMove rot) {
        { cs.isNormalized() } -> std::same_as<bool>;
        { s.makeRotation(rot) } -> std::same_as<void>;
    };


    /// Tries all rotation of the cube until isNormalized() returns true
    template<NormalizableState S>
    std::tuple<RotationMove, RotationMove> normalize(S &s) {
        if (s.isNormalized())
            return {};
        auto primaryMoves = {RotationMove::Identity, RotationMove::X, RotationMove::X2,
                             RotationMove::Xp,       RotationMove::Z, RotationMove::Zp};
        auto secondaryMoves = {RotationMove::Identity, RotationMove::Y, RotationMove::Y2, RotationMove::Yp};


        for (auto firstMove: primaryMoves) {
            for (auto secondMove: secondaryMoves) {
                S copy = s;
                copy.makeRotation(firstMove);
                copy.makeRotation(secondMove);

                if (copy.isNormalized()) {
                    // rotate the actual state so it is normalized
                    s.makeRotation(firstMove);
                    s.makeRotation(secondMove);
                    return {firstMove, secondMove};
                }
            }
        }
        throw std::logic_error("Can't normalize state, it is probably in an incorrect format");
    }
} // namespace StateShared

/// Requires the type has ostream << operator
template<typename T>
concept Printable = requires(std::ostream &os, const T &t) {
    { os << t } -> std::same_as<std::ostream &>;
};

/// A simple struct representing RotationMoves and Moves of a Scramble solution
template<Printable Move>
struct Solution {
    std::tuple<RotationMove, RotationMove> Rotations = {RotationMove::Identity, RotationMove::Identity};
    std::vector<Move> Moves;
};


template<Printable Move>
std::ostream &operator<<(std::ostream &os, const Solution<Move> &s) {
    // TODO print the rotation moves more clearly
    if (s.Rotations != std::make_tuple(RotationMove::Identity, RotationMove::Identity)) {
        os << std::get<0>(s.Rotations) << " " << std::get<1>(s.Rotations) << std::endl;
    }
    for (const auto &move: s.Moves) {
        os << move << " ";
    }
    os << std::endl;
    return os;
}

/// Ensures type has std::hash<T> implemented
template<typename T>
concept Hashable = requires(const T &cr) {
    { std::hash<T>{}(cr) } -> std::convertible_to<size_t>;
};

/// Represents a state, that implements methods to turn/move the cube, check if it is solved etc.
template<typename State>
concept SolvableState =
        std::equality_comparable<State> && Hashable<State> &&
        requires(State &s, const State &cs, const typename State::move_t m) {
            typename State::move_t;

            { cs.isSolved() } -> std::same_as<bool>;
            { s.makeMove(m) } -> std::same_as<void>;

            { getFilteredMoves(m) } -> std::ranges::input_range;
            requires std::same_as<std::ranges::range_value_t<decltype(getFilteredMoves(m))>, typename State::move_t>;
        };

/// Turns the cube multiple times by a sequence of moves
template<SolvableState State, std::ranges::input_range Range>
    requires std::same_as<std::ranges::range_value_t<Range>, typename State::move_t>
void executeMoves(State &s, Range moves) {
    for (auto m: moves) {
        s.makeMove(m);
    }
}


/// Turns the cube multiple times by a sequence of moves in their string representation
template<SolvableState State>
void executeMoves(State &s, std::string moves) {
    auto split = moves | std::ranges::views::split(' ') |
                 std::ranges::views::filter([](auto &&x) { return !x.empty(); }) |
                 std::ranges::views::transform([](auto &&m) -> State::move_t {
                     return parseMove<typename State::move_t>(std::string_view(m));
                 });
    executeMoves(s, split);
}

/// Ensures the type is parsable from string
template<typename State>
concept ParsableState = requires(State &s, const State &cs, const size_t index, std::ostream &os) {
    typename State::color_t;
    { State::SIZE } -> std::same_as<const std::size_t &>;
    { State::NUM_OF_STICKERS } -> std::same_as<const std::size_t &>;

    { s[index] } -> std::same_as<typename State::color_t &>;
    { cs[index] } -> std::same_as<typename State::color_t>;
};


#endif // CPPCLASS_STATESHARED_H

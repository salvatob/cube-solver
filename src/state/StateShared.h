#ifndef CPPCLASS_STATESHARED_H
#define CPPCLASS_STATESHARED_H
#include <concepts>
#include <ostream>

#include "../Move.h"
#include "2x2/State2Concept.h"

namespace StateShared {
    template<typename S>
    concept NormalizableState = requires(const S &cs, S &s, RotationMove rot) {
        { cs.isNormalized() } -> std::same_as<bool>;
        { s.makeRotation(rot) } -> std::same_as<void>;
    };


    template<NormalizableState S>
    std::tuple<RotationMove, RotationMove> normalize(S &s) {
        if (s.isNormalized()) return {};
        auto primaryMoves = {RotationMove::Identity, RotationMove::X, RotationMove::X2, RotationMove::Xp, RotationMove::Z, RotationMove::Zp};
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

template<typename T>
concept Printable = requires(std::ostream &os, const T &t) {
    { os << t } -> std::same_as<std::ostream &>;
};

template<Printable Move>
struct Solution {
    std::tuple<RotationMove, RotationMove> Rotations = {RotationMove::Identity, RotationMove::Identity};
    std::vector<Move> Moves;
};


// TODO print the rotation moves more clearly
template<Printable Move>
std::ostream &operator<<(std::ostream &os, const Solution<Move> &s) {
    if (s.Rotations != std::make_tuple(RotationMove::Identity, RotationMove::Identity)) {
        os << std::get<0>(s.Rotations) << " " << std::get<1>(s.Rotations) << std::endl;
    }
    for (const auto &move: s.Moves) {
        os << move << " ";
    }
    os << std::endl;
    return os;
}

template<typename T>
concept Hashable = requires(const T &cr) {
    { std::hash<T>{}(cr) } -> std::convertible_to<size_t>;
};

template<typename State>
concept SolvableState =
    std::equality_comparable<State> &&
    Hashable<State> &&
    requires(State &s, const State &cs, const typename State::move_t m) {
    typename State::move_t;

    { cs.isSolved() } -> std::same_as<bool>;
    { s.makeMove(m) } -> std::same_as<void>;

    { getFilteredMoves(m) } -> std::ranges::input_range;
    requires std::same_as<
        std::ranges::range_value_t<decltype(getFilteredMoves(m))>,
        typename State::move_t
    >;
};

template<SolvableState State, std::ranges::input_range Range>
requires std::same_as<std::ranges::range_value_t<Range>, typename State::move_t>
void executeMoves(State &s, Range moves) {
    for (auto m: moves) {
        s.makeMove(m);
    }
}

template<SolvableState State>
void executeMoves(State& s, std::string moves) {
    auto split = moves |
        std::ranges::views::split(' ') |
        std::ranges::views::filter([](auto&& x){return ! x.empty();}) |
        std::ranges::views::transform([](auto&& m) -> State::move_t {
            return parseMove<typename State::move_t>(std::string_view(m));
        });
    executeMoves(s, split);
}

template<typename State>
concept ParsableState = requires(State &s, const State &cs, const size_t index, std::ostream& os) {
    typename State::color_t;
    { State::SIZE } -> std::same_as<const std::size_t &>;
    { State::NUM_OF_STICKERS } -> std::same_as<const std::size_t &>;

    { s[index] } -> std::same_as<typename State::color_t &>;
    { cs[index] } -> std::same_as<typename State::color_t>;

    // { cs.printStickers(os) } -> std::same_as<void>;
};

// template<ParsableState State>
// void printStickers(const State &s, std::ostream& os = std::cout) {
//
// }


#endif // CPPCLASS_STATESHARED_H

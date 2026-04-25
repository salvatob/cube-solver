
#ifndef CPPCLASS_NCSTATE_H
#define CPPCLASS_NCSTATE_H
#include <bitset>
#include <cstdint>
#include <iomanip>

#include "State2.h"


/// Normalizes Compressed State class aims to reduce the memory footprint
/// of individual state as well as make it trivially hashable
class NCState2 {
    std::uint64_t data_ = 0;

    constexpr static size_t STICKER_BIT_SIZE = 3;
    constexpr static size_t SINGLE_STICKER_MASK = 0b111;
    constexpr static size_t SOLVED_STICKER_STATE = 0b100100100101101101001001001001010010010010110110110011011011011;

    static constexpr size_t calculateIndex(size_t index);

    constexpr void set(size_t index, uint8_t colorBits);
    constexpr uint8_t get(size_t index) const;

    void cycleStickers(std::array<size_t, 4> perm);
    void swapStickers(std::array<size_t, 2> pair);

public:
    using move_t = Move2;

    NCState2() = default;

    constexpr bool isSolved() const;

    constexpr explicit NCState2(State2 s);

    std::ostream& print(std::ostream &os = std::cout) const;
    std::ostream& printBits(std::ostream &os = std::cout) const;
    std::string toString() const;

    State2 toSimple() const;


    void makeMove(Move2 m);
    void RMove();
    void UMove();
    void FMove();
    void R2Move();
    void U2Move();
    void F2Move();
    void RpMove();
    void UpMove();
    void FpMove();


    friend inline std::strong_ordering operator<=>(const NCState2 &a, const NCState2 &b);
    friend struct std::hash<NCState2>;

};


inline std::strong_ordering operator<=>(const NCState2 &a, const NCState2 &b) {
    return a.data_ <=> b.data_;
}

template<>
struct std::hash<NCState2> {
    size_t operator()(const NCState2 &state) const noexcept {
        return state.data_;
    }
};

static_assert(State2x2<NCState2>);
static_assert(Hashable<NCState2>);
static_assert(SolvableState<NCState2>);

constexpr bool NCState2::isSolved() const {
    return data_ == SOLVED_STICKER_STATE;
}

constexpr NCState2::NCState2(State2 s) {
    if (!s.isNormalized()) throw std::invalid_argument(
    "State2 s must be normalized before turning into NCSState2");
    for (size_t i = 0; i < State2::NUM_OF_STICKERS; ++i) {
        uint8_t colorBits = static_cast<uint8_t>(s.stickers_[i]);
        set(i, colorBits);
        // std::cout << std::setw (4) << i << " :";
        // printBits();
    }
}


/// Stickers are indexed the same way as the 'normal' State2 class,
/// index shift should be left to the method.
/// If called on a FIXED sticker index (6,19,22), it does NOTHING
constexpr void NCState2::set(size_t index, uint8_t colorBits) {
    if (index == 6 || index == 19 || index == 22) return;
    std::uint64_t bits = colorBits;
    auto offset = calculateIndex(index) * STICKER_BIT_SIZE;
    data_ &= ~(SINGLE_STICKER_MASK << offset);
    data_ |= (bits << offset);
}


/// Get bits of
constexpr uint8_t NCState2::get(size_t index) const {
    if (index == 6) return static_cast<uint8_t>(Color::O);
    if (index == 19) return static_cast<uint8_t>(Color::B);
    if (index == 22) return static_cast<uint8_t>(Color::Y);

    size_t dataIndex = calculateIndex(index) * STICKER_BIT_SIZE;
    return (data_ >> dataIndex) & SINGLE_STICKER_MASK;
}


/// Utility for correctly indexing into the actual stickers data.
constexpr size_t NCState2::calculateIndex(size_t index) {
    int index_offset = 0;
    if (index >= 6) {
        index_offset = -1;
    }
    if (index >= 19) {
        index_offset = -2;
    }

    if (index >= 22) {
        index_offset = -3;
    }

    return index_offset + index;
}




#endif // CPPCLASS_NCSTATE_H

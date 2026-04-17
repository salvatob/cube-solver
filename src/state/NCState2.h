
#ifndef CPPCLASS_NCSTATE_H
#define CPPCLASS_NCSTATE_H
#include <cstdint>
#include <iomanip>

#include "State2.h"


/// Normalizes Compressed State class aims to reduce the memory footprint
/// of individual state as well as make it trivially hashable
class NCState2 {
    std::uint64_t data_ = 0;

    constexpr static size_t STICKER_BIT_SIZE = 3;
    constexpr static size_t SINGLE_STICKER_MASK = 0b111;
    constexpr static size_t SOLVED_STICKER_STATE = 0b011011011001001001101101101101110110110110010010010100100100100;

    NCState2() = default;
    static constexpr size_t calculateIndex(size_t index);
    constexpr void set(size_t index, uint8_t colorBits);
    // constexpr uint8_t get(size_t index);

public:
    constexpr bool isSolved() const;
    constexpr Color operator[](size_t index) const;

    constexpr explicit NCState2(State2 s);

    std::ostream& print(std::ostream &os = std::cout) const;
    std::ostream& print_bits(std::ostream &os = std::cout) const;
    std::string toString() const;

    constexpr void makeMove(Move m);
    constexpr void RMove();
    constexpr void UMove();
    constexpr void FMove();
    constexpr void R2Move();
    constexpr void U2Move();
    constexpr void F2Move();
    constexpr void RpMove();
    constexpr void UpMove();
    constexpr void FpMove();

};

static_assert(State2x2<NCState2>);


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
        // print();
    }
}


/// Stickers are indexed the same way as the 'normal' State2 class,
/// index shift should be left to the method.
/// If called on a FIXED sticker index (6,19,22), it does NOTHING
constexpr void NCState2::set(size_t index, uint8_t colorBits) {
    std::uint64_t bits = colorBits;
    if (index == 6 || index == 19 || index == 22) return;
    auto offset = index * STICKER_BIT_SIZE;
    data_ |= (bits << offset);
}


// constexpr uint8_t NCState2::get(size_t index) {
//     if (index == 6) return static_cast<uint8_t>(Color::O);
//     if (index == 19) return static_cast<uint8_t>(Color::B);
//     if (index == 22) return static_cast<uint8_t>(Color::Y);
//
//     return
// }

// /// Utility for correctly indexing into the actual stickers data.
// /// Use only for
// constexpr size_t NCState2::calculateIndex(size_t index) {
//     int index_offset = 0;
//     if (index >= 6) {
//         index_offset = -1;
//     }
//     if (index >= 19) {
//         index_offset = -2;
//     }
//
//     if (index >= 22) {
//         index_offset = -3;
//     }
//
//     return index_offset + index;
// }


constexpr Color NCState2::operator[](size_t index) const {
    if (index == 6)  // Left sticker of the fixed corner
        return Color::O;

    if (index == 19)  // Back sticker of the fixed corner
        return Color::B;

    if (index == 22)  // Bottom sticker of the fixed corner
        return Color::Y;

    // auto finalIndex = calculateIndex(index);

    size_t colorBits = (data_ >> index) & SINGLE_STICKER_MASK ;
    return bitsToColor(colorBits);
}




#endif // CPPCLASS_NCSTATE_H

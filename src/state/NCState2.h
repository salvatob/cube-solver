
#ifndef CPPCLASS_NCSTATE_H
#define CPPCLASS_NCSTATE_H
#include <cstdint>

#include "State2.h"


/// Normalizes Compressed State class aims to reduce the memory footprint
/// of individual state as well as make it trivially hashable
class NCState2 {
    std::uint64_t data_ = 0;

    constexpr static size_t STICKER_BIT_SIZE = 3;
    constexpr static size_t SINGLE_STICKER_MASK = 0b111;

    NCState2() = default;
    static constexpr size_t calculateIndex(size_t index);
    constexpr void setSticker(size_t index, uint8_t colorBits);

public:
    constexpr bool isSolved() const;
    constexpr Color operator[](size_t index) const;

    constexpr explicit NCState2(State2 s);

    std::ostream & print(std::ostream &os = std::cout) const;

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

    // State2 toSimple() const;
};

static_assert(State2x2<NCState2>);


constexpr bool NCState2::isSolved() const {
    // TODO compare with a constant
    return false;
}

constexpr NCState2::NCState2(State2 s) {
    for (size_t i = 0; i < State2::NUM_OF_STICKERS; ++i) {
        auto colorBits = static_cast<uint8_t>(s.stickers_[i]);
        setSticker(i, colorBits);
    }
}


constexpr void NCState2::setSticker(size_t index, uint8_t colorBits) {
    if (index == 6 || index == 19 || index == 22) return;
    auto offset = index * STICKER_BIT_SIZE;
    data_ |= (colorBits << offset);
}

constexpr size_t NCState2::calculateIndex(size_t index) {
    size_t index_offset = 0;
    if (index >= 6) {
        index_offset += 1;
    }
    if (index >= 19) {
        index_offset += 1;
    }

    if (index >= 22) {
        index_offset += 1;
    }

    return (index_offset + index_offset) * STICKER_BIT_SIZE;
}


constexpr Color NCState2::operator[](size_t index) const {
    if (index == 6)  // Left sticker of the fixed corner
        return Color::O;

    if (index == 19)  // Back sticker of the fixed corner
        return Color::B;

    if (index == 22)  // Bottom sticker of the fixed corner
        return Color::Y;

    auto finalIndex = calculateIndex(index);

    size_t colorBits = (data_ >> finalIndex) & SINGLE_STICKER_MASK ;
    return bitsToColor(colorBits);
}




#endif // CPPCLASS_NCSTATE_H

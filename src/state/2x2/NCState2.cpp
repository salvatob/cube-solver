#include "NCState2.h"

#include <bitset>
std::string NCState2::toString() const {
    std::bitset<63> bits(data_);
    return bits.to_string();
}

State2 NCState2::toSimple() const {
    auto empty = State2();
    for (size_t i = 0; i < 24; i++) {
        empty.stickers_[i] = bitsToColor(get(i));
    }
    return empty;
}


std::ostream &NCState2::print(std::ostream &os) const {
    toSimple().print(os);
    return os;
}

std::ostream &NCState2::printBits(std::ostream &os) const {
    std::bitset<63> bits(data_);
    return os << bits << std::endl;
}

/// Cycles 4 stickers by their indices
/// Be careful that this method takes the permutation by value.
void NCState2::cycleStickers(std::array<size_t, 4> perm) {

    uint8_t temp = get(perm[0]);
    set(perm[0], get(perm[1]));
    set(perm[1], get(perm[2]));
    set(perm[2], get(perm[3]));
    set(perm[3], temp);
}

/// Cycles 4 stickers by their indices
/// Be careful that this method takes the permutation by value.
void NCState2::swapStickers(std::array<size_t, 2> pair) {
    uint8_t temp1 = get(pair[0]);
    set(pair[0], get(pair[1]));
    set(pair[1], temp1);
}

void NCState2::RMove() {
    cycleStickers({14, 15, 13, 12});
    cycleStickers({21, 18, 1, 9});
    cycleStickers({23, 16, 3, 11});
}

void NCState2::R2Move() {
    swapStickers({13, 14});
    swapStickers({12, 15});
    swapStickers({1, 21});
    swapStickers({9, 18});
    swapStickers({3, 23});
    swapStickers({11, 16});
}


void NCState2::RpMove() {
    cycleStickers({12, 13, 15, 14});
    cycleStickers({9, 1, 18, 21});
    cycleStickers({11, 3, 16, 23});
}

void NCState2::UMove() {
    cycleStickers({2, 3, 1, 0});
    cycleStickers({4, 8, 12, 16});
    cycleStickers({5, 9, 13, 17});
}

void NCState2::UpMove() {
    cycleStickers({0, 1, 3, 2});
    cycleStickers({16, 12, 8, 4});
    cycleStickers({17, 13, 9, 5});
}

void NCState2::U2Move() {
    swapStickers({0, 3});
    swapStickers({1, 2});
    swapStickers({4, 12});
    swapStickers({8, 16});
    swapStickers({5, 13});
    swapStickers({9, 17});
}

void NCState2::FMove() {
    cycleStickers({10, 11, 9, 8});
    cycleStickers({7, 21, 12, 2});
    cycleStickers({5, 20, 14, 3});
}

void NCState2::FpMove() {
    cycleStickers({8, 9, 11, 10});
    cycleStickers({2, 12, 21, 7});
    cycleStickers({3, 14, 20, 5});
}
void NCState2::F2Move() {
    swapStickers({9, 10});
    swapStickers({8, 11});
    swapStickers({2, 21});
    swapStickers({7, 12});
    swapStickers({3, 20});
    swapStickers({5, 14});
}


void NCState2::makeMove(Move2 m) {
    switch (m) {
        case Move2::R:
            RMove();
            break;
        case Move2::R2:
            R2Move();
            break;
        case Move2::Rp:
            RpMove();
            break;
        case Move2::U:
            UMove();
            break;
        case Move2::U2:
            U2Move();
            break;
        case Move2::Up:
            UpMove();
            break;
        case Move2::F:
            FMove();
            break;
        case Move2::F2:
            F2Move();
            break;
        case Move2::Fp:
            FpMove();
            break;
    }
}

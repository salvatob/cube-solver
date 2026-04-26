#include "Move.h"

#include <iosfwd>
#include <iostream>
#include <stdexcept>


std::ostream &operator<<(std::ostream &os, Color c) {
    switch (c) {
        case Color::R:  return os << "Red";
        case Color::G:  return os << "Green";
        case Color::B:  return os << "Blue";
        case Color::O:  return os << "Orange";
        case Color::W:  return os << "White";
        case Color::Y:  return os << "Yellow";
    }
    return os << "Unknown";
}


std::ostream &printShort(std::ostream &os, Color c) {
    switch (c) {
        case Color::R:  return os << "R";
        case Color::G:  return os << "G";
        case Color::B:  return os << "B";
        case Color::O:  return os << "O";
        case Color::W:  return os << "W";
        case Color::Y:  return os << "Y";
        default:        return os << "X";
    }
}


std::ostream &operator<<(std::ostream &os, const RotationMove &m) {
    switch (m) {
        case RotationMove::Identity:
            return os << "Identity";
        case RotationMove::X:
            return os << "X";
        case RotationMove::X2:
            return os << "X2";
        case RotationMove::Xp:
            return os << "X\'";
        case RotationMove::Y:
            return os << "Y";
        case RotationMove::Y2:
            return os << "Y2";
        case RotationMove::Yp:
            return os << "Y\'";
        case RotationMove::Z:
            return os << "Z";
        case RotationMove::Z2:
            return os << "Z2";
        case RotationMove::Zp:
            return os << "Z\'";
    }
    throw std::invalid_argument("Printing of an unsupported RotationMove value has been called");
}

std::ostream &operator<<(std::ostream &os, const Move2 &m) {
    switch (m) {
        case Move2::R   : return os << "R";
        case Move2::R2  : return os << "R2";
        case Move2::Rp  : return os << "R'";

        case Move2::U   : return os << "U";
        case Move2::U2  : return os << "U2";
        case Move2::Up  : return os << "U'";

        case Move2::F   : return os << "F";
        case Move2::F2  : return os << "F2";
        case Move2::Fp  : return os << "F'";
    }

    throw std::invalid_argument("Printing of an unsupported Move value has been called");
}


std::ostream &operator<<(std::ostream &os, const Move3 &m) {
    constexpr char LAYERS[] = "ULFRBD";
    auto raw = static_cast<std::underlying_type_t<Move3>>(m);
    os << LAYERS[raw / 3];

    switch (raw % 3) {
        case 0: return os;
        case 1: return os << '2';
        case 2: return os << '\'';
        default:throw std::logic_error("There is no way this gets called");
    }
}

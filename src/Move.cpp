#include "Move.h"

#include <stdexcept>
#include <iosfwd>
#include <iostream>


std::ostream& operator<<(std::ostream& os, Color c) {
    switch (c) {
        case Color::R:   return os << "Red";
        case Color::G: return os << "Green";
        case Color::B:  return os << "Blue";
        case Color::O:  return os << "Orange";
        case Color::W:  return os << "White";
        case Color::Y:  return os << "Yellow";
    }
    return os << "Unknown";
}


std::ostream& printShort(std::ostream& os, Color c) {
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


std::ostream& operator <<(std::ostream& os, const Move2& m) {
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
    os << LAYERS[raw/3];

    switch (raw % 3) {
        case 0: return os;
        case 1: return os << '2';
        case 2: return os << '\'';
        default:throw std::logic_error("There is no way this gets called");
    }
}

Move3 parseMove3(const std::string_view str) {
    // TODO make it constexpr
    const std::string layers = "ULFRBD";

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

/// Deconstructs a move into face/layer index, and how much to turn (1 means 90° clockwise...)
std::tuple<uint8_t, uint8_t> deconstructMove(Move3 m) {
    auto i = static_cast<uint8_t>(m);
    return {i/3,i%3+1};
}


#include "Parser.h"

#include <format>
Color CubeParser::charToColor(char c) {

    switch (c) {
        case 'R':  return Color::R;
        case 'G':  return Color::G;
        case 'B':  return Color::B;
        case 'O':  return Color::O;
        case 'W':  return Color::W;
        case 'Y':  return Color::Y;
        default:
                throw std::invalid_argument(
                    std::format("Provided color {} is not valid. Only RGBOWY are valid colors.", c)
                );
    }
}


State2 CubeParser::parse2(std::string_view input) {
    if (input.length() != State2::NUM_OF_STICKERS)
        throw std::invalid_argument(
            std::format(
                "Provided color string for 2x2 cube should have {} characters, but has {}.",
                State2::NUM_OF_STICKERS,
                input.length()
            )
        );

    auto state = State2();

    for (int i = 0; i < State2::NUM_OF_STICKERS; i++) {
        state.stickers_[i] = charToColor(input[i]);
    }

    return state;
}

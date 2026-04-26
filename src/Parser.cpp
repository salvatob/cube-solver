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
            throw invalid_color (
                std::format("Provided color {{{}}} is not valid. Only RGBOWY are valid color characters.", c)
            );
    }
}


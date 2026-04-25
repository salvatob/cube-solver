
#ifndef CPPCLASS_PARSER_H
#define CPPCLASS_PARSER_H
#include "state/2x2/State2.h"
#include "state/3x3/State3.h"
#include <format>


class CubeParser {
    static Color charToColor(char c);
public:
    CubeParser() = delete;

    template <ParsableState State>
    static State parse(std::string_view input);

    static State2 parse2(std::string_view input);
    static State3 parse3(std::string_view input);
};

template<ParsableState State>
State CubeParser::parse(std::string_view input) {
    if (input.length() != State::NUM_OF_STICKERS)
        throw std::invalid_argument(
            std::format(
                "Provided color string for {}x{} cube should have {} characters, but has {}.",
                State::SIZE,
                State::SIZE,
                State::NUM_OF_STICKERS,
                input.length()
            )
        );

    auto state = State();

    for (int i = 0; i < State::NUM_OF_STICKERS; i++) {
        state[i] = charToColor(input[i]);
    }

    return state;
}


#endif // CPPCLASS_PARSER_H

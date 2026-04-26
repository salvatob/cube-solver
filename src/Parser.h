
#ifndef CPPCLASS_PARSER_H
#define CPPCLASS_PARSER_H
#include "state/2x2/State2.h"
#include "state/3x3/State3.h"
#include <format>


/// Class providing a static method for parsing a cube scramble/state into internal representation
class CubeParser {
    static Color charToColor(char c);
public:
    CubeParser() = delete;

    /**
     *
     * @tparam State A ParsableState to be parsed. Mainly specifies the size of the cube;
     * @param input The string to be parsed
     * @return
     * @throws invalid_format if the input has incorrect size for the specified State type
     * @throws invalid_color if the string contains an invalid character.
     */
    template <ParsableState State>
    static State parse(std::string_view input);

};

class invalid_format : public std::invalid_argument {
    public:
    using invalid_argument::invalid_argument;
};

class invalid_color : public std::invalid_argument {
    public:
    using invalid_argument::invalid_argument;
};

template<ParsableState State>
State CubeParser::parse(std::string_view input) {
    if (input.length() != State::NUM_OF_STICKERS)
        throw invalid_format (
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


#ifndef CPPCLASS_PARSER_H
#define CPPCLASS_PARSER_H
#include "state/Simple2x2State.h"


class CubeParser {
    static Color charToColor(char c);
public:
    static Simple2x2State parse(std::string_view input);
};


#endif // CPPCLASS_PARSER_H

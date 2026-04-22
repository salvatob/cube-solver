
#ifndef CPPCLASS_PARSER_H
#define CPPCLASS_PARSER_H
#include "state/2x2/State2.h"
#include "state/3x3/State3.h"


class CubeParser {
    static Color charToColor(char c);
public:
    static State2 parse2(std::string_view input);
    // static State3 parse(std::string_view input);
};


#endif // CPPCLASS_PARSER_H


#include <iostream>
#include <ostream>

#include "Parser.h"
#include "State2.h"

int main() {


    auto str = "YWWGBBRYOOGBYGRGROOYRWBWR";
    std::cout << str << std::endl;
    State2 s = CubeParser::parse(str);

    s.print();
}

#include <iostream>
#include <ostream>

#include "State2.h"

int main() {
    std::cout << "Hello World!" << std::endl;


    auto s = State2::initial();
    s.print();

    s.RMove();
    s.print();

    s.UMove();
    s.print();

    s.RpMove();
    s.print();

    s.UpMove();
    s.print();

    //
    // s.R2Move();
    // s.F2Move();
    // s.R2Move();
    // s.F2Move();
    // s.R2Move();
    // s.F2Move();
    //
    // s.print();
}
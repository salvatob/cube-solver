
#include <iostream>
#include <ostream>

#include "State2.h"

int main() {
    std::cout << "Hello World!" << std::endl;


    auto s = State2::initial();
    s.print();
}
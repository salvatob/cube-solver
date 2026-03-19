#include "NCState2.h"

#include <bitset>
std::string NCState2::toString() const {
    std::bitset<63> bits(data_);
    return bits.to_string();
}


std::ostream & NCState2::print(std::ostream &os) const {
    std::bitset<63> bits(data_);
    return os << bits << std::endl;
}

std::ostream & NCState2::print_bits(std::ostream &os) const {
    std::bitset<63> bits(data_);
    return os << bits << std::endl;
}

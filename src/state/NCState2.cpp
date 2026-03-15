#include "NCState2.h"

#include <bitset>
std::ostream & NCState2::print(std::ostream &os) const {
    return os << std::bitset<63>(data_) << std::endl;
}

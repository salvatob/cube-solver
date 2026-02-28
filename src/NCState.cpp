#include "NCState.h"

#include <bitset>
std::ostream & NCState::print(std::ostream &os) const {
    return os << std::bitset<63>(data_) << std::endl;
}

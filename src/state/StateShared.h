#ifndef CPPCLASS_STATESHARED_H
#define CPPCLASS_STATESHARED_H
#include <concepts>

#include "../Move.h"

namespace StateShared {
    template<typename S>
    concept NormalizableState = requires(const S& cs, S& s, RotationMove rot) {
        { cs.isNormalized() } -> std::same_as<bool>;
        { s.makeRotation(rot) } -> std::same_as<void>;
    };


    template<NormalizableState S>
    std::tuple<RotationMove, RotationMove> normalize(S &s) {
        if (s.isNormalized()) return {};
        auto primaryMoves = {RotationMove::Identity, RotationMove::X, RotationMove::X2, RotationMove::Xp, RotationMove::Z, RotationMove::Zp};
        auto secondaryMoves = {RotationMove::Identity, RotationMove::Y, RotationMove::Y2, RotationMove::Yp};


        for (auto firstMove: primaryMoves) {
            for (auto secondMove: secondaryMoves) {
                S copy = s;
                copy.makeRotation(firstMove);
                copy.makeRotation(secondMove);

                if (copy.isNormalized()) {
                    // rotate the actual state so it is normalized
                    s.makeRotation(firstMove);
                    s.makeRotation(secondMove);
                    return {firstMove, secondMove};
                }
            }
        }
        throw std::logic_error("Can't normalize state, it is probably in an incorrect format");
    }
}

#endif // CPPCLASS_STATESHARED_H

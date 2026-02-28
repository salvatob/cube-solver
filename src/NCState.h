
#ifndef CPPCLASS_NCSTATE_H
#define CPPCLASS_NCSTATE_H
#include "Simple2x2State.h"

/// Normalizes Compressed State class aims to reduce the memory footprint
/// of individual state as well as make it trivially hashable
class NCState {
    std::uint64_t data_ = 0;
public:
    constexpr bool isSolved() const;
    void makeMove(Move m);
    void RMove();
    void UMove();
    void FMove();
    void R2Move();
    void U2Move();
    void F2Move();
    void RpMove();
    void UpMove();
    void FpMove();
    Simple2x2State toSimple() const;
};

constexpr bool NCState::isSolved() const {}

static_assert(State2x2<NCState>);

#endif // CPPCLASS_NCSTATE_H

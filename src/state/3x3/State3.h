#ifndef CPPCLASS_STATE3_H
#define CPPCLASS_STATE3_H
#include <iostream>
#include <span>
#include "../../Move.h"


class State3 {
public:
    constexpr static size_t FACE_AREA = 3*3;
    constexpr static size_t NUM_OF_STICKERS = 6 * FACE_AREA;
    using color_t = Color;

    using const_face2 = std::span<const color_t, FACE_AREA>;
    using value_face2 = std::span<color_t, FACE_AREA>;

    friend class CubeParser;
    // friend class NCState3;

private:
    std::array<color_t, NUM_OF_STICKERS> stickers_{};

    constexpr void spinFace(CubeFace face);

public:
    constexpr State3();
    explicit constexpr State3(Color c);

    constexpr static State3 initial();

    void print(std::ostream& os = std::cout) const;
    constexpr const_face2 face(CubeFace f) const;
    constexpr value_face2 face(CubeFace f);

    bool operator==(const State3 &) const = default;

    constexpr bool isSolved() const;
    bool isNormalized() const;
    // TODO normalize() should return the rotations it did
    void normalize();

    State3 toSimple() const;

    constexpr void makeMove(Move m);
    constexpr void RMove();
    constexpr void UMove();
    constexpr void FMove();
    constexpr void R2Move();
    constexpr void U2Move();
    constexpr void F2Move();
    constexpr void RpMove();
    constexpr void UpMove();
    constexpr void FpMove();

    void makeRotation(RotationMove r);
    void rotateX();
    void rotateX2();
    void rotateXp();
    void rotateY();
    void rotateY2();
    void rotateYp();
    void rotateZ();
    void rotateZ2();
    void rotateZp();

};


#endif // CPPCLASS_STATE3_H

#ifndef CPPCLASS_STATE2_H
#define CPPCLASS_STATE2_H
#include <algorithm>
#include <array>
#include <iostream>
#include <ranges>
#include <span>

#include "../Move.h"


class Simple2x2State;


template<typename State>
concept State2x2 = requires(State s, const State cs, Move m) {
    { cs.isSolved() } -> std::same_as<bool>;

    { s.makeMove(m) } -> std::same_as<void>;
    { s.RMove() } -> std::same_as<void>;
    { s.UMove() } -> std::same_as<void>;
    { s.FMove() } -> std::same_as<void>;
    { s.R2Move() } -> std::same_as<void>;
    { s.U2Move() } -> std::same_as<void>;
    { s.F2Move() } -> std::same_as<void>;
    { s.RpMove() } -> std::same_as<void>;
    { s.UpMove() } -> std::same_as<void>;
    { s.FpMove() } -> std::same_as<void>;

    // {cs.toSimple()} -> std::same_as<Simple2x2State>;
};


std::ostream& operator<<(std::ostream& os, const Move& m);


/// Encapsulates a state of a 2x2 cube.
class State2 {
public:
    constexpr static size_t NUM_OF_STICKERS = 6*2*2;
    constexpr static size_t FACE_AREA = 2*2;
    using color_t = Color;
    using const_face2 = std::span<const color_t, FACE_AREA>;
    using value_face2 = std::span<color_t, FACE_AREA>;

    friend class CubeParser;
    friend class NCState2;
private:
    std::array<color_t, NUM_OF_STICKERS> stickers_{};

    constexpr void spinFace(CubeFace face);

public:
    constexpr State2();
    explicit constexpr  State2(Color c);

    constexpr static State2 initial();

    void print(std::ostream& os = std::cout) const;
    constexpr const_face2 face(CubeFace f) const;
    constexpr value_face2 face(CubeFace f);

    constexpr bool isSolved() const;
    bool isNormalized() const;
    // TODO normalize() should return the rotations it did
    void normalize();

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

static_assert(State2x2<State2>);


/// Creates an EMPTY instance. Colors needs to be set by the user.
/// For a predefined correctly colored cube, see
constexpr State2::State2() = default;

/// Fills all stickers with a single color.
/// Useful for debugging
constexpr State2::State2(Color c) {
    stickers_.fill(c);
}

constexpr void setFace(State2::value_face2 face, Color c) {
    std::ranges::for_each(face,
        [c](auto& r){r=c;}
    );
}

/// Initial state of a solved 2x2 sube.
constexpr State2 State2::initial() {
    State2 state;
    setFace(state.face(CubeFace::UP), Color::Y);
    setFace(state.face(CubeFace::LEFT), Color::G);
    setFace(state.face(CubeFace::FRONT), Color::O);
    setFace(state.face(CubeFace::RIGHT), Color::B);
    setFace(state.face(CubeFace::BACK), Color::R);
    setFace(state.face(CubeFace::DOWN), Color::W);

    return state;
}

/// Returns a read-only span of a selected face.
constexpr State2::const_face2 State2::face(CubeFace f) const {
    auto offset = static_cast<size_t>(f);
    return const_face2(stickers_.data() + FACE_AREA * offset, (offset+1)*FACE_AREA);
}

/// Returns a read-write span of a selected face.
constexpr State2::value_face2 State2::face(CubeFace f) {
    auto offset = static_cast<size_t>(f);
    return value_face2(stickers_.data() + FACE_AREA * offset, (offset+1)*FACE_AREA);
}

constexpr bool faceIsSolved(State2::const_face2 f) {
    return std::ranges::all_of(f,
        [f](auto s) -> bool {return s==f[0];}
    );
}

/// Determines, whether each face of the cube has stickers of the same color.
constexpr bool State2::isSolved() const {
    if (!faceIsSolved(face(CubeFace::UP))) return false;
    if (!faceIsSolved(face(CubeFace::DOWN))) return false;
    if (!faceIsSolved(face(CubeFace::LEFT))) return false;
    if (!faceIsSolved(face(CubeFace::RIGHT))) return false;
    if (!faceIsSolved(face(CubeFace::FRONT))) return false;
    if (!faceIsSolved(face(CubeFace::BACK))) return false;
    return true;
}

/// Spins stickers on the selected face (not layer) clockwise
constexpr void State2::spinFace(CubeFace faceName) {
    value_face2 faceStickers = face(faceName);
    auto temp = faceStickers[0];
    faceStickers[0] = faceStickers[2];
    faceStickers[2] = faceStickers[3];
    faceStickers[3] = faceStickers[1];
    faceStickers[1] = temp;
}

constexpr void State2::RMove() {
    auto temp1 = face(CubeFace::UP)[1];
    auto temp2 = face(CubeFace::UP)[3];

    face(CubeFace::UP)[1] = face(CubeFace::FRONT)[1];
    face(CubeFace::UP)[3] = face(CubeFace::FRONT)[3];

    face(CubeFace::FRONT)[1] = face(CubeFace::DOWN)[1];
    face(CubeFace::FRONT)[3] = face(CubeFace::DOWN)[3];

    face(CubeFace::DOWN)[1] = face(CubeFace::BACK)[2];
    face(CubeFace::DOWN)[3] = face(CubeFace::BACK)[0];

    face(CubeFace::BACK)[2] = temp1;
    face(CubeFace::BACK)[0] = temp2;

    spinFace(CubeFace::RIGHT);
}

constexpr void State2::UMove() {
    auto temp1 = face(CubeFace::LEFT)[0];
    auto temp2 = face(CubeFace::LEFT)[1];

    face(CubeFace::LEFT)[0] = face(CubeFace::FRONT)[0];
    face(CubeFace::LEFT)[1] = face(CubeFace::FRONT)[1];

    face(CubeFace::FRONT)[0] = face(CubeFace::RIGHT)[0];
    face(CubeFace::FRONT)[1] = face(CubeFace::RIGHT)[1];

    face(CubeFace::RIGHT)[0] = face(CubeFace::BACK)[0];
    face(CubeFace::RIGHT)[1] = face(CubeFace::BACK)[1];

    face(CubeFace::BACK)[0] = temp1;
    face(CubeFace::BACK)[1] = temp2;

    spinFace(CubeFace::UP);
}

constexpr void State2::FMove() {
    auto temp1 = face(CubeFace::UP)[2];
    auto temp2 = face(CubeFace::UP)[3];

    face(CubeFace::UP)[2] = face(CubeFace::LEFT)[3];
    face(CubeFace::UP)[3] = face(CubeFace::LEFT)[1];

    face(CubeFace::LEFT)[3] = face(CubeFace::DOWN)[1];
    face(CubeFace::LEFT)[1] = face(CubeFace::DOWN)[0];

    face(CubeFace::DOWN)[1] = face(CubeFace::RIGHT)[0];
    face(CubeFace::DOWN)[0] = face(CubeFace::RIGHT)[2];

    face(CubeFace::RIGHT)[0] = temp1;
    face(CubeFace::RIGHT)[2] = temp2;

    spinFace(CubeFace::FRONT);
}

constexpr void State2::R2Move() {
    RMove();
    RMove();
}

constexpr void State2::U2Move() {
    UMove();
    UMove();
}

constexpr void State2::F2Move() {
    FMove();
    FMove();
}

constexpr void State2::RpMove() {
    RMove();
    RMove();
    RMove();
}

constexpr void State2::UpMove() {
    UMove();
    UMove();
    UMove();
}

constexpr void State2::FpMove() {
    FMove();
    FMove();
    FMove();
}

constexpr void State2::makeMove(Move m) {
    switch (m) {
        case Move::R:
            RMove();
            break;
        case Move::R2:
            R2Move();
            break;
        case Move::Rp:
            RpMove();
            break;
        case Move::U:
            UMove();
            break;
        case Move::U2:
            U2Move();
            break;
        case Move::Up:
            UpMove();
            break;
        case Move::F:
            FMove();
            break;
        case Move::F2:
            F2Move();
            break;
        case Move::Fp:
            FpMove();
            break;
    }
}
#endif // CPPCLASS_STATE2_H

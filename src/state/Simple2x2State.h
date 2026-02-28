//
// Created by tobia on 12-Feb-26.
//

#ifndef CPPCLASS_STATE2_H
#define CPPCLASS_STATE2_H
#include <algorithm>
#include <array>
#include <cstdint>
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

    {cs.toSimple()} -> std::same_as<Simple2x2State>;
};


std::ostream& operator<<(std::ostream& os, const Move& m);


/// Encapsulates a state of a 2x2 cube.
class Simple2x2State {
public:
    constexpr static size_t NUM_OF_STICKERS = 6*2*2;
    constexpr static size_t FACE_AREA = 2*2;
    using color_t = Color;
    using const_face2 = std::span<const color_t, FACE_AREA>;
    using value_face2 = std::span<color_t, FACE_AREA>;

    friend class CubeParser;
private:
    std::array<color_t, NUM_OF_STICKERS> stickers_{};

public:
    constexpr Simple2x2State();
    constexpr const_face2 face(CubeFace f) const;
    constexpr value_face2 face(CubeFace f);

    constexpr bool isSolved() const;
    constexpr static Simple2x2State initial();
    void print(std::ostream& os = std::cout) const;

    constexpr Simple2x2State toSimple() const;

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
};

static_assert(State2x2<Simple2x2State>);


/// Creates an EMPTY instance. Colors needs to be set by the user.
/// For a predefined correctly colored cube, see State2::initial()
constexpr Simple2x2State::Simple2x2State() = default;

constexpr void setFace(Simple2x2State::value_face2 face, Color c) {
    std::ranges::for_each(face,
        [c](auto& r){r=c;}
    );
}

/// Initial state of a solved 2x2 sube.
constexpr Simple2x2State Simple2x2State::initial() {
    Simple2x2State state;
    setFace(state.face(CubeFace::UP), Color::Y);
    setFace(state.face(CubeFace::LEFT), Color::G);
    setFace(state.face(CubeFace::FRONT), Color::O);
    setFace(state.face(CubeFace::RIGHT), Color::B);
    setFace(state.face(CubeFace::BACK), Color::R);
    setFace(state.face(CubeFace::DOWN), Color::W);

    return state;
}


constexpr Simple2x2State Simple2x2State::toSimple() const {
    // TODO not sure if it shouldn't return a copy instead
    return *this;
}


/// Returns a read-only span of a selected face.
constexpr Simple2x2State::const_face2 Simple2x2State::face(CubeFace f) const {
    auto offset = static_cast<size_t>(f);
    return const_face2(stickers_.data() + FACE_AREA * offset, (offset+1)*FACE_AREA);
}

/// Returns a read-write span of a selected face.
constexpr Simple2x2State::value_face2 Simple2x2State::face(CubeFace f) {
    auto offset = static_cast<size_t>(f);
    return value_face2(stickers_.data() + FACE_AREA * offset, (offset+1)*FACE_AREA);
}

constexpr bool faceIsSolved(Simple2x2State::const_face2 f) {
    return std::ranges::all_of(f,
        [f](auto s) -> bool {return s==f[0];}
    );
}

/// Determines, whether each face of the cube has stickers of the same color.
constexpr bool Simple2x2State::isSolved() const {
    if (!faceIsSolved(face(CubeFace::UP))) return false;
    if (!faceIsSolved(face(CubeFace::DOWN))) return false;
    if (!faceIsSolved(face(CubeFace::LEFT))) return false;
    if (!faceIsSolved(face(CubeFace::RIGHT))) return false;
    if (!faceIsSolved(face(CubeFace::FRONT))) return false;
    if (!faceIsSolved(face(CubeFace::BACK))) return false;
    return true;
}

/// Spins stickers on the selected face (not layer) clockwise
constexpr void spinFace(Simple2x2State::value_face2 face) {
    auto temp = face[0];
    face[0] = face[2];
    face[2] = face[3];
    face[3] = face[1];
    face[1] = temp;
}

constexpr void Simple2x2State::RMove() {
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

    spinFace(face(CubeFace::RIGHT));
}

constexpr void Simple2x2State::UMove() {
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

    spinFace(face(CubeFace::UP));
}

constexpr void Simple2x2State::FMove() {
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

    spinFace(face(CubeFace::FRONT));
}

constexpr void Simple2x2State::R2Move() {
    RMove();
    RMove();
}

constexpr void Simple2x2State::U2Move() {
    UMove();
    UMove();
}

constexpr void Simple2x2State::F2Move() {
    FMove();
    FMove();
}

constexpr void Simple2x2State::RpMove() {
    RMove();
    RMove();
    RMove();
}

constexpr void Simple2x2State::UpMove() {
    UMove();
    UMove();
    UMove();
}

constexpr void Simple2x2State::FpMove() {
    FMove();
    FMove();
    FMove();
}

constexpr void Simple2x2State::makeMove(Move m) {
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

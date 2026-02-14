//
// Created by tobia on 12-Feb-26.
//

#ifndef CPPCLASS_STATE2_H
#define CPPCLASS_STATE2_H
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <ranges>
#include <span>


enum class CubeFace {
// Ordering is VERY important
    UP = 0,
    LEFT,
    FRONT,
    RIGHT,
    BACK,
    DOWN
};



enum class Color : std::uint8_t {
    UNKNOWN = 0,
    R,
    G,
    W,
    Y,
    B,
    O
};

/// Encapsulates a state of a 2x2 cube.
class State2 {
public:
    constexpr static size_t NUM_OF_STICKERS = 6*2*2;
    constexpr static size_t FACE_AREA = 2*2;
    using color_t = Color;
    using const_face2 = std::span<const color_t, FACE_AREA>;
    using value_face2 = std::span<color_t, FACE_AREA>;

private:
    [[maybe_unused]] std::array<color_t, NUM_OF_STICKERS> stickers_{};

public:
    constexpr State2();
    constexpr const_face2 face(CubeFace f) const;
    constexpr value_face2 face(CubeFace f);

    constexpr bool isSolved() const;
    constexpr static State2 initial();
    void print(std::ostream& os = std::cout) const;
    constexpr void RMove();
};

/// Creates an EMPTY instance. Colors needs to be set by the user.
/// For a predefined correctly colored cube, see
constexpr State2::State2() = default;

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

constexpr void spinFace(State2::value_face2 face) {
    auto temp = face[0];
    face[0] = face[2];
    face[2] = face[3];
    face[3] = face[1];
    face[1] = temp;
}

constexpr void State2::RMove() {
    auto temp1 = face(CubeFace::UP)[1];
    auto temp2 = face(CubeFace::UP)[3];


}


#endif // CPPCLASS_STATE2_H

#ifndef CPPCLASS_STATE2_H
#define CPPCLASS_STATE2_H
#include <algorithm>
#include <array>
#include <cstring>
#include <iostream>
#include <span>

#include "../StateShared.h"


/** @brief Encapsulates a state of a 2x2 cube.
 * Used as a proxy and a debug tool. For fast state search see @ref <NCState2>
 */
class State2 {
public:
    constexpr static size_t SIZE = 2;
    constexpr static size_t FACE_AREA = SIZE * SIZE;
    constexpr static size_t NUM_OF_STICKERS = 6 * FACE_AREA;
    using color_t = Color;
    using move_t = Move2;

    using const_face = std::span<const color_t, FACE_AREA>;
    using ref_face = std::span<color_t, FACE_AREA>;

    friend class NCState2;

private:
    std::array<color_t, NUM_OF_STICKERS> stickers_{};

    /**
     * Spins stickers on a selected side clockwise
     * @param faceName Which face to spin.
     * @param howMuch Amount by which to spin. Valid input is {1,2,3}
     */
    constexpr void spinFace(CubeFace faceName, size_t howMuch);

public:
    /** @brief Creates an EMPTY instance. Colors needs to be set by the user.
     * For a predefined correctly colored cube, see @ref State2::State2(Color c)
     */
    constexpr State2();

    /** Fills all stickers with a single color.
     *   Useful for debugging
     */
    explicit constexpr State2(Color c);


    /// Solved state of a 2x2 sube.
    constexpr static State2 initial();

    void print(std::ostream &os = std::cout) const;

    /// Returns a read-only span of a selected face.
    constexpr const_face face(CubeFace f) const;
    /// Returns a read-write span of a selected face.
    constexpr ref_face face(CubeFace f);
    /// Accesses sticker at index index
    color_t operator[](size_t index) const;
    /// Accesses sticker at index index
    color_t &operator[](size_t index);


    /// Determines, whether each face of the cube has stickers of the same color.
    constexpr bool isSolved() const;
    /// 2x2 Cube is normalized, if the Blue-Yellow-Orange corner is positioned at
    /// back-bottom-left place with yellow facing down
    bool isNormalized() const;
    /// Makes the cube normalized, returns the Rotation moves needed for that operation
    std::tuple<RotationMove, RotationMove> normalize();

    /// Returns a State2 representation
    State2 toSimple() const;

    /**
     * @brief Executes a move selected from the move_t enum.
     * @param m The Move to make.
     */
    constexpr void makeMove(move_t m);
    constexpr void RMove();
    constexpr void UMove();
    constexpr void FMove();
    constexpr void R2Move();
    constexpr void U2Move();
    constexpr void F2Move();
    constexpr void RpMove();
    constexpr void UpMove();
    constexpr void FpMove();

    /**
     * @brief Executes a rotation selected from the RotationMove enum.
     * @param r The Rotation to make.
     */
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

    // weird ordering trick however not really faster that default ordering
    bool operator<(const State2 &other) const {
        return std::memcmp(stickers_.data(), other.stickers_.data(), sizeof(stickers_)) < 0;
    }

    // interestingly a LOT faster than default == operator
    bool operator==(const State2 &other) const noexcept {
        return std::memcmp(stickers_.data(), other.stickers_.data(), sizeof(stickers_)) == 0;
    }
    friend struct std::hash<State2>;
};

template<>
struct std::hash<State2> {
    size_t operator()(const State2 &s) const noexcept {
        const auto *data = reinterpret_cast<const uint8_t *>(s.stickers_.data());
        size_t len = sizeof(s.stickers_);

        size_t h = 0xcbf29ce484222325ull;

        size_t i = 0;

        // process 8 bytes at a time
        for (; i + 8 <= len; i += 8) {
            uint64_t k;
            std::memcpy(&k, data + i, 8);

            k ^= k >> 33;
            k *= 0xff51afd7ed558ccdull;
            k ^= k >> 33;
            k *= 0xc4ceb9fe1a85ec53ull;
            k ^= k >> 33;

            h ^= k;
            h *= 0x100000001b3ull;
        }

        // remainder
        for (; i < len; ++i) {
            h ^= data[i];
            h *= 0x100000001b3ull;
        }

        return h;
    }
};

// static_assert(State2x2<State2>);
static_assert(SolvableState<State2>);
static_assert(StateShared::NormalizableState<State2>);
static_assert(ParsableState<State2>);


constexpr State2::State2() = default;


constexpr State2::State2(Color c) {
    stickers_.fill(c);
}

constexpr void setFace(State2::ref_face face, Color c) {
    std::ranges::for_each(face,
        [c](auto& r){r=c;}
    );
}

constexpr State2 State2::initial() {
    State2 state;
    setFace(state.face(CubeFace::UP), Color::W);
    setFace(state.face(CubeFace::LEFT), Color::O);
    setFace(state.face(CubeFace::FRONT), Color::G);
    setFace(state.face(CubeFace::RIGHT), Color::R);
    setFace(state.face(CubeFace::BACK), Color::B);
    setFace(state.face(CubeFace::DOWN), Color::Y);

    return state;
}

constexpr State2::const_face State2::face(CubeFace f) const {
    auto offset = static_cast<size_t>(f);
    return const_face(stickers_.data() + FACE_AREA * offset, (offset + 1) * FACE_AREA);
}

constexpr State2::ref_face State2::face(CubeFace f) {
    auto offset = static_cast<size_t>(f);
    return ref_face(stickers_.data() + FACE_AREA * offset, (offset + 1) * FACE_AREA);
}

constexpr bool faceIsSolved(State2::const_face f) {
    return std::ranges::all_of(f,
        [f](auto s) -> bool { return s == f[0]; });
}

constexpr bool State2::isSolved() const {
    if (!faceIsSolved(face(CubeFace::UP)))      return false;
    if (!faceIsSolved(face(CubeFace::DOWN)))    return false;
    if (!faceIsSolved(face(CubeFace::LEFT)))    return false;
    if (!faceIsSolved(face(CubeFace::RIGHT)))   return false;
    if (!faceIsSolved(face(CubeFace::FRONT)))   return false;
    if (!faceIsSolved(face(CubeFace::BACK)))    return false;
    return true;
}

constexpr void State2::spinFace(CubeFace faceName, size_t howMuch = 1) {
    assert(howMuch < 4 && howMuch > 0);

    ref_face faceStickers = face(faceName);
    for (size_t i = 0; i < howMuch; ++i) {
        auto temp = faceStickers[0];

        faceStickers[0] = faceStickers[2];
        faceStickers[2] = faceStickers[3];
        faceStickers[3] = faceStickers[1];
        faceStickers[1] = temp;
    }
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

constexpr void State2::makeMove(move_t m) {
    switch (m) {
        case Move2::R:
            RMove();
            break;
        case Move2::R2:
            R2Move();
            break;
        case Move2::Rp:
            RpMove();
            break;
        case Move2::U:
            UMove();
            break;
        case Move2::U2:
            U2Move();
            break;
        case Move2::Up:
            UpMove();
            break;
        case Move2::F:
            FMove();
            break;
        case Move2::F2:
            F2Move();
            break;
        case Move2::Fp:
            FpMove();
            break;
    }
}
#endif // CPPCLASS_STATE2_H

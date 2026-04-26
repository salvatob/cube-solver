#ifndef CPPCLASS_STATE3_H
#define CPPCLASS_STATE3_H
#include <cstring>
#include <iostream>
#include <span>
#include "../../Move.h"
#include "../2x2/State2Concept.h"
#include "../StateShared.h"



/// Encapsulates a simple representation of a 3x3 cube state.
class State3 {
public:
    constexpr static size_t SIZE = 3;
    constexpr static size_t FACE_AREA = SIZE * SIZE;
    constexpr static size_t NUM_OF_STICKERS = 6 * FACE_AREA;
    using color_t = Color;
    using move_t = Move3;

    using const_face = std::span<const color_t, FACE_AREA>;
    using ref_face = std::span<color_t, FACE_AREA>;

private:
    std::array<color_t, NUM_OF_STICKERS> stickers_{};

    void cycle4Clockwise(std::array<uint8_t, 4> indices);
    void cycle4Counter(std::array<uint8_t, 4> indices);
    void cycle4Double(std::array<uint8_t, 4> indices);

    void rotateRingClockwise(CubeFace face_);
    void rotateRingCounter(CubeFace face_);
    void rotateRingDouble(CubeFace face_);

    void spinFace(CubeFace face_, size_t amount);
    void turnLayer(CubeFace face_, size_t amount);
    void printFaceRow(std::ostream &os, CubeFace face_, size_t index) const;

    void rotateX(size_t amount);
    void rotateY(size_t amount);
    void rotateZ(size_t amount);
public:
    /// Creates an EMPTY instance with no Colors.
    /// For the initial solved cube state use the static initial() method.
    State3() = default;

    /// Returns an invalid state where all stickers are the same color
    explicit State3(Color c);

    /// Solved state of a 3x3 sube.
    static State3 initial();

    /// Nicely print the 3x3 cube
    void print(std::ostream& os = std::cout) const;
    /// Print in a serialized format
    void printStickers(std::ostream& os = std::cout) const;

    /// Returns a read-only span of a selected face.
    const_face face(CubeFace f) const;
    /// Returns a read-write span of a selected face.
    ref_face face(CubeFace f);
    /// Accesses sticker at index index
    color_t operator[](size_t index) const;
    /// Accesses sticker at index index
    color_t& operator[](size_t index);

    /// Determines, if each face of the cube has stickers of the same color.
    bool isSolved() const;

    /// 3x3 Cube is normalized, if all center stickers have the proper color given by the
    /// WCA regulations. That is white top, green front, orange left, red right,
    /// blue back and yellow bottom
    bool isNormalized() const;

    /// Makes the necessary Rotation moves and returns them
    std::tuple<RotationMove, RotationMove> normalize();

    /**
     * @brief Executes a move selected from the move_t enum.
     * @param m The Move to make.
     */
    void makeMove(move_t m);
    /**
         * @brief Executes a rotation selected from the RotationMove enum.
         * @param r The Rotation to make.
         */
    void makeRotation(RotationMove r);

    std::strong_ordering operator<=>(const State3 &other) const {
         return stickers_ <=> other.stickers_;
    }

    bool operator==(const State3& other) const noexcept {
        return std::memcmp(stickers_.data(), other.stickers_.data(), sizeof(stickers_)) == 0;
    }
    friend struct std::hash<State3>;
};


template<>
struct std::hash<State3> {
    size_t operator()(const State3& s) const noexcept {
        const uint8_t* data = reinterpret_cast<const uint8_t*>(s.stickers_.data());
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


static_assert(StateShared::NormalizableState<State3>);
static_assert(SolvableState<State3>);
static_assert(ParsableState<State3>);

inline std::ostream &operator<<(std::ostream &os, const State3 &s) {
    s.print(os);
    return os;
}

#endif // CPPCLASS_STATE3_H

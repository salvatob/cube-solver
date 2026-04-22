#include <algorithm>


#include "State3.h"

namespace Permutations {
    constexpr std::array<std::array<std::array<uint8_t, 4>, 3>, 6> RINGS = {
            {// U
             {{{{9 + 0, 18 + 0, 27 + 0, 36 + 0}},
               {{9 + 1, 18 + 1, 27 + 1, 36 + 1}},
               {{9 + 2, 18 + 2, 27 + 2, 36 + 2}}}},

             // L
             {{{{0 + 0, 36 + 8, 45 + 0, 18 + 0}},
               {{0 + 3, 36 + 5, 45 + 3, 18 + 3}},
               {{0 + 6, 36 + 2, 45 + 6, 18 + 6}}}},

             // F
             {{{{0 + 6, 9 + 8, 45 + 2, 27 + 0}}, {{0 + 7, 9 + 5, 45 + 1, 27 + 3}}, {{0 + 8, 9 + 2, 45 + 0, 27 + 6}}}},

             // R
             {{{{0 + 2, 18 + 2, 45 + 2, 36 + 6}},
               {{0 + 5, 18 + 5, 45 + 5, 36 + 3}},
               {{0 + 8, 18 + 8, 45 + 8, 36 + 0}}}},

             // B
             {{{{0 + 0, 27 + 2, 45 + 8, 9 + 6}}, {{0 + 1, 27 + 5, 45 + 7, 9 + 3}}, {{0 + 2, 27 + 8, 45 + 6, 9 + 0}}}},

             // D
             {{{{18 + 6, 9 + 6, 36 + 6, 27 + 6}},
               {{18 + 7, 9 + 7, 36 + 7, 27 + 7}},
               {{18 + 8, 9 + 8, 36 + 8, 27 + 8}}}}}};

    void spinFace(State3::value_face f) {
        // corners
        Color tmp = f[0];
        f[0] = f[6];
        f[6] = f[8];
        f[8] = f[2];
        f[2] = tmp;

        // edges
        tmp = f[1];
        f[1] = f[3];
        f[3] = f[7];
        f[7] = f[5];
        f[5] = tmp;
    }

    void spinFaceDouble(State3::value_face f) {
        // corners
        std::swap(f[0], f[8]);
        std::swap(f[1], f[7]);
        // edges
        std::swap(f[2], f[6]);
        std::swap(f[3], f[5]);
    }

    void spinFaceCounter(State3::value_face f) {
        // corners
        Color tmp = f[0];
        f[0] = f[2];
        f[2] = f[8];
        f[8] = f[6];
        f[6] = tmp;

        // edges
        tmp = f[1];
        f[1] = f[5];
        f[5] = f[7];
        f[7] = f[3];
        f[3] = tmp;
    }
} // namespace Permutations

void State3::rotateRingClockwise(CubeFace face_) {
    auto faceIndex = static_cast<size_t>(face_);
    for (auto &r: Permutations::RINGS[faceIndex])
        cycle4Clockwise(r);
}
void State3::rotateRingCounter(CubeFace face_) {
    auto faceIndex = static_cast<size_t>(face_);
    for (auto &r: Permutations::RINGS[faceIndex])
        cycle4Counter(r);
}
void State3::rotateRingDouble(CubeFace face_) {
    auto faceIndex = static_cast<size_t>(face_);
    for (auto &r: Permutations::RINGS[faceIndex])
        cycle4Double(r);
}


void State3::cycle4Clockwise(std::array<uint8_t, 4> indices) {
    auto tmp = stickers_[indices[0]];
    stickers_[indices[0]] = stickers_[indices[1]];
    stickers_[indices[1]] = stickers_[indices[2]];
    stickers_[indices[2]] = stickers_[indices[3]];
    stickers_[indices[3]] = tmp;
}

void State3::cycle4Counter(std::array<uint8_t, 4> indices) {
    auto tmp = stickers_[indices[0]];
    stickers_[indices[0]] = stickers_[indices[3]];
    stickers_[indices[3]] = stickers_[indices[2]];
    stickers_[indices[2]] = stickers_[indices[1]];
    stickers_[indices[1]] = tmp;
}

void State3::cycle4Double(std::array<uint8_t, 4> indices) {
    std::swap(stickers_[indices[0]], stickers_[indices[2]]);
    std::swap(stickers_[indices[1]], stickers_[indices[3]]);
}

void State3::spinFace(CubeFace face_, size_t amount = 1) {
    value_face _face_ = face(face_);
    switch (amount) {
        case 1:
            Permutations::spinFace(_face_);
            break;
        case 2:
            Permutations::spinFaceDouble(_face_);
            break;
        case 3:
            Permutations::spinFaceCounter(_face_);
            break;
        default:
            throw std::invalid_argument("Invalid spin amount");
    }
}

void State3::turnLayer(CubeFace face_, size_t amount) {
    value_face _face_ = face(face_);

    switch (amount) {
        case 1:
            Permutations::spinFace(_face_);
            rotateRingClockwise(face_);
            break;
        case 2:
            Permutations::spinFaceDouble(_face_);
            rotateRingDouble(face_);
            break;
        case 3:
            Permutations::spinFaceCounter(_face_);
            rotateRingCounter(face_);
            break;
        default:
            throw std::invalid_argument("State3::turnLayer() - Invalid spin amount.");
    }
}


void State3::makeMove(Move3 m) {
    auto [face, amount] = deconstructMove(m);
    turnLayer(static_cast<CubeFace>(face), amount);
}


void State3::rotateY(size_t amount = 1) {
    for (int i = 0; i < amount; ++i) {

        spinFace(CubeFace::UP);
        spinFace(CubeFace::DOWN, 3);

        std::array<Color, FACE_AREA> temp = {};
        std::ranges::copy(face(CubeFace::LEFT), temp.begin());

        std::ranges::copy(face(CubeFace::FRONT), face(CubeFace::LEFT).begin());
        std::ranges::copy(face(CubeFace::RIGHT), face(CubeFace::FRONT).begin());
        std::ranges::copy(face(CubeFace::BACK), face(CubeFace::RIGHT).begin());
        std::ranges::copy(temp, face(CubeFace::BACK).begin());
    }
}

void State3::rotateX(size_t amount = 1) {
    for (int i = 0; i < amount; ++i) {
        spinFace(CubeFace::RIGHT);
        spinFace(CubeFace::LEFT, 3);

        std::array<Color, FACE_AREA> temp = {};
        std::ranges::copy(face(CubeFace::UP), temp.begin());

        std::ranges::copy(face(CubeFace::FRONT), face(CubeFace::UP).begin());

        std::ranges::copy(face(CubeFace::DOWN), face(CubeFace::FRONT).begin());

        std::ranges::copy(face(CubeFace::BACK), face(CubeFace::DOWN).begin());
        std::ranges::copy(temp, face(CubeFace::BACK).begin());
        spinFace(CubeFace::DOWN, 2);
        spinFace(CubeFace::BACK, 2);
    }
}

void State3::rotateZ(size_t amount = 1) {
    for (int i = 0; i < amount; ++i) {
        rotateY();
        rotateY();
        rotateY();
        rotateX();
        rotateY();
    }
}


void State3::makeRotation(RotationMove r) {
    if (r == RotationMove::Identity) return;
    auto [dir, amount] = deconstructRotation(r);
    switch (dir) {
        case 0:
            rotateX(amount);
            break;
        case 1:
            rotateY(amount);
            break;
        case 2:
            rotateZ(amount);
            break;
        default:
            throw std::invalid_argument("State3::makeRotation() - Invalid rotation move.");
    }
}

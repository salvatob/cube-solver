#include "State3.h"

#include <algorithm>

State3::State3(Color c) {
    stickers_.fill(c);
}

// this function is intentionally hidden from the global scope
void setFace(State3::value_face face, Color c) {
    std::ranges::for_each(face,
        [c](auto& r){r=c;}
    );
}

State3 State3::initial() {
     State3 empty = State3();
     setFace(empty.face(CubeFace::UP), Color::W);
     setFace(empty.face(CubeFace::LEFT), Color::O);
     setFace(empty.face(CubeFace::FRONT), Color::G);
     setFace(empty.face(CubeFace::RIGHT), Color::R);
     setFace(empty.face(CubeFace::BACK), Color::B);
     setFace(empty.face(CubeFace::DOWN), Color::Y);
    return empty;
}

State3::const_face State3::face(CubeFace f) const {
    auto offset = static_cast<size_t>(f);
    return const_face(stickers_.data() + FACE_AREA * offset, (offset+1)*FACE_AREA);
}

State3::value_face State3::face(CubeFace f) {
    auto offset = static_cast<size_t>(f);
    return value_face(stickers_.data() + FACE_AREA * offset, (offset+1)*FACE_AREA);
}
State3::color_t State3::operator[](size_t index) const {
    return stickers_[index];
}
State3::color_t &State3::operator[](size_t index) {
    return stickers_[index];
}


bool faceIsSolved(State3::const_face f) {
    return std::ranges::all_of(f,
        [f](auto s) -> bool {return s==f[0];}
    );
}

/// Determines, whether each face of the cube has stickers of the same color.
bool State3::isSolved() const {
    return  faceIsSolved(face(CubeFace::UP))&&
            faceIsSolved(face(CubeFace::DOWN))&&
            faceIsSolved(face(CubeFace::LEFT))&&
            faceIsSolved(face(CubeFace::RIGHT))&&
            faceIsSolved(face(CubeFace::FRONT))&&
            faceIsSolved(face(CubeFace::BACK));
}

bool State3::isNormalized() const {
    // checks that middle stickers have the proper color
    // index 4 of each face is of course the middle
    return  face(CubeFace::UP   )[4] == Color::W &&
            face(CubeFace::LEFT )[4] == Color::O &&
            face(CubeFace::FRONT)[4] == Color::G &&
            face(CubeFace::RIGHT)[4] == Color::R &&
            face(CubeFace::BACK )[4] == Color::B &&
            face(CubeFace::DOWN )[4] == Color::Y;
}

std::tuple<RotationMove, RotationMove> State3::normalize() {
    return StateShared::normalize(*this);
}

void printPadding(std::ostream &os) {
    os << "    ";
}

void State3::printFaceRow(std::ostream &os, CubeFace face_, size_t index) const {
    const_face stickers = face(face_);
    for (int i = 0; i < 3; ++i) {
        printShort(os, stickers[ index*3+i]);
    }
}

void State3::print(std::ostream &os) const {
    for (int i = 0; i < 3; ++i) {
        printPadding(os);
        printFaceRow(os, CubeFace::UP, i);
        os << std::endl;
    }
    for (int i = 0; i < 3; ++i) {
        printFaceRow(os, CubeFace::LEFT, i);
        os << " ";
        printFaceRow(os, CubeFace::FRONT, i);
        os << " ";
        printFaceRow(os, CubeFace::RIGHT, i);
        os << " ";
        printFaceRow(os, CubeFace::BACK, i);
        os << std::endl;
    }
    for (int i = 0; i < 3; ++i) {
        printPadding(os);
        printFaceRow(os, CubeFace::DOWN, i);
        os << std::endl;
    }
    os << std::endl;
}

void State3::printStickers(std::ostream &os) const {
    for (auto && s: stickers_) {
        printShort(os, s);
    }
    os << std::endl;
}

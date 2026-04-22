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

// void print()

void State3::print(std::ostream &os) const {

}


#include "State2.h"

#include <format>
void State2::rotateY() {
    spinFace(CubeFace::UP);
    spinFace(CubeFace::DOWN);
    spinFace(CubeFace::DOWN);
    spinFace(CubeFace::DOWN);

    std::array<Color, FACE_AREA> temp = {};
    std::ranges::copy(face(CubeFace::LEFT), temp.begin());

    std::ranges::copy(face(CubeFace::FRONT), face(CubeFace::LEFT).begin());
    std::ranges::copy(face(CubeFace::RIGHT), face(CubeFace::FRONT).begin());
    std::ranges::copy(face(CubeFace::BACK), face(CubeFace::RIGHT).begin());
    std::ranges::copy(temp, face(CubeFace::BACK).begin());
}

void State2::rotateX() {
    spinFace(CubeFace::RIGHT);
    spinFace(CubeFace::LEFT);
    spinFace(CubeFace::LEFT);
    spinFace(CubeFace::LEFT);

    std::array<Color, FACE_AREA> temp = {};
    std::ranges::copy(face(CubeFace::UP), temp.begin());

    std::ranges::copy(face(CubeFace::FRONT), face(CubeFace::UP).begin());

    std::ranges::copy(face(CubeFace::DOWN), face(CubeFace::FRONT).begin());

    std::ranges::copy(face(CubeFace::BACK), face(CubeFace::DOWN).begin());
    std::ranges::copy(temp, face(CubeFace::BACK).begin());
    spinFace(CubeFace::DOWN);
    spinFace(CubeFace::DOWN);
    spinFace(CubeFace::BACK);
    spinFace(CubeFace::BACK);
}

void State2::rotateZ() {
    rotateYp();
    rotateX();
    rotateY();
}

void State2::rotateX2() {
    rotateX();
    rotateX();
}


void State2::rotateY2() {
    rotateY();
    rotateY();
}

void State2::rotateZ2() {
    rotateZ();
    rotateZ();
}

void State2::rotateXp() {
    rotateX();
    rotateX();
    rotateX();
}

void State2::rotateYp() {
    rotateY();
    rotateY();
    rotateY();
}

void State2::rotateZp() {
    rotateZ();
    rotateZ();
    rotateZ();
}

void State2::makeRotation(RotationMove r) {
    switch (r) {
        case RotationMove::X:
            rotateX();
            break;
        case RotationMove::X2:
            rotateX2();
            break;
        case RotationMove::Xp:
            rotateXp();
            break;
        case RotationMove::Y:
            rotateY();
            break;
        case RotationMove::Y2:
            rotateY2();
            break;
        case RotationMove::Yp:
            rotateYp();
            break;
        case RotationMove::Z:
            rotateZ();
            break;
        case RotationMove::Z2:
            rotateZ2();
            break;
        case RotationMove::Zp:
            rotateZp();
            break;
        case RotationMove::Identity:
            break;
    }
}

bool State2::isNormalized() const {
    return
        stickers_[6] == Color::O &&
        stickers_[19] == Color::B &&
        stickers_[22] == Color::Y;
}


void State2::normalize() {
    auto primaryMoves = {RotationMove::Identity, RotationMove::X, RotationMove::X2, RotationMove::Xp, RotationMove::Z, RotationMove::Zp};
    auto secondaryMoves = {RotationMove::Identity, RotationMove::Y, RotationMove::Y2, RotationMove::Yp};


    for (auto primary_move: primaryMoves) {
        for (auto secondary_move: secondaryMoves) {
            State2 copy = *this;
            copy.makeRotation(primary_move);
            copy.makeRotation(secondary_move);
            if (copy.isNormalized()) {
                stickers_ = copy.stickers_;
                return;
            }
        }
    }
    throw std::logic_error("Can't normalize state, it is probably in an incorrect ");

}


std::ostream &operator<<(std::ostream &os, Color c) {
    switch (c) {
        case Color::R:
            return os << "Red";
        case Color::G:
            return os << "Green";
        case Color::B:
            return os << "Blue";
        case Color::O:
            return os << "Orange";
        case Color::W:
            return os << "White";
        case Color::Y:
            return os << "Yellow";
    }
    return os << "Unknown";
}


std::ostream &operator<<(std::ostream &os, const Move &m) {
    switch (m) {
        case Move::R:
            return os << "R";
        case Move::R2:
            return os << "R2";
        case Move::Rp:
            return os << "R'";
        case Move::U:
            return os << "U";
        case Move::U2:
            return os << "U2";
        case Move::Up:
            return os << "U'";
        case Move::F:
            return os << "F";
        case Move::F2:
            return os << "F2";
        case Move::Fp:
            return os << "F'";
    }

    throw std::invalid_argument("Printing of an unsupported Move value has been called");
}

std::ostream &printShort(std::ostream &os, Color c) {
    switch (c) {
        case Color::R:
            return os << "R";
        case Color::G:
            return os << "G";
        case Color::B:
            return os << "B";
        case Color::O:
            return os << "O";
        case Color::W:
            return os << "W";
        case Color::Y:
            return os << "Y";
        default:
            return os << "X";
    }
}


void State2::print(std::ostream &os) const {
    os << "   ";
    printShort(os, face(CubeFace::UP)[0]);
    printShort(os, face(CubeFace::UP)[1]);
    os << "     ";
    os << std::endl;

    os << "   ";
    printShort(os, face(CubeFace::UP)[2]);
    printShort(os, face(CubeFace::UP)[3]);
    os << "     ";
    os << std::endl;

    printShort(os, face(CubeFace::LEFT)[0]);
    printShort(os, face(CubeFace::LEFT)[1]);
    os << " ";
    printShort(os, face(CubeFace::FRONT)[0]);
    printShort(os, face(CubeFace::FRONT)[1]);
    os << " ";
    printShort(os, face(CubeFace::RIGHT)[0]);
    printShort(os, face(CubeFace::RIGHT)[1]);
    os << " ";
    printShort(os, face(CubeFace::BACK)[0]);
    printShort(os, face(CubeFace::BACK)[1]);
    os << std::endl;

    printShort(os, face(CubeFace::LEFT)[2]);
    printShort(os, face(CubeFace::LEFT)[3]);
    os << " ";
    printShort(os, face(CubeFace::FRONT)[2]);
    printShort(os, face(CubeFace::FRONT)[3]);
    os << " ";
    printShort(os, face(CubeFace::RIGHT)[2]);
    printShort(os, face(CubeFace::RIGHT)[3]);
    os << " ";
    printShort(os, face(CubeFace::BACK)[2]);
    printShort(os, face(CubeFace::BACK)[3]);
    os << std::endl;

    os << "   ";
    printShort(os, face(CubeFace::DOWN)[0]);
    printShort(os, face(CubeFace::DOWN)[1]);
    os << "     ";
    os << std::endl;

    os << "   ";
    printShort(os, face(CubeFace::DOWN)[2]);
    printShort(os, face(CubeFace::DOWN)[3]);
    os << "     ";
    os << std::endl;
    os << std::endl;
}

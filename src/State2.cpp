
#include "State2.h"

std::ostream& operator<<(std::ostream& os, Color c) {
    switch (c) {
        case Color::R:   return os << "Red";
        case Color::G: return os << "Green";
        case Color::B:  return os << "Blue";
        case Color::O:  return os << "Orange";
        case Color::W:  return os << "White";
        case Color::Y:  return os << "Yellow";
    }
    return os << "Unknown";
}

std::ostream& printShort(std::ostream& os, Color c) {
    switch (c) {
        case Color::R:  return os << "R";
        case Color::G:  return os << "G";
        case Color::B:  return os << "B";
        case Color::O:  return os << "O";
        case Color::W:  return os << "W";
        case Color::Y:  return os << "Y";
    }
    return os << "X";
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
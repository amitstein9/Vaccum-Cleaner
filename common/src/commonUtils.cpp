#include "../include/commonUtils.h"

std::ostream& operator<<(std::ostream& os, const std::pair<int, int>& p) {
    return os << "(" << p.first << ", " << p.second << ")";
}

std::ostream& operator<<(std::ostream& out, const Direction& dir) {
    switch (dir) {
        case Direction::North:
            out << "North";
            break;
        case Direction::East:
            out << "East";
            break;
        case Direction::South:
            out << "South";
            break;
        case Direction::West:
            out << "West";
            break;
    }
    return out;
}

std::ostream& operator<<(std::ostream& out, const Step& step) {
    switch (step) {
        case Step::Stay:
            out << "s";
            break;
        case Step::Finish:
            out << "F";
            break;
        case Step::North:
            out << "N";
            break;
        case Step::East:
            out << "E";
            break;
        case Step::South:
            out << "S";
            break;
        case Step::West:
            out << "W";
            break;
    }
    return out;
}
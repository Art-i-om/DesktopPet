#pragma once

enum PetState {
    IDLE,
    WALKING,
    ROTATING,
    SLEEPING,
    DRAGGED
};

inline std::ostream& operator<<(std::ostream& os, PetState s) {
    switch (s) {
        case IDLE: return os << "IDLE";
        case WALKING: return os << "WALKING";
        case ROTATING: return os << "ROTATING";
        case SLEEPING: return os << "SLEEPING";
        case DRAGGED: return os << "DRAGGED";
    }

    return os;
}
#pragma once
#include <ostream>

enum class ECellType {
    EMPTY,
    SHIP,
    MISS,
    HIT,
    OUT_OF_FIELD,
};

inline std::ostream& operator<<(std::ostream& os, ECellType cell_type) {
    switch (cell_type) {
        case ECellType::EMPTY:
            return os << "□";
        case ECellType::SHIP:
            return os << "■";
        case ECellType::MISS:
            return os << "×";
        case ECellType::HIT:
            return os << "●";
        case ECellType::OUT_OF_FIELD:
            return os << " ";
    }
    return os;
}

enum class EShipDirection {
    HORIZONTAL,
    VERTICAL,
};

enum class EHitResult {
    MISS,
    HIT,
    SUNK,
    ALREADY_HIT,
    OUT_OF_FIELD,
};

enum class EMatchState {
    PLACING_SHIPS,
    RUNNING,
    FINISHED,
};

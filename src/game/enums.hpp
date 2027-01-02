#pragma once

enum class ECellType {
    EMPTY,
    SHIP,
    MISS,
    HIT,
    OUT_OF_FIELD,
};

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

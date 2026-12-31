#include "ship.hpp"

void Ship::generate_coords(Coord start, int size, EShipDirection direction) {
    for (int i = 0; i < size; i++) {
        if (direction == EShipDirection::HORIZONTAL) {
            m_coords.push_back(Coord{start.x + i, start.y});
        } else {
            m_coords.push_back(Coord{start.x, start.y + i});
        }
    }
}

bool Ship::coord_already_hit(Coord coord) const {
    for (Coord cell : m_hits) {
        if (cell == coord) {
            return true;
        }
    }
    return false;
}

bool Ship::occupies(Coord coord) const {
    for (Coord cell : m_coords) {
        if (cell == coord) {
            return true;
        }
    }
    return false;
}

EHitResult Ship::hit(Coord coord) {
    if (!this->occupies(coord)) {
        return EHitResult::MISS;
    }

    if (coord_already_hit(coord)) {
        return EHitResult::ALREADY_HIT;
    }

    m_hits.push_back(coord);

    if (is_sunk()) {
        return EHitResult::SUNK;
    }

    return EHitResult::HIT;
}

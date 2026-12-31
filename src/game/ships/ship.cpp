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
bool Ship::coord_belongs_to_this_ship(Coord coord) const {
    for (Coord cell : m_coords) {
        if (cell == coord) {
            return true;
        }
    }
    return false;
}

bool Ship::this_ship_coord_already_hit(Coord coord) const {
    for (Coord cell : m_hits) {
        if (cell == coord) {
            return true;
        }
    }
    return false;
}

void Ship::hit(Coord coord) {
    // if this is not even ship coord, do nothing
    if (!coord_belongs_to_this_ship(coord)) {
        return;
    }

    // if this ship coord already hit, do nothing
    if (this_ship_coord_already_hit(coord)) {
        return;
    }

    // add hit to this ship
    m_hits.push_back(coord);
}

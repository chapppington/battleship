#include "field.hpp"
#include "../coord.hpp"
#include "../enums.hpp"

void Field::empty_field() {
    for (int i = 0; i < FIELD_SIZE; i++) {
        for (int j = 0; j < FIELD_SIZE; j++) {
            m_cells[i][j] = ECellType::EMPTY;
        }
    }
}

ECellType Field::get_cell(Coord coord) const {
    if (!is_coord_inside_field(coord)) {
        return ECellType::OUT_OF_FIELD;
    }

    return m_cells[coord.x][coord.y];
}

bool Field::can_place_ship(Ship ship) const {

    // ship has no coords
    if(ship.get_coords().empty()) {
        return false;
    }

    // ship is out of field
    for (Coord coord : ship.get_coords()) {
        if (!is_coord_inside_field(coord)) {
            return false;
        }
    }

    // ship is on top of another ship
    for (Coord coord : ship.get_coords()) {
        if (get_cell(coord) != ECellType::EMPTY) {
            return false;
        }
    }

    // ship is not touching another ship
    for (Coord coord : ship.get_coords()) {
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                // skip self
                if (dx == 0 && dy == 0) {
                    continue;
                }
                
                // get neighbor cell
                ECellType neighbor = get_cell(Coord{coord.x + dx, coord.y + dy});

                // skip out of field cell
                if (neighbor == ECellType::OUT_OF_FIELD) {
                    continue;
                }

                // if neighbor cell is not empty, ship is touching another ship
                if (neighbor != ECellType::EMPTY) {
                    return false;
                }
            }
        }
    }

    return true;
}

void Field::place_ship(Ship ship) {
    if (!can_place_ship(ship)) {
        return;
    }

    // add ship to field ships vector
    m_ships.push_back(ship);

    // set ship cells to SHIP
    for (Coord coord : ship.get_coords()) {
        m_cells[coord.x][coord.y] = ECellType::SHIP;
    }
}

void Field::clear() {
    m_ships.clear();
    empty_field();
}

EHitResult Field::shoot(Coord coord) {

    // if coord is out of field, return OUT_OF_FIELD
    if (!is_coord_inside_field(coord)) {
        return EHitResult::OUT_OF_FIELD;
    }

    // get cell type
    ECellType cell = m_cells[coord.x][coord.y];

    // if cell is already hit, return ALREADY_HIT
    if (cell == ECellType::MISS || cell == ECellType::HIT) {
        return EHitResult::ALREADY_HIT;
    }

    // if cell is empty, return MISS
    if (cell == ECellType::EMPTY) {
        m_cells[coord.x][coord.y] = ECellType::MISS;
        return EHitResult::MISS;
    }

    // check if ship occupies coord
    for (Ship& ship : m_ships) {
        if (!ship.occupies(coord)) {
            continue;
        }

        // hit ship
        EHitResult result = ship.hit(coord);

        // if ship is hit or sunk, set cell to HIT
        if (result == EHitResult::HIT || result == EHitResult::SUNK) {
            m_cells[coord.x][coord.y] = ECellType::HIT;
        }
        
        return result;
    }

    return EHitResult::MISS;
}   

bool Field::all_ships_sunk() const {

    // if no ships on field, return false
    if (m_ships.empty()) {
        return false;
    }

    // if any ship is not sunk, return false
    for (const Ship& ship : m_ships) {
        if (!ship.is_sunk()) {
            return false;
        }
    }

    // if all ships are sunk, return true
    return true;
}
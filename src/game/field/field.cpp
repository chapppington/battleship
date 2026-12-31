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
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
        return ECellType::INVALID;
    }

    return m_cells[coord.x][coord.y];
}
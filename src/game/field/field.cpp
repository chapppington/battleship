#include "field.hpp"
#include "../coord.hpp"
#include "../enums.hpp"

void Field::empty_field() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            m_cells[i][j] = ECellType::EMPTY;
        }
    }
}

ECellType Field::get_cell(Coord coord) const {
    if (!is_valid_coord(coord)) {
        return ECellType::INVALID;
    }

    return m_cells[coord.x][coord.y];
}
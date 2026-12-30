#pragma once
#include "../enums.hpp"
#include "../coord.hpp"
#include "../ships/ship.hpp"
#include <vector>

class Field {
    ECellType m_cells[FIELD_SIZE][FIELD_SIZE];
    std::vector<Ship> m_ships;

private:
    void empty_field();

public:
    Field() {
        empty_field();
    }

    ECellType get_cell(Coord coord) const;

    const std::vector<Ship>& get_ships() const { 
        return m_ships; 
    }
};
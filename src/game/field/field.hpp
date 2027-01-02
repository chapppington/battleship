#pragma once
#include "../enums.hpp"
#include "../coord.hpp"
#include "../ships/ship.hpp"
#include <vector>

class Field {
public:
    static constexpr int FIELD_SIZE = 10;

private:
    ECellType m_cells[FIELD_SIZE][FIELD_SIZE];
    std::vector<Ship> m_ships;

    void empty_field();

public:
    Field() {
        empty_field();
    }

    ECellType get_cell(Coord coord) const;

    const std::vector<Ship>& get_ships() const { 
        return m_ships; 
    }

    bool is_coord_inside_field(Coord coord) const {
        return coord.x >= 0 && coord.x < FIELD_SIZE && coord.y >= 0 && coord.y < FIELD_SIZE;
    }

    bool can_place_ship(Ship ship) const;
    
    void place_ship(Ship ship);

    void clear();

    EHitResult shoot(Coord coord);

    bool all_ships_sunk() const;
};
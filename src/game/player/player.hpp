#pragma once

#include "../field/field.hpp"
#include "../ships/ship.hpp"

class Player {
    Field m_field;
    bool m_is_ready = false;

public:
    void place_ship(Ship ship);
    void clear_ships();
    void set_ready();
    
    EHitResult shoot(Coord coord);

    const Field& get_field() const {
        return m_field;
    }

    bool has_all_ships_placed() const;

    bool is_ready() const {
        return m_is_ready;
    }
};

#pragma once

#include <vector>
#include "../coord.hpp"
#include "../enums.hpp"

class Ship {
private:
    std::vector<Coord> m_coords; // coords of this ship
    std::vector<Coord> m_hits; // coords of hits on this ship

    bool coord_belongs_to_this_ship(Coord coord) const;
    bool coord_already_hit(Coord coord) const;
    void generate_coords(Coord start, int size, EShipDirection direction);

public:
    Ship(Coord start, int size, EShipDirection direction) {
        generate_coords(start, size, direction);
    }

    const std::vector<Coord>& get_coords() const {
        return m_coords;
    }

    bool occupies(Coord coord) const;

    EHitResult hit(Coord coord);

    bool is_sunk() const {
        return m_coords.size() == m_hits.size();
    }

    bool is_alive() const {
        return !is_sunk();
    }
};

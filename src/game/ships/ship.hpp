#pragma once

#include <vector>
#include "../coord.hpp"

class Ship {
private:
    std::vector<Coord> m_coords; // coords of this ship
    std::vector<Coord> m_hits; // coords of hits on this ship


    bool coord_belongs_to_this_ship(Coord coord) const;
    bool this_ship_coord_already_hit(Coord coord) const;

public:
    Ship(std::vector<Coord> coords) : m_coords(coords) {}

    const std::vector<Coord>& get_coords() const {
        return m_coords;
    }

    void hit(Coord coord);

    bool is_sunk() const {
        return m_coords.size() == m_hits.size();
    }

    bool is_alive() const {
        return !is_sunk();
    }
};

#pragma once

#include <vector>
#include "../coord.hpp"

class Ship {
    std::vector<Coord> m_coords;
    std::vector<Coord> m_hits;

public:
    Ship(std::vector<Coord> coords) : m_coords(coords) {}

    const std::vector<Coord>& get_coords() const {
        return m_coords;
    }

    bool coord_belongs_to_this_ship(Coord coord) const {
        for (Coord cell : m_coords) {
            if (cell == coord) {
                return true;
            }
        }
        return false;
    }

    bool this_ship_coord_already_hit(Coord coord) const {
        for (Coord cell : m_hits) {
            if (cell == coord) {
                return true;
            }
        }
        return false;
    }

    void hit(Coord coord) {

        // if this is not even ship coord, do nothing
        if(!coord_belongs_to_this_ship(coord)) {
            return;
        }

        // if this ship coord already hit, do nothing
        if(this_ship_coord_already_hit(coord)) {
            return;
        }

        // add hit to this ship
        m_hits.push_back(coord);
    }

    bool is_sunk() const {
        return m_coords.size() == m_hits.size();
    }

    bool is_alive() const {
        return !is_sunk();
    }
};
#include "player.hpp"
#include "../ships/fleet.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

void Player::place_ship(Ship ship) {
    if (m_is_ready) {
        throw std::runtime_error("Player is already ready");
    }

    m_field.place_ship(ship);
}

void Player::clear_ships() {
    if (m_is_ready) {
        throw std::runtime_error("Player is already ready");
    }

    m_field.clear();
}

void Player::set_ready() {
    if (!has_all_ships_placed()) {
        throw std::runtime_error("Not all ships are placed");
    }

    m_is_ready = true;
}

EHitResult Player::shoot(Coord coord) {
    return m_field.shoot(coord);
}

bool Player::has_all_ships_placed() const {

    // make a vector of sizes of all ships placed
    std::vector<int> placed_sizes;

    // add the size of each ship to the vector
    for (const Ship& ship : m_field.get_ships()) {
        placed_sizes.push_back(static_cast<int>(ship.get_coords().size()));
    }

    // make a vector of sizes of the classic fleet
    std::vector<int> fleet_sizes = CLASSIC_FLEET;

    // sort the vectors
    std::sort(placed_sizes.begin(), placed_sizes.end());
    std::sort(fleet_sizes.begin(), fleet_sizes.end());
    
    // return true if the vectors are equal, meaning all ships from the classic fleet are placed
    return placed_sizes == fleet_sizes;
}

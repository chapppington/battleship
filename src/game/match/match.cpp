#include "match.hpp"
#include <stdexcept>

void Match::start() {
    m_state = EMatchState::PLACING_SHIPS;
    m_current_player_turn = 1;
}

Player& Match::get_player(int player) {
    if (player == 1) {
        return m_player1;
    }

    if (player == 2) {
        return m_player2;
    }

    throw std::runtime_error("Invalid player number");
}

const Player& Match::get_player(int player) const {
    if (player == 1) {
        return m_player1;
    }

    if (player == 2) {
        return m_player2;
    }

    throw std::runtime_error("Invalid player number");
}

void Match::place_ship(int player, Ship ship) {
    if (m_state != EMatchState::PLACING_SHIPS) {
        throw std::runtime_error("Match is not in placing ships state");
    }

    get_player(player).place_ship(ship);
}

void Match::clear_ships(int player) {
    if (m_state != EMatchState::PLACING_SHIPS) {
        throw std::runtime_error("Match is not in placing ships state");
    }

    get_player(player).clear_ships();
}

void Match::set_ready(int player) {
    if (m_state != EMatchState::PLACING_SHIPS) {
        throw std::runtime_error("Match is not in placing ships state");
    }

    get_player(player).set_ready();

    if (m_player1.is_ready() && m_player2.is_ready()) {
        m_state = EMatchState::RUNNING;
    }
}

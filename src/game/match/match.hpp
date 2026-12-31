#pragma once

#include "../enums.hpp"
#include "../player/player.hpp"

class Match {
    EMatchState m_state;

    Player m_player1;
    Player m_player2;

    int m_current_player_turn = 1;

public:
    void start();
    void finish();

    void place_ship(int player, Ship ship);
    void clear_ships(int player);
    void set_ready(int player);

    EMatchState get_state() const { return m_state; }

    Player& get_player(int player);
    const Player& get_player(int player) const;

    int get_current_player_turn() const { return m_current_player_turn; }

    EHitResult shoot(int player, Coord coord);
};

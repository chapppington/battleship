#include <catch2/catch_test_macros.hpp>

#include "game/match/match.hpp"
#include "game/ships/ship.hpp"

static void place_classic_fleet(Match& match, int player) {
    match.place_ship(player, Ship({0, 0}, 4, EShipDirection::HORIZONTAL));
    match.place_ship(player, Ship({0, 2}, 3, EShipDirection::HORIZONTAL));
    match.place_ship(player, Ship({4, 2}, 3, EShipDirection::HORIZONTAL));
    match.place_ship(player, Ship({0, 4}, 2, EShipDirection::HORIZONTAL));
    match.place_ship(player, Ship({3, 4}, 2, EShipDirection::HORIZONTAL));
    match.place_ship(player, Ship({6, 4}, 2, EShipDirection::HORIZONTAL));
    match.place_ship(player, Ship({0, 6}, 1, EShipDirection::HORIZONTAL));
    match.place_ship(player, Ship({2, 6}, 1, EShipDirection::HORIZONTAL));
    match.place_ship(player, Ship({4, 6}, 1, EShipDirection::HORIZONTAL));
    match.place_ship(player, Ship({6, 6}, 1, EShipDirection::HORIZONTAL));
}

static void start_running_match(Match& match) {
    match.start();
    place_classic_fleet(match, 1);
    place_classic_fleet(match, 2);
    match.set_ready(1);
    match.set_ready(2);
}

static void finish_match(Match& match) {
    start_running_match(match);

    const Coord fleet_cells[] = {
        {0, 0}, {1, 0}, {2, 0}, {3, 0},
        {0, 2}, {1, 2}, {2, 2},
        {4, 2}, {5, 2}, {6, 2},
        {0, 4}, {1, 4},
        {3, 4}, {4, 4},
        {6, 4}, {7, 4},
        {0, 6}, {2, 6}, {4, 6}, {6, 6},
    };

    for (int i = 0; i < 20; i++) {
        match.shoot(1, fleet_cells[i]);

        if (i < 19) {
            match.shoot(2, {9, i % 10});
        }
    }
}

TEST_CASE("match starts in placing ships") {
    Match match;
    match.start();

    REQUIRE(match.get_state() == EMatchState::PLACING_SHIPS);
    REQUIRE(match.get_current_player_turn() == 1);
}

TEST_CASE("player can place a ship on own field") {
    Match match;
    match.start();

    match.place_ship(1, Ship({0, 0}, 3, EShipDirection::HORIZONTAL));

    REQUIRE(match.get_player(1).get_field().get_ships().size() == 1);
    REQUIRE(match.get_player(1).get_field().get_cell({0, 0}) == ECellType::SHIP);
    REQUIRE(match.get_player(1).get_field().get_cell({1, 0}) == ECellType::SHIP);
    REQUIRE(match.get_player(1).get_field().get_cell({2, 0}) == ECellType::SHIP);
    REQUIRE(match.get_player(2).get_field().get_ships().empty());
}

TEST_CASE("second player places a ship on the other field") {
    Match match;
    match.start();

    match.place_ship(2, Ship({5, 5}, 2, EShipDirection::VERTICAL));

    REQUIRE(match.get_player(2).get_field().get_ships().size() == 1);
    REQUIRE(match.get_player(2).get_field().get_cell({5, 5}) == ECellType::SHIP);
    REQUIRE(match.get_player(2).get_field().get_cell({5, 6}) == ECellType::SHIP);
    REQUIRE(match.get_player(1).get_field().get_ships().empty());
}

TEST_CASE("place_ship rejects an invalid player") {
    Match match;
    match.start();

    REQUIRE_THROWS(match.place_ship(3, Ship({0, 0}, 1, EShipDirection::HORIZONTAL)));
}

TEST_CASE("full fleets do not start the match until both players are ready") {
    Match match;
    match.start();

    place_classic_fleet(match, 1);
    place_classic_fleet(match, 2);

    REQUIRE(match.get_state() == EMatchState::PLACING_SHIPS);

    match.set_ready(1);

    REQUIRE(match.get_player(1).is_ready() == true);
    REQUIRE(match.get_state() == EMatchState::PLACING_SHIPS);

    match.set_ready(2);

    REQUIRE(match.get_state() == EMatchState::RUNNING);
    REQUIRE(match.get_current_player_turn() == 1);
}

TEST_CASE("shoot is rejected before the match is running") {
    Match match;
    match.start();

    REQUIRE_THROWS(match.shoot(1, {0, 0}));
}

TEST_CASE("player shoots the opponent field") {
    Match match;
    start_running_match(match);

    REQUIRE(match.shoot(1, {0, 0}) == EHitResult::HIT);
    REQUIRE(match.get_player(2).get_field().get_cell({0, 0}) == ECellType::HIT);
    REQUIRE(match.get_player(1).get_field().get_cell({0, 0}) == ECellType::SHIP);
    REQUIRE(match.get_current_player_turn() == 2);
}

TEST_CASE("match finishes when the opponent fleet is sunk") {
    Match match;
    finish_match(match);

    REQUIRE(match.get_state() == EMatchState::FINISHED);
}

TEST_CASE("shoot is rejected when it is not the player's turn") {
    Match match;
    start_running_match(match);

    REQUIRE_THROWS(match.shoot(2, {0, 0}));
    REQUIRE(match.get_current_player_turn() == 1);
}

TEST_CASE("placement actions are rejected while the match is running") {
    Match match;
    start_running_match(match);

    REQUIRE_THROWS(match.place_ship(1, Ship({0, 9}, 1, EShipDirection::HORIZONTAL)));
    REQUIRE_THROWS(match.clear_ships(1));
    REQUIRE_THROWS(match.set_ready(1));
}

TEST_CASE("actions are rejected after the match is finished") {
    Match match;
    finish_match(match);

    REQUIRE_THROWS(match.shoot(1, {8, 8}));
    REQUIRE_THROWS(match.place_ship(1, Ship({0, 9}, 1, EShipDirection::HORIZONTAL)));
    REQUIRE_THROWS(match.clear_ships(1));
    REQUIRE_THROWS(match.set_ready(1));
}

TEST_CASE("player can reshuffle ships before ready") {
    Match match;
    match.start();

    match.place_ship(1, Ship({0, 0}, 4, EShipDirection::HORIZONTAL));
    match.clear_ships(1);
    match.place_ship(1, Ship({0, 9}, 4, EShipDirection::HORIZONTAL));

    REQUIRE(match.get_player(1).get_field().get_ships().size() == 1);
    REQUIRE(match.get_player(1).get_field().get_cell({0, 9}) == ECellType::SHIP);
    REQUIRE(match.get_state() == EMatchState::PLACING_SHIPS);
}

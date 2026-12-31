#include <catch2/catch_test_macros.hpp>

#include "game/match/match.hpp"
#include "game/ships/ship.hpp"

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

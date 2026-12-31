#include <catch2/catch_test_macros.hpp>

#include "game/player/player.hpp"
#include "game/ships/ship.hpp"

TEST_CASE("has_all_ships_placed is false on an empty field") {
    Player player;

    REQUIRE(player.has_all_ships_placed() == false);
}

TEST_CASE("has_all_ships_placed is false for a partial fleet") {
    Player player;
    player.place_ship(Ship({0, 0}, 4, EShipDirection::HORIZONTAL));

    REQUIRE(player.has_all_ships_placed() == false);
}

TEST_CASE("has_all_ships_placed is true when the classic fleet is placed") {
    Player player;

    player.place_ship(Ship({0, 0}, 4, EShipDirection::HORIZONTAL));
    player.place_ship(Ship({0, 2}, 3, EShipDirection::HORIZONTAL));
    player.place_ship(Ship({4, 2}, 3, EShipDirection::HORIZONTAL));
    player.place_ship(Ship({0, 4}, 2, EShipDirection::HORIZONTAL));
    player.place_ship(Ship({3, 4}, 2, EShipDirection::HORIZONTAL));
    player.place_ship(Ship({6, 4}, 2, EShipDirection::HORIZONTAL));
    player.place_ship(Ship({0, 6}, 1, EShipDirection::HORIZONTAL));
    player.place_ship(Ship({2, 6}, 1, EShipDirection::HORIZONTAL));
    player.place_ship(Ship({4, 6}, 1, EShipDirection::HORIZONTAL));
    player.place_ship(Ship({6, 6}, 1, EShipDirection::HORIZONTAL));

    REQUIRE(player.get_field().get_ships().size() == 10);
    REQUIRE(player.has_all_ships_placed() == true);
}

TEST_CASE("set_ready rejects a player without a full fleet") {
    Player player;
    player.place_ship(Ship({0, 0}, 4, EShipDirection::HORIZONTAL));

    REQUIRE_THROWS(player.set_ready());
    REQUIRE(player.is_ready() == false);
}

TEST_CASE("player can clear ships before ready") {
    Player player;
    player.place_ship(Ship({0, 0}, 4, EShipDirection::HORIZONTAL));

    player.clear_ships();

    REQUIRE(player.get_field().get_ships().empty());
    REQUIRE(player.get_field().get_cell({0, 0}) == ECellType::EMPTY);
}

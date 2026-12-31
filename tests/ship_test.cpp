#include <catch2/catch_test_macros.hpp>

#include "game/ships/ship.hpp"

TEST_CASE("horizontal ship gets consecutive cells") {
    Ship ship({2, 4}, 3, EShipDirection::HORIZONTAL);
    const std::vector<Coord>& coords = ship.get_coords();

    REQUIRE(coords.size() == 3);
    REQUIRE(coords[0] == Coord{2, 4});
    REQUIRE(coords[1] == Coord{3, 4});
    REQUIRE(coords[2] == Coord{4, 4});
}

TEST_CASE("vertical ship gets consecutive cells") {
    Ship ship({2, 4}, 3, EShipDirection::VERTICAL);
    const std::vector<Coord>& coords = ship.get_coords();

    REQUIRE(coords.size() == 3);
    REQUIRE(coords[0] == Coord{2, 4});
    REQUIRE(coords[1] == Coord{2, 5});
    REQUIRE(coords[2] == Coord{2, 6});
}

TEST_CASE("ship sinks after all cells are hit") {
    Ship ship({0, 0}, 2, EShipDirection::HORIZONTAL);

    REQUIRE(ship.is_alive() == true);

    REQUIRE(ship.hit({0, 0}) == EHitResult::HIT);
    REQUIRE(ship.is_sunk() == false);

    REQUIRE(ship.hit({0, 0}) == EHitResult::ALREADY_HIT);
    REQUIRE(ship.is_sunk() == false);

    REQUIRE(ship.hit({1, 0}) == EHitResult::SUNK);
    REQUIRE(ship.is_sunk() == true);
    REQUIRE(ship.is_alive() == false);
}

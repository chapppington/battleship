#include <catch_amalgamated.hpp>

#include "game/field/field.hpp"
#include "game/ships/ship.hpp"

TEST_CASE("empty field accepts a ship in the corner") {
    Field field;
    Ship ship({0, 0}, 3, EShipDirection::HORIZONTAL);

    REQUIRE(field.can_place_ship(ship) == true);
}

TEST_CASE("empty field accepts a vertical ship") {
    Field field;
    Ship ship({2, 4}, 4, EShipDirection::VERTICAL);

    REQUIRE(field.can_place_ship(ship) == true);
}

TEST_CASE("ship cannot go outside the field") {
    Field field;
    Ship ship({9, 0}, 3, EShipDirection::HORIZONTAL);

    REQUIRE(field.can_place_ship(ship) == false);
}

TEST_CASE("get_cell returns OUT_OF_FIELD for invalid coord") {
    Field field;

    REQUIRE(field.get_cell({-1, 0}) == ECellType::OUT_OF_FIELD);
    REQUIRE(field.get_cell({0, 10}) == ECellType::OUT_OF_FIELD);
}

TEST_CASE("new field cells are empty") {
    Field field;

    REQUIRE(field.get_cell({0, 0}) == ECellType::EMPTY);
    REQUIRE(field.get_cell({9, 9}) == ECellType::EMPTY);
}

#include <catch2/catch_test_macros.hpp>

#include "game/field/field.hpp"
#include "game/ships/ship.hpp"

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

TEST_CASE("can_place_ship accepts a ship in the corner") {
    Field field;
    Ship ship({0, 0}, 3, EShipDirection::HORIZONTAL);

    REQUIRE(field.can_place_ship(ship) == true);
}

TEST_CASE("can_place_ship rejects a ship outside the field") {
    Field field;
    Ship ship({9, 0}, 3, EShipDirection::HORIZONTAL);

    REQUIRE(field.can_place_ship(ship) == false);
}

TEST_CASE("can_place_ship rejects overlapping and touching ships") {
    Field field;
    field.place_ship(Ship({2, 2}, 3, EShipDirection::HORIZONTAL));

    REQUIRE(field.can_place_ship(Ship({3, 2}, 2, EShipDirection::VERTICAL)) == false);
    REQUIRE(field.can_place_ship(Ship({2, 3}, 3, EShipDirection::HORIZONTAL)) == false);
    REQUIRE(field.can_place_ship(Ship({5, 3}, 2, EShipDirection::VERTICAL)) == false);
    REQUIRE(field.can_place_ship(Ship({2, 4}, 3, EShipDirection::HORIZONTAL)) == true);
}

TEST_CASE("place_ship puts a ship in the corner") {
    Field field;
    Ship ship({0, 0}, 3, EShipDirection::HORIZONTAL);

    field.place_ship(ship);

    REQUIRE(field.get_ships().size() == 1);
    REQUIRE(field.get_cell({0, 0}) == ECellType::SHIP);
    REQUIRE(field.get_cell({1, 0}) == ECellType::SHIP);
    REQUIRE(field.get_cell({2, 0}) == ECellType::SHIP);
    REQUIRE(field.get_cell({3, 0}) == ECellType::EMPTY);
}

TEST_CASE("place_ship puts a vertical ship") {
    Field field;
    Ship ship({2, 4}, 4, EShipDirection::VERTICAL);

    field.place_ship(ship);

    REQUIRE(field.get_ships().size() == 1);
    REQUIRE(field.get_cell({2, 4}) == ECellType::SHIP);
    REQUIRE(field.get_cell({2, 5}) == ECellType::SHIP);
    REQUIRE(field.get_cell({2, 6}) == ECellType::SHIP);
    REQUIRE(field.get_cell({2, 7}) == ECellType::SHIP);
}

TEST_CASE("place_ship ignores a ship outside the field") {
    Field field;
    Ship ship({9, 0}, 3, EShipDirection::HORIZONTAL);

    field.place_ship(ship);

    REQUIRE(field.get_ships().empty());
    REQUIRE(field.get_cell({9, 0}) == ECellType::EMPTY);
}

TEST_CASE("place_ship ignores an overlapping ship") {
    Field field;
    field.place_ship(Ship({2, 2}, 3, EShipDirection::HORIZONTAL));

    field.place_ship(Ship({3, 2}, 2, EShipDirection::VERTICAL));

    REQUIRE(field.get_ships().size() == 1);
    REQUIRE(field.get_cell({3, 3}) == ECellType::EMPTY);
}

TEST_CASE("place_ship ignores a ship touching by side") {
    Field field;
    field.place_ship(Ship({2, 2}, 3, EShipDirection::HORIZONTAL));

    field.place_ship(Ship({2, 3}, 3, EShipDirection::HORIZONTAL));

    REQUIRE(field.get_ships().size() == 1);
    REQUIRE(field.get_cell({2, 3}) == ECellType::EMPTY);
}

TEST_CASE("place_ship ignores a ship touching by corner") {
    Field field;
    field.place_ship(Ship({2, 2}, 3, EShipDirection::HORIZONTAL));

    field.place_ship(Ship({5, 3}, 2, EShipDirection::VERTICAL));

    REQUIRE(field.get_ships().size() == 1);
    REQUIRE(field.get_cell({5, 3}) == ECellType::EMPTY);
}

TEST_CASE("shoot returns OUT_OF_FIELD outside the field") {
    Field field;

    REQUIRE(field.shoot({-1, 0}) == EHitResult::OUT_OF_FIELD);
    REQUIRE(field.shoot({0, 10}) == EHitResult::OUT_OF_FIELD);
}

TEST_CASE("shoot marks a miss on an empty cell") {
    Field field;

    REQUIRE(field.shoot({4, 4}) == EHitResult::MISS);
    REQUIRE(field.get_cell({4, 4}) == ECellType::MISS);
    REQUIRE(field.shoot({4, 4}) == EHitResult::ALREADY_HIT);
}

TEST_CASE("shoot hits and sinks a ship") {
    Field field;
    field.place_ship(Ship({1, 1}, 2, EShipDirection::HORIZONTAL));

    REQUIRE(field.shoot({1, 1}) == EHitResult::HIT);
    REQUIRE(field.get_cell({1, 1}) == ECellType::HIT);
    REQUIRE(field.shoot({1, 1}) == EHitResult::ALREADY_HIT);

    REQUIRE(field.shoot({2, 1}) == EHitResult::SUNK);
    REQUIRE(field.get_cell({2, 1}) == ECellType::HIT);
    REQUIRE(field.get_ships()[0].is_sunk() == true);
}

TEST_CASE("place_ship allows ships with one empty cell between them") {
    Field field;
    field.place_ship(Ship({2, 2}, 3, EShipDirection::HORIZONTAL));

    field.place_ship(Ship({2, 4}, 3, EShipDirection::HORIZONTAL));

    REQUIRE(field.get_ships().size() == 2);
    REQUIRE(field.get_cell({2, 4}) == ECellType::SHIP);
    REQUIRE(field.get_cell({3, 4}) == ECellType::SHIP);
    REQUIRE(field.get_cell({4, 4}) == ECellType::SHIP);
}

TEST_CASE("all_ships_sunk is false on an empty field") {
    Field field;

    REQUIRE(field.all_ships_sunk() == false);
}

TEST_CASE("all_ships_sunk is false while a ship is alive") {
    Field field;
    field.place_ship(Ship({1, 1}, 2, EShipDirection::HORIZONTAL));

    REQUIRE(field.all_ships_sunk() == false);

    field.shoot({1, 1});

    REQUIRE(field.all_ships_sunk() == false);
}

TEST_CASE("all_ships_sunk is false if only some ships are sunk") {
    Field field;
    field.place_ship(Ship({1, 1}, 1, EShipDirection::HORIZONTAL));
    field.place_ship(Ship({4, 4}, 1, EShipDirection::HORIZONTAL));

    field.shoot({1, 1});

    REQUIRE(field.all_ships_sunk() == false);
}

TEST_CASE("all_ships_sunk is true when every ship is sunk") {
    Field field;
    field.place_ship(Ship({1, 1}, 2, EShipDirection::HORIZONTAL));
    field.place_ship(Ship({4, 4}, 1, EShipDirection::HORIZONTAL));

    field.shoot({1, 1});
    field.shoot({2, 1});
    field.shoot({4, 4});

    REQUIRE(field.all_ships_sunk() == true);
}

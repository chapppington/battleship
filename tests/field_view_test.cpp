#include <catch2/catch_test_macros.hpp>

#include <string>

#include "client/field_view.hpp"
#include "game/field/field.hpp"
#include "game/ships/ship.hpp"

namespace {

std::string empty_row() { return " □  □  □  □  □  □  □  □  □  □ "; }

std::string expected_field(const std::string rows[Field::FIELD_SIZE]) {
  std::string text = "   0  1  2  3  4  5  6  7  8  9 \n";

  for (int i = 0; i < Field::FIELD_SIZE; i++) {
    text += static_cast<char>('A' + i);
    text += " ";
    text += rows[i];
    text += "\n";
  }

  return text;
}

} // namespace

TEST_CASE("render draws an empty field with letters and numbers") {
  Field field;
  FieldView view;
  std::string rows[Field::FIELD_SIZE];

  for (int i = 0; i < Field::FIELD_SIZE; i++) {
    rows[i] = empty_row();
  }

  REQUIRE(view.render(field) == expected_field(rows));
}

TEST_CASE("render draws a ship on the field") {
  Field field;
  FieldView view;
  field.place_ship(Ship({0, 0}, 3, EShipDirection::HORIZONTAL));

  std::string rows[Field::FIELD_SIZE];
  for (int i = 0; i < Field::FIELD_SIZE; i++) {
    rows[i] = empty_row();
  }

  rows[0] = " ■  □  □  □  □  □  □  □  □  □ ";
  rows[1] = " ■  □  □  □  □  □  □  □  □  □ ";
  rows[2] = " ■  □  □  □  □  □  □  □  □  □ ";

  REQUIRE(view.render(field) == expected_field(rows));
}

TEST_CASE("render draws a miss") {
  Field field;
  FieldView view;
  field.shoot({1, 2});

  std::string rows[Field::FIELD_SIZE];
  for (int i = 0; i < Field::FIELD_SIZE; i++) {
    rows[i] = empty_row();
  }

  rows[1] = " □  □  ×  □  □  □  □  □  □  □ ";

  REQUIRE(view.render(field) == expected_field(rows));
}

TEST_CASE("render draws a hit") {
  Field field;
  FieldView view;
  field.place_ship(Ship({0, 0}, 3, EShipDirection::HORIZONTAL));
  field.shoot({1, 0});

  std::string rows[Field::FIELD_SIZE];
  for (int i = 0; i < Field::FIELD_SIZE; i++) {
    rows[i] = empty_row();
  }

  rows[0] = " ■  □  □  □  □  □  □  □  □  □ ";
  rows[1] = " ●  □  □  □  □  □  □  □  □  □ ";
  rows[2] = " ■  □  □  □  □  □  □  □  □  □ ";

  REQUIRE(view.render(field) == expected_field(rows));
}

TEST_CASE("render highlights the cursor cell") {
  Field field;
  FieldView view;

  std::string rendered = view.render(field, {0, 0});

  REQUIRE(rendered.find("A [□] □  □  □  □  □  □  □  □  □ ") !=
          std::string::npos);
}

TEST_CASE("render highlights a ship under the cursor") {
  Field field;
  FieldView view;
  field.place_ship(Ship({0, 0}, 3, EShipDirection::HORIZONTAL));

  std::string rendered = view.render(field, {1, 0});

  REQUIRE(rendered.find("B [■] □  □  □  □  □  □  □  □  □ ") !=
          std::string::npos);
}

TEST_CASE("placement render draws letters on top and dots for empty cells") {
  Field field;
  FieldView view;

  std::string rendered = view.render_placement(field, {}, true);

  REQUIRE(rendered.find("    A  B  C  D  E  F  G  H  I  J") !=
          std::string::npos);
  REQUIRE(rendered.find(" 1   .  .  .  .  .  .  .  .  .  .") !=
          std::string::npos);
  REQUIRE(rendered.find("10   .  .  .  .  .  .  .  .  .  .") !=
          std::string::npos);
}

TEST_CASE("placement render draws a placed ship") {
  Field field;
  FieldView view;
  field.place_ship(Ship({0, 0}, 3, EShipDirection::HORIZONTAL));

  std::string rendered = view.render_placement(field, {}, true);

  REQUIRE(rendered.find(" 1   #  #  #  .  .  .  .  .  .  .") !=
          std::string::npos);
}

TEST_CASE("placement render draws a valid ship preview") {
  Field field;
  FieldView view;
  Ship ship({3, 4}, 3, EShipDirection::HORIZONTAL);

  std::string rendered = view.render_placement(field, ship.get_coords(), true);

  REQUIRE(rendered.find(" 5   .  .  . [+][+][+] .  .  .  .") !=
          std::string::npos);
}

TEST_CASE("placement render draws an invalid ship preview") {
  Field field;
  FieldView view;
  field.place_ship(Ship({0, 0}, 3, EShipDirection::HORIZONTAL));
  Ship ship({1, 0}, 2, EShipDirection::VERTICAL);

  std::string rendered = view.render_placement(field, ship.get_coords(), false);

  REQUIRE(rendered.find(" 1   # [x] #  .  .  .  .  .  .  .") !=
          std::string::npos);
  REQUIRE(rendered.find(" 2   . [x] .  .  .  .  .  .  .  .") !=
          std::string::npos);
}

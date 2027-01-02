#include <catch2/catch_test_macros.hpp>

#include <string>

#include "client/placement/engine.hpp"
#include "client/terminal/terminal.hpp"
#include "client/views/field/field_view.hpp"
#include "client/views/game/game_view.hpp"
#include "game/field/field.hpp"
#include "game/ships/ship.hpp"

std::string without_color(const std::string &text) {
  std::string plain;
  for (size_t i = 0; i < text.size(); i++) {
    if (text[i] == '\033') {
      while (i < text.size() && text[i] != 'm') {
        i++;
      }
      continue;
    }
    plain += text[i];
  }
  return plain;
}

TEST_CASE("field view draws letters on top and dots for empty cells") {
  Field field;
  FieldView view;

  std::string rendered = without_color(view.render(field));

  REQUIRE(rendered.find("    A  B  C  D  E  F  G  H  I  J") !=
          std::string::npos);
  REQUIRE(rendered.find(" 1   .  .  .  .  .  .  .  .  .  .") !=
          std::string::npos);
  REQUIRE(rendered.find("10   .  .  .  .  .  .  .  .  .  .") !=
          std::string::npos);
}

TEST_CASE("field view draws a ship") {
  Field field;
  FieldView view;
  field.place_ship(Ship({0, 0}, 3, EShipDirection::HORIZONTAL));

  std::string rendered = without_color(view.render(field));

  REQUIRE(rendered.find(" 1   #  #  #  .  .  .  .  .  .  .") !=
          std::string::npos);
}

TEST_CASE("field view draws a miss") {
  Field field;
  FieldView view;
  field.shoot({2, 1});

  std::string rendered = without_color(view.render(field));

  REQUIRE(rendered.find(" 2   .  .  ×  .  .  .  .  .  .  .") !=
          std::string::npos);
}

TEST_CASE("field view draws a hit") {
  Field field;
  FieldView view;
  field.place_ship(Ship({0, 0}, 3, EShipDirection::HORIZONTAL));
  field.shoot({1, 0});

  std::string rendered = without_color(view.render(field));

  REQUIRE(rendered.find(" 1   #  ●  #  .  .  .  .  .  .  .") !=
          std::string::npos);
}

TEST_CASE("placement screen shows title remaining ships and current size") {
  PlacementEngine placement;
  GameView view;

  std::string colored = view.render_placement(placement);
  std::string rendered = without_color(colored);

  REQUIRE(colored.find("\033[") != std::string::npos);
  REQUIRE(rendered.find("РАССТАНОВКА") != std::string::npos);
  REQUIRE(rendered.find("корабль: 4 клетки") != std::string::npos);
  REQUIRE(rendered.find("осталось: 4 3 3 2 2 2 1 1 1 1") != std::string::npos);
  REQUIRE(rendered.find(" 1  [+][+][+][+] .  .  .  .  .  .") !=
          std::string::npos);
}

TEST_CASE("placement screen keeps the ship inside the field") {
  PlacementEngine placement;
  GameView view;

  for (int i = 0; i < 9; i++) {
    placement.handle_key(Key::RIGHT);
  }

  std::string rendered = without_color(view.render_placement(placement));

  REQUIRE(rendered.find(" 1   .  .  .  .  .  . [+][+][+][+]") !=
          std::string::npos);
  REQUIRE(placement.can_place_current() == true);
}

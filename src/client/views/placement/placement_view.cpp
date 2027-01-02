#include "placement_view.hpp"

#include "../color.hpp"

#include "../../../game/coord.hpp"
#include "../../../game/enums.hpp"
#include "../../../game/field/field.hpp"
#include "../../../game/ships/ship.hpp"

#include <string>
#include <vector>

bool PlacementView::preview_contains(const std::vector<Coord> &preview,
                                     Coord coord) const {
  for (Coord cell : preview) {
    if (cell == coord) {
      return true;
    }
  }
  return false;
}

std::string PlacementView::render_field(const Field &field,
                                        const std::vector<Coord> &preview,
                                        bool preview_ok) const {
  std::string text = "    ";

  for (int x = 0; x < Field::FIELD_SIZE; x++) {
    text += color("32", std::string(1, static_cast<char>('A' + x)));
    text += "  ";
  }
  text += "\n";

  for (int y = 0; y < Field::FIELD_SIZE; y++) {
    int row = y + 1;
    if (row < 10) {
      text += " ";
    }
    text += color("32", std::to_string(row));
    text += "  ";

    for (int x = 0; x < Field::FIELD_SIZE; x++) {
      Coord coord{x, y};

      if (preview_contains(preview, coord)) {
        if (preview_ok) {
          text += color("92", "[+]");
        } else {
          text += color("91", "[x]");
        }
      } else if (field.get_cell(coord) == ECellType::SHIP) {
        text += color("97", " # ");
      } else {
        text += color("2;32", " . ");
      }
    }

    text += "\n";
  }

  return text;
}

std::string PlacementView::render(const PlacementEngine &placement) const {
  std::string text = color("1;92", "РАССТАНОВКА");

  if (placement.fleet_ready()) {
    text += "                         ";
    text += color("92", "флот готов");
    text += "\n";
  } else {
    text += "                         корабль: ";
    text += std::to_string(placement.current_ship_size());
    text += " клетки\n";
  }

  text += "осталось:";
  std::vector<int> remaining = placement.remaining_ships();
  if (remaining.empty()) {
    text += " -\n\n";
  } else {
    for (int size : remaining) {
      text += " ";
      text += std::to_string(size);
    }
    text += "\n\n";
  }

  std::vector<Coord> preview;
  bool preview_ok = false;
  if (!placement.fleet_ready()) {
    preview = placement.current_ship().get_coords();
    preview_ok = placement.can_place_current();
  }

  text += render_field(placement.field(), preview, preview_ok);
  text += "\n";
  text += color("92", "WASD");
  text += " двигать    ";
  text += color("92", "R");
  text += " повернуть    ";
  text += color("92", "Enter");
  text += " поставить    ";
  text += color("92", "C");
  text += " очистить    ";
  text += color("92", "q");
  text += " выход\n";
  return text;
}

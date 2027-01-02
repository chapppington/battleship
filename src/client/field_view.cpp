#include "field_view.hpp"

#include <string>
#include <vector>

#include "../game/coord.hpp"
#include "../game/enums.hpp"
#include "../game/field/field.hpp"

std::string FieldView::cell_symbol(ECellType cell_type) const {
  switch (cell_type) {
  case ECellType::EMPTY:
    return "□";
  case ECellType::SHIP:
    return "■";
  case ECellType::MISS:
    return "×";
  case ECellType::HIT:
    return "●";
  case ECellType::OUT_OF_FIELD:
    return " ";
  }
  return " ";
}

std::string FieldView::render_field(const Field &field, Coord cursor,
                                    bool show_cursor) const {
  std::string text = "  ";

  for (int i = 0; i < Field::FIELD_SIZE; i++) {
    text += " ";
    text += std::to_string(i);
    text += " ";
  }
  text += "\n";

  for (int i = 0; i < Field::FIELD_SIZE; i++) {
    char letter = 'A' + i;
    text += letter;
    text += " ";

    for (int j = 0; j < Field::FIELD_SIZE; j++) {
      Coord coord{i, j};
      std::string symbol = cell_symbol(field.get_cell(coord));

      if (show_cursor && coord == cursor) {
        text += "[";
        text += symbol;
        text += "]";
      } else {
        text += " ";
        text += symbol;
        text += " ";
      }
    }

    text += "\n";
  }

  return text;
}

std::string FieldView::render(const Field &field) const {
  return render_field(field, Coord{-1, -1}, false);
}

std::string FieldView::render(const Field &field, Coord cursor) const {
  return render_field(field, cursor, true);
}

bool FieldView::preview_contains(const std::vector<Coord> &preview,
                                 Coord coord) const {
  for (Coord cell : preview) {
    if (cell == coord) {
      return true;
    }
  }
  return false;
}

std::string FieldView::render_placement(const Field &field,
                                        const std::vector<Coord> &preview,
                                        bool preview_ok) const {
  std::string text = "    ";

  for (int x = 0; x < Field::FIELD_SIZE; x++) {
    text += static_cast<char>('A' + x);
    text += "  ";
  }
  text += "\n";

  for (int y = 0; y < Field::FIELD_SIZE; y++) {
    int row = y + 1;
    if (row < 10) {
      text += " ";
    }
    text += std::to_string(row);
    text += "  ";

    for (int x = 0; x < Field::FIELD_SIZE; x++) {
      Coord coord{x, y};

      if (preview_contains(preview, coord)) {
        if (preview_ok) {
          text += "[+]";
        } else {
          text += "[x]";
        }
      } else if (field.get_cell(coord) == ECellType::SHIP) {
        text += " # ";
      } else {
        text += " . ";
      }
    }

    text += "\n";
  }

  return text;
}

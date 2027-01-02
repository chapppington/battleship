#include "field_view.hpp"

#include "../color.hpp"

#include <string>

#include "../../../game/enums.hpp"
#include "../../../game/field/field.hpp"

std::string FieldView::cell(ECellType cell_type) const {
  switch (cell_type) {
  case ECellType::SHIP:
    return color("97", " # ");
  case ECellType::MISS:
    return color("36", " × ");
  case ECellType::HIT:
    return color("91", " ● ");
  case ECellType::EMPTY:
  case ECellType::OUT_OF_FIELD:
    return color("2;32", " . ");
  }
  return color("2;32", " . ");
}

std::string FieldView::render(const Field &field) const {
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
      text += cell(field.get_cell({x, y}));
    }

    text += "\n";
  }

  return text;
}

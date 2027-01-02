#include "field_view.hpp"

#include <iostream>
#include <string>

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

std::string FieldView::render(const Field& field) const {
    std::string text = "  ";

    for (int i = 0; i < Field::FIELD_SIZE; i++) {
        text += std::to_string(i);
        text += " ";
    }
    text += "\n";

    for (int i = 0; i < Field::FIELD_SIZE; i++) {
        text += static_cast<char>('A' + i);
        text += " ";

        for (int j = 0; j < Field::FIELD_SIZE; j++) {
            text += cell_symbol(field.get_cell(Coord(i, j)));
            text += " ";
        }

        text += "\n";
    }

    return text;
}

void FieldView::draw(const Field& field) const {
    std::cout << render(field);
}

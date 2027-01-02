#include "field_view.hpp"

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

std::string FieldView::render_field(const Field& field, Coord cursor, bool show_cursor) const {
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

std::string FieldView::render(const Field& field) const {
    return render_field(field, Coord{-1, -1}, false);
}

std::string FieldView::render(const Field& field, Coord cursor) const {
    return render_field(field, cursor, true);
}

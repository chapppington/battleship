#pragma once
#include <string>

#include "../game/coord.hpp"
#include "../game/field/field.hpp"

class FieldView {
    std::string cell_symbol(ECellType cell_type) const;
    std::string render_field(const Field& field, Coord cursor, bool show_cursor) const;

public:
    std::string render(const Field& field) const;
    std::string render(const Field& field, Coord cursor) const;
};

#pragma once
#include <string>

#include "../game/field/field.hpp"

class FieldView {
    std::string cell_symbol(ECellType cell_type) const;

public:
    std::string render(const Field& field) const;
    void draw(const Field& field) const;
};

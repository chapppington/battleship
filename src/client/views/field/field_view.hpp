#pragma once

#include <string>

#include "../../../game/field/field.hpp"

class FieldView {
  std::string cell(ECellType cell_type) const;

public:
  std::string render(const Field &field) const;
};

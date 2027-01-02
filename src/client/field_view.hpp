#pragma once
#include <string>
#include <vector>

#include "../game/coord.hpp"
#include "../game/field/field.hpp"

class FieldView {
  std::string cell_symbol(ECellType cell_type) const;
  std::string render_field(const Field &field, Coord cursor,
                           bool show_cursor) const;
  bool preview_contains(const std::vector<Coord> &preview, Coord coord) const;

public:
  std::string render(const Field &field) const;
  std::string render(const Field &field, Coord cursor) const;
  std::string render_placement(const Field &field,
                               const std::vector<Coord> &preview,
                               bool preview_ok) const;
};

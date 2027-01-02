#pragma once

#include "../../placement/engine.hpp"

#include <string>
#include <vector>

class PlacementView {
  bool preview_contains(const std::vector<Coord> &preview, Coord coord) const;
  std::string render_field(const Field &field, const std::vector<Coord> &preview,
                           bool preview_ok) const;

public:
  std::string render(const PlacementEngine &placement) const;
};

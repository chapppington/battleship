#pragma once

#include "../../placement/engine.hpp"
#include "../placement/placement_view.hpp"

#include <string>

class GameView {
  PlacementView m_placement_view;

public:
  std::string render_placement(const PlacementEngine &placement) const;
};

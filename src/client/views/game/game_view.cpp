#include "game_view.hpp"

std::string GameView::render_placement(const PlacementEngine &placement) const {
  return m_placement_view.render(placement);
}

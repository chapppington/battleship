#pragma once

#include "placement/engine.hpp"
#include "terminal/terminal.hpp"
#include "views/game/game_view.hpp"

class Client {
  PlacementEngine m_placement;
  GameView m_view;
  Terminal m_terminal;

  void draw() const;

public:
  void run();
};

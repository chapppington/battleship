#pragma once

#include "../../game/coord.hpp"
#include "../terminal/terminal.hpp"

class Cursor {
  Coord m_coord{0, 0};

public:
  void move(Key key);
  void reset();
  Coord coord() const;
};

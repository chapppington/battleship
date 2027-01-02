#pragma once

#include "../../game/coord.hpp"
#include "../../game/enums.hpp"
#include "../../game/field/field.hpp"
#include "../../game/ships/ship.hpp"
#include "../terminal/terminal.hpp"
#include "cursor.hpp"
#include "fleet.hpp"

#include <vector>

class PlacementEngine {
public:
  bool handle_key(Key key);

  const Field &field() const;
  bool fleet_ready() const;
  int current_ship_size() const;
  Ship current_ship() const;
  std::vector<int> remaining_ships() const;
  bool can_place_current() const;

private:
  Field m_field;
  Cursor m_cursor;
  Fleet m_fleet;
  EShipDirection m_direction = EShipDirection::HORIZONTAL;

  bool ship_inside_field(Coord start, EShipDirection direction) const;
  void move_cursor(Key key);
  void rotate_ship();
  void place_current_ship();
  void clear_placement();
};

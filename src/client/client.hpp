#pragma once

#include "../game/coord.hpp"
#include "../game/enums.hpp"
#include "../game/field/field.hpp"
#include "field_view.hpp"
#include "terminal.hpp"

class Client {
  Field m_field;
  FieldView m_view;
  Terminal m_terminal;
  Coord m_cursor{0, 0};
  EShipDirection m_direction = EShipDirection::HORIZONTAL;
  int m_fleet_index = 0;

  void draw() const;
  void move_cursor(Key key);
  void rotate_ship();
  void place_current_ship();
  void clear_placement();
  bool handle_key(Key key);
  bool fleet_ready() const;
  int current_ship_size() const;
  Ship current_ship() const;

public:
  void run();
};

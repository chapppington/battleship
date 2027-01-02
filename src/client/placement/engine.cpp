#include "engine.hpp"

bool PlacementEngine::fleet_ready() const { return m_fleet.ready(); }

int PlacementEngine::current_ship_size() const { return m_fleet.current_size(); }

Ship PlacementEngine::current_ship() const {
  return Ship(m_cursor.coord(), current_ship_size(), m_direction);
}

const Field &PlacementEngine::field() const { return m_field; }

std::vector<int> PlacementEngine::remaining_ships() const {
  return m_fleet.remaining();
}

bool PlacementEngine::can_place_current() const {
  if (fleet_ready()) {
    return false;
  }
  return m_field.can_place_ship(current_ship());
}

bool PlacementEngine::ship_inside_field(Coord start,
                                        EShipDirection direction) const {
  if (fleet_ready()) {
    return m_field.is_coord_inside_field(start);
  }

  Coord end = start;
  if (direction == EShipDirection::HORIZONTAL) {
    end.x += current_ship_size() - 1;
  } else {
    end.y += current_ship_size() - 1;
  }

  return m_field.is_coord_inside_field(start) &&
         m_field.is_coord_inside_field(end);
}

void PlacementEngine::move_cursor(Key key) {
  Cursor next = m_cursor;
  next.move(key);
  if (!ship_inside_field(next.coord(), m_direction)) {
    return;
  }
  m_cursor.move(key);
}

void PlacementEngine::rotate_ship() {
  if (fleet_ready()) {
    return;
  }

  EShipDirection next = m_direction == EShipDirection::HORIZONTAL
                            ? EShipDirection::VERTICAL
                            : EShipDirection::HORIZONTAL;
  if (!ship_inside_field(m_cursor.coord(), next)) {
    return;
  }
  m_direction = next;
}

void PlacementEngine::place_current_ship() {
  if (!can_place_current()) {
    return;
  }

  m_field.place_ship(current_ship());
  m_fleet.advance();
}

void PlacementEngine::clear_placement() {
  m_field.clear();
  m_fleet.reset();
  m_direction = EShipDirection::HORIZONTAL;
  m_cursor.reset();
}

bool PlacementEngine::handle_key(Key key) {
  if (key == Key::QUIT || key == Key::END) {
    return false;
  }

  if (key == Key::ROTATE) {
    rotate_ship();
    return true;
  }

  if (key == Key::PLACE) {
    place_current_ship();
    return true;
  }

  if (key == Key::CLEAR) {
    clear_placement();
    return true;
  }

  move_cursor(key);
  return true;
}

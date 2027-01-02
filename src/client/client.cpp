#include "client.hpp"

#include "../game/ships/fleet.hpp"
#include "../game/ships/ship.hpp"

#include <string>
#include <vector>

bool Client::fleet_ready() const {
  return m_fleet_index >= static_cast<int>(CLASSIC_FLEET.size());
}

int Client::current_ship_size() const {
  if (fleet_ready()) {
    return 0;
  }
  return CLASSIC_FLEET[m_fleet_index];
}

Ship Client::current_ship() const {
  return Ship(m_cursor, current_ship_size(), m_direction);
}

void Client::draw() const {
  std::string text = "РАССТАНОВКА";

  if (fleet_ready()) {
    text += "                         флот готов\n";
  } else {
    text += "                         корабль: ";
    text += std::to_string(current_ship_size());
    text += " клетки\n";
  }

  text += "осталось:";
  if (fleet_ready()) {
    text += " -\n\n";
  } else {
    for (int i = m_fleet_index; i < static_cast<int>(CLASSIC_FLEET.size());
         i++) {
      text += " ";
      text += std::to_string(CLASSIC_FLEET[i]);
    }
    text += "\n\n";
  }

  std::vector<Coord> preview;
  bool preview_ok = false;
  if (!fleet_ready()) {
    Ship ship = current_ship();
    preview = ship.get_coords();
    preview_ok = m_field.can_place_ship(ship);
  }

  text += m_view.render_placement(m_field, preview, preview_ok);
  text += "\nWASD двигать    R повернуть    Enter поставить    C очистить    q "
          "выход\n";

  m_terminal.clear();
  m_terminal.print(text);
}

void Client::move_cursor(Key key) {
  Coord next = m_cursor;

  if (key == Key::UP) {
    next.y -= 1;
  } else if (key == Key::DOWN) {
    next.y += 1;
  } else if (key == Key::LEFT) {
    next.x -= 1;
  } else if (key == Key::RIGHT) {
    next.x += 1;
  }

  if (m_field.is_coord_inside_field(next)) {
    m_cursor = next;
  }
}

void Client::rotate_ship() {
  if (fleet_ready()) {
    return;
  }

  if (m_direction == EShipDirection::HORIZONTAL) {
    m_direction = EShipDirection::VERTICAL;
  } else {
    m_direction = EShipDirection::HORIZONTAL;
  }
}

void Client::place_current_ship() {
  if (fleet_ready()) {
    return;
  }

  Ship ship = current_ship();
  if (!m_field.can_place_ship(ship)) {
    return;
  }

  m_field.place_ship(ship);
  m_fleet_index += 1;
}

void Client::clear_placement() {
  m_field.clear();
  m_fleet_index = 0;
  m_direction = EShipDirection::HORIZONTAL;
  m_cursor = Coord{0, 0};
}

bool Client::handle_key(Key key) {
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

void Client::run() {
  while (true) {
    draw();

    if (!handle_key(m_terminal.read_key())) {
      break;
    }
  }

  m_terminal.print("\n");
}

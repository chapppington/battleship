#include "cursor.hpp"

void Cursor::move(Key key) {
  if (key == Key::UP) {
    m_coord.y -= 1;
  } else if (key == Key::DOWN) {
    m_coord.y += 1;
  } else if (key == Key::LEFT) {
    m_coord.x -= 1;
  } else if (key == Key::RIGHT) {
    m_coord.x += 1;
  }
}

void Cursor::reset() { m_coord = Coord{0, 0}; }

Coord Cursor::coord() const { return m_coord; }

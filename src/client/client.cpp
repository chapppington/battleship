#include "client.hpp"

void Client::draw() const {
  m_terminal.clear();
  m_terminal.print(m_view.render_placement(m_placement));
}

void Client::run() {
  while (true) {
    draw();

    if (!m_placement.handle_key(m_terminal.read_key())) {
      break;
    }
  }

  m_terminal.print("\n");
}

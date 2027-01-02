#include "client.hpp"

void Client::draw() const {
    m_terminal.clear();
    m_terminal.print(m_view.render(m_field, m_cursor));
    m_terminal.print("стрелки — ход, q — выход");
}

void Client::move_cursor(Key key) {
    Coord next = m_cursor;

    if (key == Key::UP) {
        next.x -= 1;
    } else if (key == Key::DOWN) {
        next.x += 1;
    } else if (key == Key::LEFT) {
        next.y -= 1;
    } else if (key == Key::RIGHT) {
        next.y += 1;
    }

    if (m_field.is_coord_inside_field(next)) {
        m_cursor = next;
    }
}

bool Client::handle_key(Key key) {
    if (key == Key::QUIT || key == Key::END) {
        return false;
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

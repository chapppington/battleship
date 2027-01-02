#include "terminal.hpp"

#include <iostream>

#include <unistd.h>

Terminal::Terminal() {
  if (isatty(STDIN_FILENO)) {
    tcgetattr(STDIN_FILENO, &m_old);
    termios raw = m_old;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    m_raw = true;
  }

  if (isatty(STDOUT_FILENO)) {
    std::cout << "\033[?1049h\033[?25l" << std::flush;
    m_screen = true;
  }
}

Terminal::~Terminal() {
  if (m_screen) {
    std::cout << "\033[0m\033[?25h\033[?1049l" << std::flush;
  }

  if (m_raw) {
    tcsetattr(STDIN_FILENO, TCSANOW, &m_old);
  }
}

char Terminal::read_byte() const {
  char c = 0;
  if (read(STDIN_FILENO, &c, 1) != 1) {
    return 0;
  }
  return c;
}

void Terminal::clear() const {
  std::cout << "\033[H\033[2J\033[3J" << std::flush;
}

void Terminal::print(const std::string &text) const {
  std::cout << text << std::flush;
}

Key Terminal::read_key() const {
  char key = read_byte();
  if (key == 0) {
    return Key::END;
  }
  if (key == 'q' || key == 'Q') {
    return Key::QUIT;
  }
  if (key == 'w' || key == 'W') {
    return Key::UP;
  }
  if (key == 's' || key == 'S') {
    return Key::DOWN;
  }
  if (key == 'a' || key == 'A') {
    return Key::LEFT;
  }
  if (key == 'd' || key == 'D') {
    return Key::RIGHT;
  }
  if (key == 'r' || key == 'R') {
    return Key::ROTATE;
  }
  if (key == 'c' || key == 'C') {
    return Key::CLEAR;
  }
  if (key == '\n' || key == '\r' || key == ' ') {
    return Key::PLACE;
  }

  if (key == 27) {
    char second = read_byte();
    char third = read_byte();
    if (second == '[' || second == 'O') {
      if (third == 'A') {
        return Key::UP;
      }
      if (third == 'B') {
        return Key::DOWN;
      }
      if (third == 'C') {
        return Key::RIGHT;
      }
      if (third == 'D') {
        return Key::LEFT;
      }
    }
  }

  return Key::OTHER;
}

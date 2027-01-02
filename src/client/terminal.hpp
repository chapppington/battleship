#pragma once

#include <string>
#include <termios.h>

enum class Key {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    QUIT,
    OTHER,
    END,
};

class Terminal {
    termios m_old{};
    bool m_raw = false;
    bool m_screen = false;

    char read_byte() const;

public:
    Terminal();
    ~Terminal();

    void clear() const;
    void print(const std::string& text) const;
    Key read_key() const;
};

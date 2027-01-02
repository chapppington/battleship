#pragma once

#include "field_view.hpp"
#include "terminal.hpp"
#include "../game/coord.hpp"
#include "../game/field/field.hpp"

class Client {
    Field m_field;
    FieldView m_view;
    Terminal m_terminal;
    Coord m_cursor{0, 0};

    void draw() const;
    void move_cursor(Key key);
    bool handle_key(Key key);

public:
    void run();
};

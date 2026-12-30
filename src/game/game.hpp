#pragma once

#include "enums.hpp"
#include "field/field.hpp"

class Game {
    Field m_field;
    bool m_isRunning;
    
    public:
        void run();
        void stop();
};
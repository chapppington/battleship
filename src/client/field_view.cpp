#include "field_view.hpp"
#include <iostream>
#include "../game/field/field.hpp"
#include "../game/coord.hpp"

void FieldView::draw(Field& field) {
    std::cout << "  ";

    for (int i = 0; i < Field::FIELD_SIZE; i++) {
        std::cout << i << " ";
    }

    std::cout << std::endl;

    for (int i = 0; i < Field::FIELD_SIZE; i++) {
        char letter = static_cast<char>('A' + i);
        
        std::cout << letter << " ";

        for (int j = 0; j < Field::FIELD_SIZE; j++) {
            std::cout << field.get_cell(Coord(i, j)) << " ";
        }

        std::cout << std::endl;
    }
}
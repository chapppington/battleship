#include "client.hpp"

#include "field_view.hpp"
#include "../game/field/field.hpp"

void Client::run() {
    Field field;
    FieldView view;
    view.draw(field);
}

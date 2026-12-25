#include "gpio_buttons.hpp"

#include "board.hpp"

namespace avr {

void GpioButtons::init() {
    board::ButtonIncrement::makeInput();
    board::ButtonConfirm::makeInput();
}

bool GpioButtons::isPressed(hal::ButtonId id) {
    switch (id) {
        case hal::ButtonId::Increment: return !board::ButtonIncrement::read();
        case hal::ButtonId::Confirm: return !board::ButtonConfirm::read();
    }
    return false;
}

}  // namespace avr

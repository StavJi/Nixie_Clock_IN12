#pragma once

#include "hal/buttons.hpp"

namespace avr {

class GpioButtons final : public hal::IButtons {
public:
    void init();
    bool isPressed(hal::ButtonId id) override;
};

}  // namespace avr

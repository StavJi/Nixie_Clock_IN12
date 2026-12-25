#pragma once

#include "hal/display.hpp"

namespace avr {

// Four multiplexed tubes behind one 74141. Runs in Timer2 interrupts on its own.
class NixieDisplay final : public hal::IDisplay {
public:
    void init();
    void show(const hal::Digits& digits) override;
};

}  // namespace avr

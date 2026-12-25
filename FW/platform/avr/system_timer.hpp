#pragma once

#include "hal/timebase.hpp"

namespace avr {

// 1 ms tick from Timer0.
class SystemTimer final : public hal::ITimebase {
public:
    void init();
    uint32_t millis() override;
};

}  // namespace avr

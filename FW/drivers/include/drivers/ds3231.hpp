#pragma once

#include "hal/i2c_bus.hpp"
#include "hal/rtc.hpp"

namespace drivers {

class Ds3231 final : public hal::IRtc {
public:
    explicit constexpr Ds3231(hal::II2cBus& bus) : bus_(bus) {}

    hal::RtcStatus read(hal::TimeOfDay& time) override;
    bool write(const hal::TimeOfDay& time) override;

private:
    hal::II2cBus& bus_;
};

}  // namespace drivers

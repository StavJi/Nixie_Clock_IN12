#pragma once

#include "hal/i2c_bus.hpp"

namespace avr {

// I2C master on the TWI peripheral. Every wait has a limit, so a missing or
// stuck device ends with `false`, never with a frozen clock.
class TwiBus final : public hal::II2cBus {
public:
    void init();
    bool readRegisters(uint8_t address, uint8_t reg, uint8_t* data, uint8_t length) override;
    bool writeRegisters(uint8_t address, uint8_t reg, const uint8_t* data, uint8_t length) override;

private:
    void recover();
    bool finish(bool ok);
};

}  // namespace avr

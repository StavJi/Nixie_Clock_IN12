#pragma once

#include <stdint.h>

namespace hal {

// Register access to an I2C device. `address` is the 7-bit address.
class II2cBus {
public:
    virtual bool readRegisters(uint8_t address, uint8_t reg, uint8_t* data, uint8_t length) = 0;
    virtual bool writeRegisters(uint8_t address, uint8_t reg, const uint8_t* data, uint8_t length) = 0;

protected:
    ~II2cBus() = default;
};

}  // namespace hal

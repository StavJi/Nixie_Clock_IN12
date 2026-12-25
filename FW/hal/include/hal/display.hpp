#pragma once

#include <stdint.h>

namespace hal {

constexpr uint8_t kDigitCount = 4;
constexpr uint8_t kBlank = 0xFF;  // the tube stays dark

// Values for the tubes from left to right: 0-9 or kBlank.
struct Digits {
    uint8_t value[kDigitCount];
};

class IDisplay {
public:
    virtual void show(const Digits& digits) = 0;

protected:
    ~IDisplay() = default;
};

}  // namespace hal

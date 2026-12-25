#pragma once

#include <stdint.h>

namespace hal {

class ITimebase {
public:
    // Milliseconds since start. Wraps around, so always compare differences.
    virtual uint32_t millis() = 0;

protected:
    ~ITimebase() = default;
};

}  // namespace hal

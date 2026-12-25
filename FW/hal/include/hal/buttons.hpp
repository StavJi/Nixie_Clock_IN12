#pragma once

#include <stdint.h>

namespace hal {

enum class ButtonId : uint8_t { Increment, Confirm };

class IButtons {
public:
    // Immediate state of the contact, without debouncing.
    virtual bool isPressed(ButtonId id) = 0;

protected:
    ~IButtons() = default;
};

}  // namespace hal

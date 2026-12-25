#pragma once

#include <stdint.h>

namespace app {

// Debounces one button and turns it into events. Each event is reported for
// exactly one update() call per press.
class Button {
public:
    void update(bool contactClosed, uint32_t now);

    bool isDown() const { return down_; }
    bool wasPressed() const { return pressed_; }          // right after the press
    bool wasLongPressed() const { return longPressed_; }  // after holding it for kLongPressMs

private:
    uint32_t changedAt_ = 0;  // when the raw contact last changed
    uint32_t downSince_ = 0;
    bool contact_ = false;
    bool down_ = false;
    bool longReported_ = false;
    bool pressed_ = false;
    bool longPressed_ = false;
};

}  // namespace app

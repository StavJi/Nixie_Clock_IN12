#pragma once

#include <stdint.h>

// Behaviour of the clock. Pins and display timing are in platform/avr/board.hpp.
namespace app::config {

constexpr uint32_t kDebounceMs = 20;
constexpr uint32_t kLongPressMs = 2500;        // hold either button this long to set the time
constexpr uint32_t kSettingTimeoutMs = 10000;  // leaves the setting without saving
constexpr uint32_t kConfirmMs = 3000;          // the new time blinks after saving

constexpr uint32_t kBlinkPeriodMs = 1000;
constexpr uint32_t kBlinkOnMs = 800;

constexpr uint32_t kRtcPollMs = 100;
constexpr uint8_t kRtcErrorLimit = 10;  // failed reads in a row before the display starts blinking

// Every full hour all tubes run through 0-9 against cathode poisoning.
constexpr uint32_t kCathodeStepMs = 500;
constexpr uint8_t kCathodeSteps = 10;

}  // namespace app::config

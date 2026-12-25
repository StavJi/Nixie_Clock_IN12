#pragma once

#include <stdint.h>

namespace hal {

struct TimeOfDay {
    uint8_t hours;    // 0-23
    uint8_t minutes;  // 0-59
    uint8_t seconds;  // 0-59
};

enum class RtcStatus : uint8_t {
    Ok,        // time is valid
    TimeLost,  // the RTC answers but was without power, its time means nothing
    Error,     // no answer or nonsense data
};

class IRtc {
public:
    // Fills `time` only when it returns RtcStatus::Ok.
    virtual RtcStatus read(TimeOfDay& time) = 0;

    // Sets the time and clears the "time lost" state. False when the RTC did not accept it.
    virtual bool write(const TimeOfDay& time) = 0;

protected:
    ~IRtc() = default;
};

}  // namespace hal

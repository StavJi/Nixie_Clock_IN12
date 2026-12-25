#pragma once

#include <stdint.h>

#include "app/button.hpp"
#include "hal/buttons.hpp"
#include "hal/display.hpp"
#include "hal/rtc.hpp"
#include "hal/timebase.hpp"

namespace app {

// The whole behaviour of the clock as a state machine. update() never waits,
// call it from the main loop as often as possible.
class ClockApp {
public:
    constexpr ClockApp(hal::IDisplay& display, hal::IRtc& rtc, hal::IButtons& buttons,
                       hal::ITimebase& timebase)
        : display_(display), rtc_(rtc), buttons_(buttons), timebase_(timebase) {}

    void update();

private:
    enum class Mode : uint8_t {
        Running,
        CathodeCare,  // hourly run through all digits
        SetHours,
        SetMinutes,
        Confirm,  // the saved time blinks
    };

    void enter(Mode mode);
    void updateRunning();
    void updateCathodeCare();
    void updateSetting();
    void save();
    void pollRtc();
    void render();

    hal::IDisplay& display_;
    hal::IRtc& rtc_;
    hal::IButtons& buttons_;
    hal::ITimebase& timebase_;

    Button increment_{};
    Button confirm_{};

    uint32_t now_ = 0;
    uint32_t modeSince_ = 0;
    uint32_t lastActivity_ = 0;
    uint32_t lastPoll_ = 0;

    hal::TimeOfDay time_{0, 0, 0};  // shown time; the edited one while setting
    Mode mode_ = Mode::Running;
    uint8_t rtcErrors_ = 0;
    bool polled_ = false;
    bool timeKnown_ = false;
};

}  // namespace app

#include "app/clock_app.hpp"

#include "app/config.hpp"

namespace app {
namespace {

constexpr uint8_t kBlinkHours = 0b0011;  // bit 0 is the leftmost tube
constexpr uint8_t kBlinkMinutes = 0b1100;
constexpr uint8_t kBlinkAll = 0b1111;

hal::Digits toDigits(const hal::TimeOfDay& time) {
    hal::Digits d{{static_cast<uint8_t>(time.hours / 10), static_cast<uint8_t>(time.hours % 10),
                   static_cast<uint8_t>(time.minutes / 10), static_cast<uint8_t>(time.minutes % 10)}};
    // 9:42 goes without the leading zero, but 00:15 keeps it.
    if (d.value[0] == 0 && d.value[1] != 0) d.value[0] = hal::kBlank;
    return d;
}

}  // namespace

void ClockApp::update() {
    now_ = timebase_.millis();
    increment_.update(buttons_.isPressed(hal::ButtonId::Increment), now_);
    confirm_.update(buttons_.isPressed(hal::ButtonId::Confirm), now_);

    switch (mode_) {
        case Mode::Running:
            updateRunning();
            break;
        case Mode::CathodeCare:
            updateCathodeCare();
            break;
        case Mode::SetHours:
        case Mode::SetMinutes:
            updateSetting();
            break;
        case Mode::Confirm:
            if (now_ - modeSince_ >= config::kConfirmMs) enter(Mode::Running);
            break;
    }

    render();
}

void ClockApp::enter(Mode mode) {
    mode_ = mode;
    modeSince_ = now_;
    lastActivity_ = now_;
}

void ClockApp::updateRunning() {
    if (increment_.wasLongPressed() || confirm_.wasLongPressed()) {
        enter(Mode::SetHours);
        return;
    }
    if (!polled_ || now_ - lastPoll_ >= config::kRtcPollMs) {
        polled_ = true;
        lastPoll_ = now_;
        pollRtc();
    }
}

void ClockApp::pollRtc() {
    hal::TimeOfDay fresh{0, 0, 0};
    hal::RtcStatus status = rtc_.read(fresh);

    if (status == hal::RtcStatus::TimeLost) {
        // First start or an empty backup battery: count from midnight.
        fresh = {0, 0, 0};
        status = rtc_.write(fresh) ? hal::RtcStatus::Ok : hal::RtcStatus::Error;
    }

    if (status != hal::RtcStatus::Ok) {
        if (rtcErrors_ < config::kRtcErrorLimit) ++rtcErrors_;
        return;
    }

    const bool hourChanged = timeKnown_ && fresh.hours != time_.hours;
    rtcErrors_ = 0;
    timeKnown_ = true;
    time_ = fresh;
    if (hourChanged) enter(Mode::CathodeCare);
}

void ClockApp::updateCathodeCare() {
    if (increment_.wasLongPressed() || confirm_.wasLongPressed()) {
        enter(Mode::SetHours);
    } else if (now_ - modeSince_ >= config::kCathodeSteps * config::kCathodeStepMs) {
        enter(Mode::Running);
    }
}

void ClockApp::updateSetting() {
    if (increment_.isDown() || confirm_.isDown()) lastActivity_ = now_;

    if (now_ - lastActivity_ >= config::kSettingTimeoutMs) {
        // Forget the edited time. The next RTC read must not look like a change of the hour.
        timeKnown_ = false;
        polled_ = false;
        enter(Mode::Running);
        return;
    }

    if (increment_.wasPressed()) {
        if (mode_ == Mode::SetHours) {
            time_.hours = static_cast<uint8_t>((time_.hours + 1) % 24);
        } else {
            time_.minutes = static_cast<uint8_t>((time_.minutes + 1) % 60);
        }
    } else if (confirm_.wasPressed()) {
        if (mode_ == Mode::SetHours) {
            enter(Mode::SetMinutes);
        } else {
            save();
        }
    }
}

void ClockApp::save() {
    time_.seconds = 0;
    if (rtc_.write(time_)) {
        rtcErrors_ = 0;
        timeKnown_ = true;
        enter(Mode::Confirm);
    } else {
        // Not saved, so no confirmation. The display keeps blinking until the RTC answers.
        rtcErrors_ = config::kRtcErrorLimit;
        timeKnown_ = false;
        enter(Mode::Running);
    }
}

void ClockApp::render() {
    hal::Digits digits = toDigits(time_);
    uint8_t blink = 0;

    switch (mode_) {
        case Mode::Running:
            if (rtcErrors_ >= config::kRtcErrorLimit) {
                blink = kBlinkAll;
            } else if (!timeKnown_) {
                digits = {{hal::kBlank, hal::kBlank, hal::kBlank, hal::kBlank}};
            }
            break;
        case Mode::CathodeCare: {
            const uint8_t step = static_cast<uint8_t>((now_ - modeSince_) / config::kCathodeStepMs);
            digits = {{step, step, step, step}};
            break;
        }
        case Mode::SetHours:
            blink = kBlinkHours;
            break;
        case Mode::SetMinutes:
            blink = kBlinkMinutes;
            break;
        case Mode::Confirm:
            blink = kBlinkAll;
            break;
    }

    // The period starts with the last key press, so a changed digit is visible at once.
    if (blink && (now_ - lastActivity_) % config::kBlinkPeriodMs >= config::kBlinkOnMs) {
        for (uint8_t i = 0; i < hal::kDigitCount; ++i) {
            if (blink & (1 << i)) digits.value[i] = hal::kBlank;
        }
    }

    display_.show(digits);
}

}  // namespace app

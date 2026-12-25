#include "app/clock_app.hpp"
#include "app/config.hpp"
#include "check.hpp"

namespace {

constexpr uint8_t B = hal::kBlank;

// The clock on a desk: fake hardware driven by simulated time.
struct Bench final : hal::IDisplay, hal::IRtc, hal::IButtons, hal::ITimebase {
    explicit Bench(uint32_t startMs = 0) : ms(startMs) {}

    void show(const hal::Digits& d) override { shown = d; }
    hal::RtcStatus read(hal::TimeOfDay& t) override {
        if (status == hal::RtcStatus::Ok) t = rtc;
        return status;
    }
    bool write(const hal::TimeOfDay& t) override {
        if (status == hal::RtcStatus::Error) return false;
        rtc = t;
        status = hal::RtcStatus::Ok;
        ++writes;
        return true;
    }
    bool isPressed(hal::ButtonId id) override { return id == hal::ButtonId::Increment ? inc : ok; }
    uint32_t millis() override { return ms; }

    void run(uint32_t duration) {
        for (uint32_t i = 0; i < duration; ++i) {
            ++ms;
            clock.update();
        }
    }
    void press(bool& button, uint32_t duration = 60) {
        button = true;
        run(duration);
        button = false;
        run(60);
    }
    bool shows(uint8_t a, uint8_t b, uint8_t c, uint8_t d) const {
        return shown.value[0] == a && shown.value[1] == b && shown.value[2] == c && shown.value[3] == d;
    }

    uint32_t ms;
    hal::Digits shown{};
    hal::TimeOfDay rtc{0, 0, 0};
    hal::RtcStatus status = hal::RtcStatus::Ok;
    int writes = 0;
    bool inc = false;
    bool ok = false;
    app::ClockApp clock{*this, *this, *this, *this};
};

}  // namespace

TEST(shows_time_and_hides_leading_zero) {
    Bench b;
    b.rtc = {12, 34, 0};
    b.run(10);
    CHECK(b.shows(1, 2, 3, 4));
    b.rtc = {12, 35, 0};
    b.run(200);
    CHECK(b.shows(1, 2, 3, 5));

    Bench morning;
    morning.rtc = {9, 42, 0};
    morning.run(10);
    CHECK(morning.shows(B, 9, 4, 2));

    Bench midnight;
    midnight.rtc = {0, 15, 0};
    midnight.run(10);
    CHECK(midnight.shows(0, 0, 1, 5));
}

TEST(no_cathode_care_right_after_start) {
    Bench b;
    b.rtc = {17, 5, 0};
    for (int i = 0; i < 1000; ++i) {
        b.run(1);
        CHECK(b.shows(1, 7, 0, 5));
    }
}

TEST(cathode_care_runs_exactly_once_per_hour) {
    Bench b;
    b.rtc = {12, 59, 59};
    b.run(500);
    b.rtc = {13, 0, 0};
    b.run(100);
    b.run(250);
    for (uint8_t d = 0; d < 10; ++d) {
        CHECK(b.shows(d, d, d, d));
        b.run(500);
    }
    for (int i = 0; i < 20000; ++i) {
        b.run(1);
        CHECK(b.shows(1, 3, 0, 0));
    }
}

TEST(lost_time_starts_from_midnight) {
    Bench b;
    b.rtc = {7, 77, 0};
    b.status = hal::RtcStatus::TimeLost;
    b.run(300);
    CHECK(b.writes == 1);
    CHECK(b.shows(0, 0, 0, 0));
}

TEST(setting_the_time) {
    Bench b;
    b.rtc = {22, 58, 30};
    b.run(100);
    b.press(b.inc);  // a short press does nothing
    b.press(b.ok);
    CHECK(b.shows(2, 2, 5, 8));

    b.press(b.inc, 2600);  // the long press only enters the setting, it does not add an hour
    b.press(b.inc);
    CHECK(b.shows(2, 3, 5, 8));
    b.press(b.inc);
    CHECK(b.shows(0, 0, 5, 8));  // 23 -> 00
    b.press(b.inc);
    CHECK(b.shows(B, 1, 5, 8));
    b.press(b.ok);
    b.press(b.inc);
    b.press(b.inc);
    CHECK(b.shows(B, 1, 0, 0));  // 59 -> 00, hours stay
    CHECK(b.writes == 0);
    b.press(b.ok);
    CHECK(b.writes == 1);
    CHECK(b.rtc.hours == 1 && b.rtc.minutes == 0 && b.rtc.seconds == 0);

    b.run(app::config::kConfirmMs);
    for (int i = 0; i < 3000; ++i) {  // back to normal, without cathode care or blinking
        b.run(1);
        CHECK(b.shows(B, 1, 0, 0));
    }
}

TEST(setting_blinks_the_edited_pair) {
    Bench b;
    b.rtc = {12, 34, 0};
    b.run(100);
    b.press(b.ok, 2600);  // either button enters the setting
    b.run(850);
    CHECK(b.shows(B, B, 3, 4));
    b.run(200);
    CHECK(b.shows(1, 2, 3, 4));
    b.press(b.ok);
    b.run(850);
    CHECK(b.shows(1, 2, B, B));
}

TEST(setting_times_out_without_saving) {
    Bench b;
    b.rtc = {12, 34, 0};
    b.run(100);
    b.press(b.inc, 2600);
    b.press(b.inc);
    b.press(b.inc);
    b.run(9000);
    CHECK(b.shows(1, 4, 3, 4) || b.shows(B, B, 3, 4));  // still editing
    b.run(1200);
    CHECK(b.writes == 0);
    for (int i = 0; i < 1000; ++i) {
        b.run(1);
        CHECK(b.shows(1, 2, 3, 4));
    }
}

TEST(contact_bounce_counts_once) {
    Bench b;
    b.rtc = {12, 0, 0};
    b.run(100);
    b.press(b.inc, 2600);
    for (int i = 0; i < 5; ++i) {
        b.inc = !b.inc;
        b.run(3);
    }
    b.inc = true;
    b.run(100);
    for (int i = 0; i < 4; ++i) {
        b.inc = !b.inc;
        b.run(3);
    }
    b.inc = false;
    b.run(100);
    CHECK(b.shows(1, 3, 0, 0));
}

TEST(rtc_failure_blinks_and_recovers) {
    Bench b;
    b.rtc = {12, 34, 0};
    b.run(100);
    b.status = hal::RtcStatus::Error;
    b.run(300);
    CHECK(b.shows(1, 2, 3, 4));  // a short glitch is not visible
    int lit = 0, dark = 0;
    b.run(1500);
    for (int i = 0; i < 1000; ++i) {
        b.run(1);
        if (b.shows(1, 2, 3, 4)) ++lit;
        if (b.shows(B, B, B, B)) ++dark;
    }
    CHECK(lit == 800 && dark == 200);
    b.status = hal::RtcStatus::Ok;
    b.run(200);
    for (int i = 0; i < 1000; ++i) {
        b.run(1);
        CHECK(b.shows(1, 2, 3, 4));
    }
}

TEST(failed_save_is_not_confirmed) {
    Bench b;
    b.rtc = {12, 34, 0};
    b.run(100);
    b.press(b.inc, 2600);
    b.press(b.inc);
    b.press(b.ok);
    b.status = hal::RtcStatus::Error;
    b.press(b.ok);
    CHECK(b.writes == 0);
    b.status = hal::RtcStatus::Ok;
    b.run(200);
    CHECK(b.shows(1, 2, 3, 4));
}

TEST(survives_millisecond_counter_wraparound) {
    Bench b(0xFFFFFFFFu - 3000);
    b.rtc = {12, 34, 0};
    b.run(1000);
    b.press(b.inc, 2600);  // the counter wraps while the button is held
    b.press(b.inc);
    CHECK(b.shows(1, 3, 3, 4));
}

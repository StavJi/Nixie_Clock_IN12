#include <cstring>

#include "check.hpp"
#include "drivers/ds3231.hpp"

namespace {

struct FakeBus final : hal::II2cBus {
    uint8_t regs[0x13] = {};
    bool present = true;

    bool readRegisters(uint8_t address, uint8_t reg, uint8_t* data, uint8_t length) override {
        if (!present || address != 0x68) return false;
        std::memcpy(data, regs + reg, length);
        return true;
    }
    bool writeRegisters(uint8_t address, uint8_t reg, const uint8_t* data, uint8_t length) override {
        if (!present || address != 0x68) return false;
        std::memcpy(regs + reg, data, length);
        return true;
    }
    void setTime(uint8_t h, uint8_t m, uint8_t s) { regs[0] = s, regs[1] = m, regs[2] = h; }
};

}  // namespace

using hal::RtcStatus;

TEST(ds3231_reads_24_hour_time) {
    FakeBus bus;
    drivers::Ds3231 rtc(bus);
    hal::TimeOfDay t{};
    bus.setTime(0x23, 0x59, 0x08);
    CHECK(rtc.read(t) == RtcStatus::Ok);
    CHECK(t.hours == 23 && t.minutes == 59 && t.seconds == 8);
}

TEST(ds3231_reads_12_hour_time) {
    FakeBus bus;
    drivers::Ds3231 rtc(bus);
    hal::TimeOfDay t{};
    bus.setTime(0x40 | 0x12, 0, 0);  // 12 AM
    CHECK(rtc.read(t) == RtcStatus::Ok && t.hours == 0);
    bus.setTime(0x40 | 0x20 | 0x12, 0, 0);  // 12 PM
    CHECK(rtc.read(t) == RtcStatus::Ok && t.hours == 12);
    bus.setTime(0x40 | 0x20 | 0x11, 0, 0);  // 11 PM
    CHECK(rtc.read(t) == RtcStatus::Ok && t.hours == 23);
}

TEST(ds3231_reports_lost_time_until_written) {
    FakeBus bus;
    drivers::Ds3231 rtc(bus);
    hal::TimeOfDay t{};
    bus.regs[0x0F] = 0x88;
    CHECK(rtc.read(t) == RtcStatus::TimeLost);
    CHECK(rtc.write({19, 45, 0}));
    CHECK(bus.regs[2] == 0x19 && bus.regs[1] == 0x45 && bus.regs[0] == 0);
    CHECK(bus.regs[0x0F] == 0x08);  // other status bits untouched
    CHECK(rtc.read(t) == RtcStatus::Ok && t.hours == 19 && t.minutes == 45);
}

TEST(ds3231_rejects_missing_chip_and_nonsense) {
    FakeBus bus;
    drivers::Ds3231 rtc(bus);
    hal::TimeOfDay t{1, 2, 3};
    bus.setTime(0x24, 0, 0);
    CHECK(rtc.read(t) == RtcStatus::Error);
    bus.setTime(0x12, 0x5A, 0);
    CHECK(rtc.read(t) == RtcStatus::Error);
    bus.setTime(0x12, 0x30, 0);
    bus.regs[0x0F] = 0xFF;  // floating bus must not look like lost time
    CHECK(rtc.read(t) == RtcStatus::Error);
    bus.present = false;
    CHECK(rtc.read(t) == RtcStatus::Error);
    CHECK(!rtc.write({0, 0, 0}));
    CHECK(t.hours == 1 && t.minutes == 2 && t.seconds == 3);
}

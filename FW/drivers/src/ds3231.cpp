#include "drivers/ds3231.hpp"

namespace drivers {
namespace {

constexpr uint8_t kAddress = 0x68;

constexpr uint8_t kRegSeconds = 0x00;  // followed by minutes and hours
constexpr uint8_t kRegStatus = 0x0F;

constexpr uint8_t kStatusOsf = 0x80;         // oscillator was stopped, time is not valid
constexpr uint8_t kStatusAlwaysZero = 0x70;  // these bits read as 0 on a healthy bus

constexpr uint8_t kHours12Mode = 0x40;
constexpr uint8_t kHoursPm = 0x20;

constexpr uint8_t toBcd(uint8_t value) {
    return static_cast<uint8_t>(((value / 10) << 4) | (value % 10));
}

// False when `bcd` is not a valid BCD number or exceeds `max`.
bool fromBcd(uint8_t bcd, uint8_t max, uint8_t& value) {
    const uint8_t units = bcd & 0x0F;
    if (units > 9) return false;
    value = static_cast<uint8_t>((bcd >> 4) * 10 + units);
    return value <= max;
}

bool decodeHours(uint8_t raw, uint8_t& hours) {
    if (raw & 0x80) return false;
    if (!(raw & kHours12Mode)) return fromBcd(raw, 23, hours);

    // The module may arrive in 12-hour mode: 12 AM is 0, 12 PM is 12.
    if (!fromBcd(raw & 0x1F, 12, hours) || hours == 0) return false;
    if (hours == 12) hours = 0;
    if (raw & kHoursPm) hours += 12;
    return true;
}

}  // namespace

hal::RtcStatus Ds3231::read(hal::TimeOfDay& time) {
    uint8_t status;
    if (!bus_.readRegisters(kAddress, kRegStatus, &status, 1)) return hal::RtcStatus::Error;
    if (status & kStatusAlwaysZero) return hal::RtcStatus::Error;
    if (status & kStatusOsf) return hal::RtcStatus::TimeLost;

    // One transaction: the chip latches the registers, so the time cannot tear at a rollover.
    uint8_t raw[3];
    if (!bus_.readRegisters(kAddress, kRegSeconds, raw, sizeof(raw))) return hal::RtcStatus::Error;

    hal::TimeOfDay decoded;
    if (!fromBcd(raw[0], 59, decoded.seconds) || !fromBcd(raw[1], 59, decoded.minutes) ||
        !decodeHours(raw[2], decoded.hours)) {
        return hal::RtcStatus::Error;
    }
    time = decoded;
    return hal::RtcStatus::Ok;
}

bool Ds3231::write(const hal::TimeOfDay& time) {
    // Bit 6 of the hours register stays 0, which selects the 24-hour mode.
    const uint8_t raw[3] = {toBcd(time.seconds), toBcd(time.minutes), toBcd(time.hours)};
    if (!bus_.writeRegisters(kAddress, kRegSeconds, raw, sizeof(raw))) return false;

    uint8_t status;
    if (!bus_.readRegisters(kAddress, kRegStatus, &status, 1)) return false;
    status &= static_cast<uint8_t>(~kStatusOsf);
    return bus_.writeRegisters(kAddress, kRegStatus, &status, 1);
}

}  // namespace drivers

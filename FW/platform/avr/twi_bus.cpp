#include "twi_bus.hpp"

#include <avr/io.h>
#include <util/delay.h>
#include <util/twi.h>

#include "board.hpp"

namespace avr {
namespace {

// One byte takes about 90 us at 100 kHz.
constexpr uint8_t kTimeoutUs = 250;

bool waitDone() {
    for (uint8_t i = 0; i < kTimeoutUs; ++i) {
        if (TWCR & (1 << TWINT)) return true;
        _delay_us(1);
    }
    return false;
}

bool start() {
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    return waitDone() && (TW_STATUS == TW_START || TW_STATUS == TW_REP_START);
}

bool send(uint8_t value, uint8_t expectedStatus) {
    TWDR = value;
    TWCR = (1 << TWINT) | (1 << TWEN);
    return waitDone() && TW_STATUS == expectedStatus;
}

bool receive(uint8_t& value, bool acknowledge) {
    TWCR = (1 << TWINT) | (1 << TWEN) | (acknowledge ? (1 << TWEA) : 0);
    if (!waitDone() || TW_STATUS != (acknowledge ? TW_MR_DATA_ACK : TW_MR_DATA_NACK)) return false;
    value = TWDR;
    return true;
}

bool stop() {
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWSTO);
    for (uint8_t i = 0; i < kTimeoutUs; ++i) {
        if (!(TWCR & (1 << TWSTO))) return true;
        _delay_us(1);
    }
    return false;
}

bool select(uint8_t address, uint8_t reg) {
    return start() && send(static_cast<uint8_t>((address << 1) | TW_WRITE), TW_MT_SLA_ACK) &&
           send(reg, TW_MT_DATA_ACK);
}

}  // namespace

void TwiBus::init() { recover(); }

// A reset in the middle of a read (every upload does that) can leave the RTC
// holding SDA low. Clock the rest of the byte out of it, then set up the TWI.
void TwiBus::recover() {
    TWCR = 0;
    // Open drain by hand: PORT stays 0 and DDR pulls the line low or releases it.
    board::Sda::low();
    board::Scl::low();
    board::Sda::makeInput();
    board::Scl::makeInput();
    _delay_us(5);
    for (uint8_t i = 0; i < 9 && !board::Sda::read(); ++i) {
        board::Scl::makeOutput();
        _delay_us(5);
        board::Scl::makeInput();
        _delay_us(5);
    }

    TWSR = 0;  // prescaler 1
    TWBR = static_cast<uint8_t>((F_CPU / board::kI2cClockHz - 16) / 2);
    TWCR = (1 << TWEN);
}

bool TwiBus::finish(bool ok) {
    if (!stop()) ok = false;
    if (!ok) recover();
    return ok;
}

bool TwiBus::readRegisters(uint8_t address, uint8_t reg, uint8_t* data, uint8_t length) {
    bool ok = select(address, reg) && start() &&
              send(static_cast<uint8_t>((address << 1) | TW_READ), TW_MR_SLA_ACK);
    for (uint8_t i = 0; ok && i < length; ++i) ok = receive(data[i], i + 1 < length);
    return finish(ok);
}

bool TwiBus::writeRegisters(uint8_t address, uint8_t reg, const uint8_t* data, uint8_t length) {
    bool ok = select(address, reg);
    for (uint8_t i = 0; ok && i < length; ++i) ok = send(data[i], TW_MT_DATA_ACK);
    return finish(ok);
}

}  // namespace avr

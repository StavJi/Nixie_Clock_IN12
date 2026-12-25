#include "system_timer.hpp"

#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/atomic.h>

namespace {
volatile uint32_t tickCount = 0;
}

namespace avr {

void SystemTimer::init() {
    constexpr uint32_t kTicksPerMs = F_CPU / 64 / 1000;
    static_assert(kTicksPerMs <= 256 && kTicksPerMs * 64 * 1000 == F_CPU, "Timer0 cannot make 1 ms");

    TCCR0B = 0;
    TCCR0A = (1 << WGM01);  // CTC
    TCNT0 = 0;
    OCR0A = static_cast<uint8_t>(kTicksPerMs - 1);
    TIFR0 = (1 << OCF0A);
    TIMSK0 = (1 << OCIE0A);
    TCCR0B = (1 << CS01) | (1 << CS00);  // clk/64
}

uint32_t SystemTimer::millis() {
    uint32_t value;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { value = tickCount; }
    return value;
}

}  // namespace avr

ISR(TIMER0_COMPA_vect) { tickCount = tickCount + 1; }

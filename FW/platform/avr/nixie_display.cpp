#include "nixie_display.hpp"

#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/atomic.h>

#include "board.hpp"

namespace avr {
namespace {

constexpr uint16_t kTimerPrescaler = 128;
constexpr uint32_t ticks(uint32_t us) { return us * (F_CPU / 1000000UL) / kTimerPrescaler; }

static_assert(ticks(board::kSlotUs) <= 256, "kSlotUs does not fit the 8-bit timer");
static_assert(ticks(board::kBlankingUs) >= 1 && board::kBlankingUs < board::kSlotUs,
              "kBlankingUs is out of range");

// The 74141 keeps all outputs off for codes 10-15.
constexpr uint8_t kCodeOff = 15;

volatile uint8_t digitBuffer[hal::kDigitCount] = {hal::kBlank, hal::kBlank, hal::kBlank, hal::kBlank};

inline void writeCathodeCode(uint8_t code) {
    board::CathodeA::write(code & 1);
    board::CathodeB::write(code & 2);
    board::CathodeC::write(code & 4);
    board::CathodeD::write(code & 8);
}

inline void anodesOff() {
    board::Anode1::low();
    board::Anode2::low();
    board::Anode3::low();
    board::Anode4::low();
}

inline void anodeOn(uint8_t index) {
    switch (index) {
        case 0: board::Anode1::high(); break;
        case 1: board::Anode2::high(); break;
        case 2: board::Anode3::high(); break;
        case 3: board::Anode4::high(); break;
    }
}

}  // namespace

void NixieDisplay::init() {
    // Levels first, directions second: no tube may flash.
    anodesOff();
    writeCathodeCode(kCodeOff);
    board::Anode1::makeOutput();
    board::Anode2::makeOutput();
    board::Anode3::makeOutput();
    board::Anode4::makeOutput();
    board::CathodeA::makeOutput();
    board::CathodeB::makeOutput();
    board::CathodeC::makeOutput();
    board::CathodeD::makeOutput();

    TCCR2B = 0;
    TCCR2A = (1 << WGM21);  // CTC
    TCNT2 = 0;
    OCR2A = static_cast<uint8_t>(ticks(board::kSlotUs) - 1);
    OCR2B = static_cast<uint8_t>(ticks(board::kBlankingUs) - 1);
    TIFR2 = (1 << OCF2A) | (1 << OCF2B);
    TIMSK2 = (1 << OCIE2A) | (1 << OCIE2B);
    TCCR2B = (1 << CS22) | (1 << CS20);  // clk/128
}

void NixieDisplay::show(const hal::Digits& digits) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        for (uint8_t i = 0; i < hal::kDigitCount; ++i) digitBuffer[i] = digits.value[i];
    }
}

}  // namespace avr

// Start of a slot: everything off.
ISR(TIMER2_COMPA_vect) {
    avr::anodesOff();
    avr::writeCathodeCode(avr::kCodeOff);
}

// End of the blanking: light up the next tube.
ISR(TIMER2_COMPB_vect) {
    static uint8_t position = 0;

    const uint8_t digit = avr::digitBuffer[position];
    if (digit <= 9) {
        avr::writeCathodeCode(digit);
        avr::anodeOn(position);
    }
    position = static_cast<uint8_t>((position + 1) % hal::kDigitCount);
}

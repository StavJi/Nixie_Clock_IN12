#pragma once

#include <avr/io.h>
#include <stdint.h>

namespace avr {

#define NIXIE_DEFINE_PORT(letter)                                      \
    struct Port##letter {                                              \
        static volatile uint8_t& ddr() { return DDR##letter; }         \
        static volatile uint8_t& port() { return PORT##letter; }       \
        static volatile uint8_t& pin() { return PIN##letter; }         \
    }

NIXIE_DEFINE_PORT(B);
NIXIE_DEFINE_PORT(C);
NIXIE_DEFINE_PORT(D);

#undef NIXIE_DEFINE_PORT

// One pin, resolved at compile time. Each write is a single sbi/cbi
// instruction, so it is safe against interrupts using the same port.
template <class Port, uint8_t Bit>
struct Gpio {
    static void high() { Port::port() |= static_cast<uint8_t>(1 << Bit); }
    static void low() { Port::port() &= static_cast<uint8_t>(~(1 << Bit)); }
    static void write(bool level) { level ? high() : low(); }
    static bool read() { return Port::pin() & (1 << Bit); }
    static void makeOutput() { Port::ddr() |= static_cast<uint8_t>(1 << Bit); }
    static void makeInput() { Port::ddr() &= static_cast<uint8_t>(~(1 << Bit)); }
};

}  // namespace avr

#pragma once

#include "gpio.hpp"

// Wiring of the IN-12 clock: Arduino Pro Mini 5 V / 16 MHz, see Photo/schematic.svg.
namespace board {

// Inputs of the 74141 decoder
using CathodeA = avr::Gpio<avr::PortD, 4>;  // D4 -> 74141 pin 3
using CathodeB = avr::Gpio<avr::PortD, 3>;  // D3 -> 74141 pin 6
using CathodeC = avr::Gpio<avr::PortD, 2>;  // D2 -> 74141 pin 7
using CathodeD = avr::Gpio<avr::PortD, 5>;  // D5 -> 74141 pin 4

// Anode drivers, high = tube on. V1 is the leftmost tube seen from the front.
using Anode1 = avr::Gpio<avr::PortB, 2>;  // D10 -> V1, tens of hours
using Anode2 = avr::Gpio<avr::PortB, 3>;  // D11 -> V2, hours
using Anode3 = avr::Gpio<avr::PortB, 4>;  // D12 -> V3, tens of minutes
using Anode4 = avr::Gpio<avr::PortC, 2>;  // A2  -> V4, minutes

// Buttons to ground with external pull-ups R27 and R28, low = pressed
using ButtonIncrement = avr::Gpio<avr::PortC, 0>;  // A0, S1
using ButtonConfirm = avr::Gpio<avr::PortC, 1>;    // A1, S2

// I2C for the DS3231, given by the MCU
using Sda = avr::Gpio<avr::PortC, 4>;  // A4
using Scl = avr::Gpio<avr::PortC, 5>;  // A5
constexpr uint32_t kI2cClockHz = 100000;

// Multiplexing: 4 tubes x 2 ms = 125 Hz. At the start of each slot everything is
// off for kBlankingUs, so that the slow MPSA92 can close. Make it longer if a
// digit shines through into the neighbouring tube.
constexpr uint16_t kSlotUs = 2000;
constexpr uint16_t kBlankingUs = 200;

}  // namespace board

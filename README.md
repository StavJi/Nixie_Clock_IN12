# Nixie Clock with IN12 tubes
<p float="left">
  <img src="Photo/IMG_7396.jpeg" width="45%" alt="Nixie clock with IN12 tubes"/>
  <img src="Photo/IMG_7397.jpeg" width="45%" alt="Nixie clock with IN12 tubes"/>
</p>

## Schematic
[![Schematic](Photo/schematic.svg)](Photo/schematic.svg)

**Warning:** the circuit contains 170 V DC.

## Operation

| Action | Result |
|---|---|
| Hold S1 or S2 for 2.5 s | Time setting, the hours blink |
| S1 | Adds one hour / minute |
| S2 | Confirms the hours, then the minutes. The time is saved with zero seconds and blinks for 3 s |
| No button for 10 s | Leaves the setting without saving |

* Every full hour all tubes run through 0-9 (5 s) against cathode poisoning.
* When the RTC lost its time (first start, empty battery), the clock starts from 00:00.
* When all four digits blink permanently, the RTC does not answer.

## Firmware

The source code is in the [FW](FW) folder. It is C++17 for the Arduino Pro Mini (ATmega328P, 5 V / 16 MHz). It is built with CMake and
avr-gcc and uploaded through the original Arduino bootloader. The Arduino core and libraries are not used.

It starts from the firmware of the [Z574M clock](https://github.com/StavJi/Nixie_Clock_Z574M).

### Structure

```
FW/
  hal/            interfaces: display, buttons, RTC, I2C bus, time base
  app/            behaviour of the clock, uses only hal/, no AVR headers
  drivers/        DS3231, uses only the I2C interface
  platform/avr/   ATmega328P registers, pins (board.hpp) and main()
  tests/          unit tests of app/ and drivers/, run on the PC
```

* Pins, multiplexing and blanking time: `FW/platform/avr/board.hpp`
* Times of blinking, long press etc.: `FW/app/include/app/config.hpp`

A different board needs only a new folder in `FW/platform/`.

### Build

Run all commands in the `FW` folder.

Needed: CMake 3.21+, Ninja and avr-gcc 7 or newer. The compiler is searched for in `AVR_TOOLCHAIN_DIR`, in `PATH`
and in the Arduino IDE installation.

```
cmake --preset firmware
cmake --build --preset firmware
```

The result is `FW/build/firmware/nixie_clock.hex`.

#### Visual Studio Code

1. Open the `FW` folder (not the root of the repository) and install the recommended extensions
   (CMake Tools and C/C++).
2. Press `Ctrl+Shift+P`, run *CMake: Select Configure Preset* and pick *Firmware for Arduino Pro Mini*.
3. Build with `Ctrl+Shift+B`.
4. Upload with *Terminal > Run Task > Upload firmware*. It asks for the port and speed. Read the warning below first.

CMake and Ninja must be in `PATH`.

### Upload

**Disconnect the 12 V supply and unplug the power supply board from the pin header first**, then power the Pro Mini
from the USB-UART adapter (5 V). With the board left in place, 5 V can pass backwards through the AMS1117 to the 12 V
rail and the high-voltage converter may start. C6 also stays charged for a while after switching off.

Connect the adapter: DTR-DTR, TX-RXI, RX-TXO, VCC-VCC, GND-GND.

```
cmake --preset firmware -DNIXIE_PORT=COM5
cmake --build --preset flash
```

If the board does not answer, its bootloader may be Optiboot: add `-DNIXIE_BAUD=115200`. Without DTR, press the reset
button just as the upload starts.

Without CMake:

```
avrdude -c arduino -p m328p -P COM5 -b 57600 -D -U flash:w:build/firmware/nixie_clock.hex:i
```

Do not add a watchdog reset: the older Pro Mini bootloader does not switch the watchdog off and the board would hang
in a reset loop.

### Tests

They need a C++ compiler for the PC.

```
cmake --preset tests
cmake --build --preset tests
ctest --preset tests
```

## BOX
Box for the clock you can find on my [printables](https://www.printables.com/model/1975718-box-for-nixie-tubes-clock).
<br>The electronics consist of three perfboards connected via pin headers. The first handles the nixie tube multiplexing, the second holds the MCU, the RTC, and the cathode and anode nixie tubes switching, and the third contains the power supply and buttons.

## BOM
* IN12 Nixie tubes
* [Arduino pro mini](https://www.laskakit.cz/arduino-pro-mini--atmega328-5v-16mhz--klon/)
* [DS3231 AT24C32](https://www.laskakit.cz/arduino-rtc-hodiny-realneho-casu-ds3231-at24c32/)
* [LDO AMS1117 5V](https://www.laskakit.cz/modul-stabilizatoru-napeti-ams1117-5v/)
* [Perfboards](https://www.gme.cz/v/1508180/rademacher-up830ep-univerzalni-spoj-160x100mm)

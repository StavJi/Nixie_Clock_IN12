# Nixie Clock with IN12 tubes
<p float="left">
  <img src="Photo/IMG_7396.jpeg" width="45%" alt="Nixie clock with IN12 tubes"/>
  <img src="Photo/IMG_7397.jpeg" width="45%" alt="Nixie clock with IN12 tubes"/>
</p>

## Schematic
[![Schematic](Photo/schematic.png)](Photo/schematic.svg)

**Warning:** the circuit contains 170 V DC.

## Firmware
TBD

## BOX
Box for the clock you can find on my [printables](https://www.printables.com/model/1975718-box-for-nixie-tubes-clock).
<br>The electronics consist of three perfboards connected via pin headers. The first handles the nixie tube multiplexing, the second holds the MCU, the RTC, and the cathode and anode nixie tubes switching, and the third contains the power supply and buttons.

## BOM
* IN12 Nixie tubes
* [Arduino pro mini](https://www.laskakit.cz/arduino-pro-mini--atmega328-5v-16mhz--klon/)
* [DS3231 AT24C32](https://www.laskakit.cz/arduino-rtc-hodiny-realneho-casu-ds3231-at24c32/)
* [LDO AMS1117 5V](https://www.laskakit.cz/modul-stabilizatoru-napeti-ams1117-5v/)
* [Perfboards](https://www.gme.cz/v/1508180/rademacher-up830ep-univerzalni-spoj-160x100mm)

# Everything that touches ATmega328P registers, plus main() which wires it all together.
add_executable(nixie_clock
  main.cpp
  gpio_buttons.cpp
  nixie_display.cpp
  runtime.cpp
  system_timer.cpp
  twi_bus.cpp
)
set_target_properties(nixie_clock PROPERTIES SUFFIX ".elf")
target_link_libraries(nixie_clock PRIVATE nixie_app nixie_drivers)

# The Arduino bootloader of the Pro Mini takes the last 2 KB of flash. The link
# fails when the program would not fit under it.
target_link_options(nixie_clock PRIVATE
  -Wl,--defsym=__TEXT_REGION_LENGTH__=30720
  -Wl,-Map=$<TARGET_FILE_DIR:nixie_clock>/nixie_clock.map
)

set(NIXIE_HEX "${CMAKE_BINARY_DIR}/nixie_clock.hex")
add_custom_command(TARGET nixie_clock POST_BUILD
  COMMAND ${AVR_OBJCOPY} -O ihex -R .eeprom $<TARGET_FILE:nixie_clock> ${NIXIE_HEX}
  COMMAND ${AVR_SIZE} $<TARGET_FILE:nixie_clock>
  BYPRODUCTS ${NIXIE_HEX}
  VERBATIM
)

# --- Upload through the Arduino bootloader ----------------------------------
set(NIXIE_PORT "" CACHE STRING "Serial port of the USB-UART adapter, e.g. COM5 or /dev/ttyUSB0")
set(NIXIE_BAUD "57600" CACHE STRING "Bootloader speed: 57600 = stock Pro Mini, 115200 = Optiboot")

set(_arduino_avrdude)
foreach(_root "$ENV{LOCALAPPDATA}/Arduino15" "$ENV{HOME}/.arduino15" "$ENV{HOME}/Library/Arduino15")
  file(TO_CMAKE_PATH "${_root}" _root)
  file(GLOB _found "${_root}/packages/arduino/tools/avrdude/*/bin")
  list(APPEND _arduino_avrdude ${_found})
endforeach()
find_program(AVRDUDE avrdude PATHS ${_arduino_avrdude})

if(AVRDUDE AND NIXIE_PORT)
  get_filename_component(_avrdude_root "${AVRDUDE}" DIRECTORY)
  get_filename_component(_avrdude_root "${_avrdude_root}" DIRECTORY)
  set(_avrdude_conf)
  if(EXISTS "${_avrdude_root}/etc/avrdude.conf")
    set(_avrdude_conf -C "${_avrdude_root}/etc/avrdude.conf")
  endif()
  # -D: the bootloader cannot erase the whole chip, it erases page by page.
  # The path is relative because avrdude would take the colon in C:/... for a separator.
  add_custom_target(flash
    COMMAND ${AVRDUDE} ${_avrdude_conf} -c arduino -p m328p -P ${NIXIE_PORT} -b ${NIXIE_BAUD} -D
            -U flash:w:nixie_clock.hex:i
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    DEPENDS nixie_clock
    USES_TERMINAL
    VERBATIM
  )
else()
  add_custom_target(flash
    COMMAND ${CMAKE_COMMAND} -E echo
            "Cannot upload: avrdude was not found or NIXIE_PORT is not set. Example: cmake --preset firmware -DNIXIE_PORT=COM5"
    COMMAND ${CMAKE_COMMAND} -E false
    VERBATIM
  )
endif()

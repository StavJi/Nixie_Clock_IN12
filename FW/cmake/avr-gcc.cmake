# Toolchain file for avr-gcc.
#
# avr-g++ is looked up in this order:
#   1. AVR_TOOLCHAIN_DIR (-D option or environment variable; the folder with bin/ in it)
#   2. PATH
#   3. the compiler bundled with the Arduino IDE

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR avr)

if(NOT AVR_TOOLCHAIN_DIR AND DEFINED ENV{AVR_TOOLCHAIN_DIR})
  set(AVR_TOOLCHAIN_DIR "$ENV{AVR_TOOLCHAIN_DIR}")
endif()
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES AVR_TOOLCHAIN_DIR)

set(_arduino_tools)
foreach(_root "$ENV{LOCALAPPDATA}/Arduino15" "$ENV{HOME}/.arduino15" "$ENV{HOME}/Library/Arduino15")
  file(TO_CMAKE_PATH "${_root}" _root)
  file(GLOB _found "${_root}/packages/arduino/tools/avr-gcc/*/bin")
  list(APPEND _arduino_tools ${_found})
endforeach()

if(AVR_TOOLCHAIN_DIR)
  find_program(AVR_CXX avr-g++ PATHS "${AVR_TOOLCHAIN_DIR}/bin" NO_DEFAULT_PATH REQUIRED)
else()
  find_program(AVR_CXX avr-g++ PATHS ${_arduino_tools} REQUIRED)
endif()
get_filename_component(_bin "${AVR_CXX}" DIRECTORY)
find_program(AVR_OBJCOPY avr-objcopy HINTS "${_bin}" REQUIRED)
find_program(AVR_SIZE avr-size HINTS "${_bin}" REQUIRED)

set(CMAKE_CXX_COMPILER "${AVR_CXX}")
# There is no board support at this point, so CMake must not try to link a program.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(CMAKE_CXX_FLAGS_INIT
    "-mmcu=atmega328p -DF_CPU=16000000UL -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-threadsafe-statics")
set(CMAKE_EXE_LINKER_FLAGS_INIT "-mmcu=atmega328p -Wl,--gc-sections")

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)

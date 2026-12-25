cmake_minimum_required(VERSION 3.21)
project(nixie_clock_in12 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -Wshadow)

# Hardware-independent part, builds for the AVR and for the PC alike.
add_subdirectory(hal)
add_subdirectory(drivers)
add_subdirectory(app)

if(CMAKE_SYSTEM_PROCESSOR STREQUAL "avr")
  add_subdirectory(platform/avr)
else()
  enable_testing()
  add_subdirectory(tests)
endif()

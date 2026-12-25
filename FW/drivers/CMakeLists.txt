# Drivers of external chips. They know the chip, not the MCU.
add_library(nixie_drivers STATIC src/ds3231.cpp)
target_include_directories(nixie_drivers PUBLIC include)
target_link_libraries(nixie_drivers PUBLIC nixie_hal)

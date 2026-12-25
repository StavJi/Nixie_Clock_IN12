# The application. It sees only the interfaces from hal/ and must not include any AVR header.
add_library(nixie_app STATIC src/button.cpp src/clock_app.cpp)
target_include_directories(nixie_app PUBLIC include)
target_link_libraries(nixie_app PUBLIC nixie_hal)

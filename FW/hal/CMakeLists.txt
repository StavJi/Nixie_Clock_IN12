# Interfaces only: the contract between the application and the hardware.
add_library(nixie_hal INTERFACE)
target_include_directories(nixie_hal INTERFACE include)

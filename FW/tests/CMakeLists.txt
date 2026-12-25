add_executable(nixie_tests test_main.cpp test_clock_app.cpp test_ds3231.cpp)
target_link_libraries(nixie_tests PRIVATE nixie_app nixie_drivers)
add_test(NAME nixie_tests COMMAND nixie_tests)

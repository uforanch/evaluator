include(Catch)
add_executable(my_tests test.cpp)
target_link_libraries(my_tests PRIVATE Catch2::Catch2WithMain)

catch_discover_tests(my_tests)

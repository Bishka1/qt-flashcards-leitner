project(tests LANGUAGES CXX)
enable_testing()

find_package(Qt6 REQUIRED COMPONENTS Test)

add_executable(core_tests
    test_leitner.cpp
)

target_include_directories(core_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/core)
target_link_libraries(core_tests PRIVATE Qt6::Test project_lib)

add_test(NAME core_tests COMMAND core_tests)

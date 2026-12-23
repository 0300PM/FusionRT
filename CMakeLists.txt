cmake_minimum_required(VERSION 3.20)
project(modern_stm32 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(MODERN_STM32_BUILD_TESTS "Build host unit tests" ON)
option(MODERN_STM32_BUILD_EXAMPLES "Build firmware examples" OFF)

add_library(modern_stm32 INTERFACE)
target_include_directories(modern_stm32 INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_sources(modern_stm32 INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/time.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/log.cpp
)

if(MODERN_STM32_BUILD_TESTS)
    include(FetchContent)

    FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG        v1.14.0
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()

    add_executable(modern_stm32_tests
            tests/host/test_core.cpp
    )

    target_compile_definitions(modern_stm32_tests PRIVATE MODERN_STM32_HOST)
    target_link_libraries(modern_stm32_tests PRIVATE
            modern_stm32
            GTest::gtest
            GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(modern_stm32_tests)
endif()

if(MODERN_STM32_BUILD_EXAMPLES)
    add_executable(blinky examples/blinky/main.cpp)
    target_link_libraries(blinky PRIVATE modern_stm32)

    add_executable(uart_echo examples/uart_echo/main.cpp)
    target_link_libraries(uart_echo PRIVATE modern_stm32)

    add_executable(spi_sensor examples/spi_sensor/main.cpp)
    target_link_libraries(spi_sensor PRIVATE modern_stm32)

    add_executable(i2c_sensor examples/i2c_sensor/main.cpp)
    target_link_libraries(i2c_sensor PRIVATE modern_stm32)
endif()

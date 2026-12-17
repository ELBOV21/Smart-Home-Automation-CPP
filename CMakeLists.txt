cmake_minimum_required(VERSION 3.16)
project(SmartHomeAutomation VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Core library containing all smart home components and design patterns
add_library(smart_home_lib STATIC
    src/core/DeviceGroup.cpp
    src/core/SmartHomeHub.cpp
    src/devices/LightStates.cpp
    src/devices/Light.cpp
    src/devices/Thermostat.cpp
    src/devices/SecurityCamera.cpp
    src/devices/DoorLock.cpp
    src/devices/MotionSensor.cpp
    src/patterns/Observer.cpp
    src/patterns/LegacyAdapter.cpp
    src/patterns/DeviceFactory.cpp
    src/patterns/Command.cpp
    src/patterns/AutomationStrategy.cpp
    src/facade/SmartHomeFacade.cpp
)

target_include_directories(smart_home_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(smart_home_lib PRIVATE /W4)
else()
    target_compile_options(smart_home_lib PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Main interactive & demo executable
add_executable(smart_home src/main.cpp)
target_link_libraries(smart_home PRIVATE smart_home_lib)

# Automated scenario test suite
enable_testing()
add_executable(test_scenarios tests/test_scenarios.cpp)
target_link_libraries(test_scenarios PRIVATE smart_home_lib)
add_test(NAME SmartHomeScenarios COMMAND test_scenarios)

cmake_minimum_required(VERSION 3.16)
project(hand_bridge_min LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

find_package(unitree_sdk2 REQUIRED)

add_library(hand_bridge_core
  src/brainco_bridge.cpp
  src/gesture_library.cpp
  src/gesture_sequence.cpp
  src/intent_logger.cpp
  src/raw_terminal.cpp
)

target_include_directories(hand_bridge_core
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(hand_bridge_core
  PUBLIC
    unitree_sdk2
)

add_executable(hand_bridge_cli src/hand_bridge_cli.cpp)
target_link_libraries(hand_bridge_cli PRIVATE hand_bridge_core)

add_executable(hand_bridge_keyboard src/hand_bridge_keyboard.cpp)
target_link_libraries(hand_bridge_keyboard PRIVATE hand_bridge_core)

add_executable(hand_bridge_state_probe src/hand_bridge_state_probe.cpp)
target_link_libraries(hand_bridge_state_probe PRIVATE hand_bridge_core)

add_executable(hand_bridge_stdin src/hand_bridge_stdin.cpp)
target_link_libraries(hand_bridge_stdin PRIVATE hand_bridge_core)

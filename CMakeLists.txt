cmake_minimum_required(VERSION 3.25)
project(JumpHold VERSION 1.1.4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(GEODE_DISABLE_PRECOMPILED_HEADERS ON)
add_subdirectory("$ENV{GEODE_SDK}" geode-sdk)

add_library(${PROJECT_NAME} SHARED src/main.cpp)
setup_geode_mod(${PROJECT_NAME} DONT_INSTALL)

include(CTest)
if(BUILD_TESTING)
    add_executable(HoldStateTest tests/HoldStateTest.cpp)
    add_test(NAME HoldStateTest COMMAND HoldStateTest)
    add_executable(JumpRouterTest tests/JumpRouterTest.cpp)
    add_test(NAME JumpRouterTest COMMAND JumpRouterTest)
endif()

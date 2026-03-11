cmake_minimum_required(VERSION 3.16)
project(Swirl VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/extern/atlas)

add_library(swirl INTERFACE)
add_library(Swirl::swirl ALIAS swirl)

target_include_directories(swirl INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/extern>
)

target_link_libraries(swirl
    INTERFACE
    Atlas::atlas
)

add_executable(swirl_main main.cpp)
target_link_libraries(swirl_main PRIVATE swirl)

enable_testing()

option(SWIRL_BUILD_TESTS "Build unit tests for swirl" ON)

if(SWIRL_BUILD_TESTS)
    add_subdirectory(test)
endif()
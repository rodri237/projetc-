cmake_minimum_required(VERSION 3.10)
project(tp_code)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL3 REQUIRED sdl3)

include_directories(
    ${SDL3_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/Core
    ${CMAKE_SOURCE_DIR}/Demos
    ${CMAKE_SOURCE_DIR}/Graphics
    ${CMAKE_SOURCE_DIR}/Math
)

file(GLOB SOURCES
    main.cpp
    Core/*.cpp
    Demos/*.cpp
)

add_executable(tp_code ${SOURCES})

target_link_libraries(tp_code ${SDL3_LIBRARIES})
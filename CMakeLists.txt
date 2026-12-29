cmake_minimum_required(VERSION 3.16)

project(cpp_pacman VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Curses REQUIRED)
find_package(Threads REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(pacman
    ${SOURCES}
    main.cpp
)

target_include_directories(pacman PRIVATE
    include
    ${CURSES_INCLUDE_DIRS}
)

target_link_libraries(pacman PRIVATE
    ${CURSES_LIBRARIES}
    Threads::Threads
)

target_compile_options(pacman PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

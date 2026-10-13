cmake_minimum_required(VERSION 3.20)

# Rozwiązanie błędu zgodności z nowymi wersjami CMake
set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "" FORCE)

project(WaterCards CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG master
)
FetchContent_MakeAvailable(raylib)

# Tworzymy plik wykonywalny o nazwie WaterCards
add_executable(WaterCards src/main.cpp
        src/cell.h
        src/board.cpp
        src/board.h)
target_link_libraries(WaterCards PRIVATE raylib)
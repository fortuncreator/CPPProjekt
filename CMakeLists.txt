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
add_executable(WaterCards src/Main.cpp
        src/Cell.h
        src/Board.cpp
        src/Board.h
        src/Ship.cpp
        src/Ship.h
        src/EnemyAI.cpp
        src/EnemyAI.h
        src/Game.cpp
        src/Game.h)
target_link_libraries(WaterCards PRIVATE raylib)

# Automatyczne kopiowanie folderu z grafikami do katalogu roboczego programu
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# Kopiuje folder assets przy KAŻDYM uruchomieniu, nawet gdy kod C++ się nie zmienił
add_custom_target(copy_assets ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        ${CMAKE_CURRENT_BINARY_DIR}/assets
)
add_dependencies(WaterCards copy_assets)
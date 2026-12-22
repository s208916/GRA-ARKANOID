cmake_minimum_required(VERSION 3.28)
project(Arkanoid_Stone LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(sfml-app
    main.cpp
    Paletka.cpp
    Pilka.cpp
    Stone.cpp
    Game.cpp
    GameState.cpp
)

target_link_libraries(sfml-app PRIVATE SFML::Graphics)
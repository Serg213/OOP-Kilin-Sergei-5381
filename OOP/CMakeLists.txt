cmake_minimum_required(VERSION 3.10)
project(robot_game)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}")

file(GLOB_RECURSE SOURCES *.cpp)
list(FILTER SOURCES EXCLUDE REGEX "build/")

include_directories(
    .
    Abilities
    Core
    Game
    Generators
    Input-Output
    Statuses
    build/_deps/nlohmann_json-src/include
)

add_executable(main ${SOURCES})
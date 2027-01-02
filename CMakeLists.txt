cmake_minimum_required(VERSION 3.20)
project(battleship LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(asio REQUIRED)
find_package(Catch2 REQUIRED)

add_library(game
    src/game/field/field.cpp
    src/game/ships/ship.cpp
    src/game/player/player.cpp
    src/game/match/match.cpp
)
target_include_directories(game PUBLIC src)

add_executable(server
    src/server/main.cpp
    src/server/server.cpp
)
target_include_directories(server PRIVATE src)
target_link_libraries(server PRIVATE asio::asio)
target_compile_definitions(server PRIVATE ASIO_STANDALONE)

add_executable(client
    src/client/main.cpp
    src/client/client.cpp
    src/client/placement/cursor.cpp
    src/client/placement/fleet.cpp
    src/client/placement/engine.cpp
    src/client/views/game/game_view.cpp
    src/client/views/placement/placement_view.cpp
    src/client/views/field/field_view.cpp
    src/client/terminal/terminal.cpp
)
target_include_directories(client PRIVATE src src/client)
target_link_libraries(client PRIVATE game)

enable_testing()

add_executable(tests
    tests/field_test.cpp
    tests/ship_test.cpp
    tests/player_test.cpp
    tests/match_test.cpp
    tests/field_view_test.cpp
    src/client/views/field/field_view.cpp
    src/client/placement/cursor.cpp
    src/client/placement/fleet.cpp
    src/client/placement/engine.cpp
    src/client/views/placement/placement_view.cpp
    src/client/views/game/game_view.cpp
)
target_include_directories(tests PRIVATE src/client)
target_link_libraries(tests PRIVATE game Catch2::Catch2WithMain)

include(Catch)
catch_discover_tests(tests)

cmake_minimum_required(VERSION 3.16)
project(Puzzle8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Busca raylib instalada; si no la encuentra, la descarga y compila automáticamente.
find_package(raylib 5.0 QUIET)
if(NOT raylib_FOUND)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(raylib URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz)
    FetchContent_MakeAvailable(raylib)
endif()

# El juego: todos los .cpp de src/
file(GLOB FUENTES src/*.cpp)
add_executable(puzzle8 ${FUENTES})
target_link_libraries(puzzle8 PRIVATE raylib)

# Pruebas de consola del núcleo lógico (no necesitan gráficos):
#   cmake --build build --target prueba_nucleo
add_executable(prueba_nucleo EXCLUDE_FROM_ALL tests/prueba_nucleo.cpp src/Tablero.cpp src/AEstrella.cpp src/Puntuaciones.cpp)

# Visual Studio: interpretar el código fuente como UTF-8 (acentos y ñ).
if(MSVC)
    target_compile_options(puzzle8 PRIVATE /utf-8)
    target_compile_definitions(puzzle8 PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_compile_options(prueba_nucleo PRIVATE /utf-8)
endif()

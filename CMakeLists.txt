cmake_minimum_required(VERSION 3.10)

project(Proyecto8Puzzle)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Directorio de encabezados
include_directories(include)

# Archivos del proyecto
add_executable(8Puzzle
    main.cpp
    src/tablero.cpp
    src/monticulo.cpp
    src/buscador.cpp
    src/entrada.cpp
    src/nivel.cpp
    src/puntajes.cpp
    src/juego.cpp
)

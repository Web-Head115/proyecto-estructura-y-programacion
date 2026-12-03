cmake_minimum_required(VERSION 3.10)

project(Proyecto8Puzzle)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Directorio de encabezados
include_directories(include)

# Archivos del proyecto (version de consola)
add_executable(8Puzzle
    main.cpp
    src/tablero.cpp
    src/monticulo.cpp
    src/buscador.cpp
    src/entrada.cpp
    src/nivel.cpp
    src/puntajes.cpp
    src/juego.cpp
    src/vista_consola.cpp
)

# Graficos y sonido con SFML (opcional)
# Si CMake no encuentra SFML, se compila solo la version de consola.
# En Windows se le indica donde esta con: -DSFML_DIR=C:/SFML-2.6.1/lib/cmake/SFML
find_package(SFML 2.5 COMPONENTS graphics window system audio QUIET)

if(SFML_FOUND)
    message(STATUS "SFML encontrada: se compila con ventana grafica")
    target_sources(8Puzzle PRIVATE src/vista_grafica.cpp)
    target_compile_definitions(8Puzzle PRIVATE USAR_SFML)
    target_link_libraries(8Puzzle sfml-graphics sfml-window sfml-system sfml-audio)

    # Copiar las DLL de SFML junto al ejecutable (Windows)
    if(WIN32)
        file(GLOB SFML_DLLS "${SFML_DIR}/../../../bin/*.dll")
        foreach(dll ${SFML_DLLS})
            add_custom_command(TARGET 8Puzzle POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different ${dll} $<TARGET_FILE_DIR:8Puzzle>)
        endforeach()
    endif()
else()
    message(STATUS "SFML no encontrada: se compila solo la version de consola")
endif()

# Copiar los sonidos junto al ejecutable
add_custom_command(TARGET 8Puzzle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:8Puzzle>/assets)

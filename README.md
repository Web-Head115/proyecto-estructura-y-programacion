# Proyecto Final - 8-Puzzle

Materia: Estructuras de Datos II (UAA)
Integrantes: Fabian Trejo García, Edgar Josué Romero García, Rafael Reyna Gutiérrez

## Descripcion
Juego del 8-puzzle en C++ con un modo manual y un modo inteligente.
Las sugerencias y soluciones se calculan con el algoritmo A* usando la
distancia Manhattan como heuristica.

El alcance de los niveles esta en `docs/alcance_niveles.md`.

## Estructuras de datos propias
- Monticulo minimo (cola de prioridad) para A*: `include/monticulo.h`
- Pila con nodos enlazados para la ruta de la solucion: `include/pila.h`

## Requisitos
- Compilador con soporte para C++11 (g++ / MinGW)
- CMake 3.10 o superior

## Como compilar y ejecutar
```
mkdir build
cd build
cmake ..
cmake --build .
```
El ejecutable se llama `8Puzzle` (`8Puzzle.exe` en Windows).

## Estado del proyecto
- [x] Tablero y movimientos
- [x] A* con distancia Manhattan
- [ ] Menus y modos de juego
- [ ] Puntajes
- [ ] Graficos

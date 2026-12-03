# Proyecto Final - 8-Puzzle

Materia: Estructuras de Datos II (UAA)
Integrantes: (escribe aqui los nombres)

## Descripcion
Juego del 8-puzzle en C++ con un modo manual y un modo inteligente.
Las sugerencias y soluciones se calculan con el algoritmo A* usando la
distancia Manhattan como heuristica.

El alcance de los niveles esta en `docs/alcance_niveles.md`.

## Estructuras de datos propias
- Monticulo minimo (cola de prioridad) para A*: `include/monticulo.h`
- Pila con nodos enlazados para la ruta de la solucion: `include/pila.h`

## Clases principales
- `Tablero`: estado del juego, movimientos y heuristica.
- `Nivel` (clase base abstracta), `Nivel1` y `Nivel2`: reglas y puntos de cada nivel.
- `Buscador`: algoritmo A*. `Nodo`, `Monticulo` y `Pila`: apoyo para A*.
- `RegistroPuntajes`: archivo de puntajes (`puntajes.txt`) con arreglo dinamico propio.
- `Entrada`: lectura validada del teclado. `Juego`: modo manual e inteligente.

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
- [x] Menus, modo manual y modo inteligente (por consola)
- [x] Dos niveles (herencia y polimorfismo) y puntajes en archivo
- [ ] Graficos

# Proyecto Final - 8-Puzzle

Materia: Estructuras de Datos II y Programación II(UAA)
Integrantes: Rafael Reyna Gutiérrez, Fabian Trejo García, Edgar Josué Romero García

## Descripcion
Juego del 8-puzzle en C++ con un modo manual y un modo inteligente.
Las sugerencias y soluciones se calculan con el algoritmo A* usando la
distancia Manhattan como heuristica. Se puede jugar en una ventana grafica
(SFML, con clic sobre las fichas y sonido) o en consola.

El alcance de los niveles esta en `docs/alcance_niveles.md`.

## Modos de juego
- **Manual:** el jugador mueve las fichas (clic en la ventana o numero de ficha
  en consola), puede pedir sugerencias y crear un juego nuevo. Tiene 2 niveles.
- **Inteligente:** se elige la meta y el inicio, y el programa muestra la
  solucion de A* paso a paso.
- **Puntajes:** se guardan en `puntajes.txt` (alias, puntos, fecha) y se acumulan
  por jugador. El menu principal tiene un reporte de mayor a menor puntuacion.

## Clases principales
- `Tablero`: estado del juego, movimientos y heuristica.
- `Nivel` (clase base abstracta), `Nivel1` y `Nivel2`: reglas y puntos de cada nivel.
- `Vista` (clase base abstracta), `VistaConsola` y `VistaGrafica`: la interfaz.
- `Buscador`: algoritmo A*. `Nodo`, `Monticulo` y `Pila`: apoyo para A*.
- `RegistroPuntajes`: archivo de puntajes con arreglo dinamico propio.
- `Entrada`: lectura validada del teclado. `Juego`: modo manual e inteligente.

## Estructuras de datos propias
- Monticulo minimo (cola de prioridad) para A*: `include/monticulo.h`
- Pila con nodos enlazados para la ruta de la solucion: `include/pila.h`
- Arreglos dinamicos en `Monticulo`, `Buscador` y `RegistroPuntajes`

## Requisitos
- Compilador con soporte para C++11 (g++ / MinGW)
- CMake 3.10 o superior
- SFML 2.6.x (opcional, para la ventana grafica y el sonido). Debe ser la version que
  coincida con tu compilador MinGW. Sin SFML el juego funciona en consola.

## Como compilar y ejecutar
```
mkdir build
cd build
cmake .. -G "MinGW Makefiles" -DSFML_DIR="C:/SFML-2.6.1/lib/cmake/SFML"
cmake --build .
.\8Puzzle.exe
```
Si no tienes SFML, omite `-DSFML_DIR=...` y se compila la version de consola.
Los sonidos de la carpeta `assets/` se copian solos junto al ejecutable.
En la ventana, la tecla M activa o pausa la musica.

## Estado del proyecto
- [x] Tablero y movimientos
- [x] A* con distancia Manhattan
- [x] Menus, modo manual y modo inteligente
- [x] Dos niveles (herencia y polimorfismo) y puntajes en archivo
- [x] Graficos con clic y sonido (SFML)

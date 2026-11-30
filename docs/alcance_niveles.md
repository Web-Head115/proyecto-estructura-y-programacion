# Alcance de los niveles del juego 8-Puzzle

## Nivel 1: Basico

- Tablero de 3x3.
- Configuracion inicial aleatoria y resoluble.
- Meta predeterminada:
  
  1 2 3
  4 5 6
  7 8 0

- El jugador puede mover fichas adyacentes al espacio vacio.
- Se registra el numero de movimientos.
- Se permite solicitar una sugerencia de movimiento.

## Nivel 2: Avanzado

- Tablero de 3x3.
- Configuracion inicial aleatoria y resoluble.
- El jugador puede establecer una meta personalizada.
- Se incrementa la dificultad mediante configuraciones iniciales
  que requieren mas movimientos para alcanzar la meta.
- Se permite solicitar sugerencias mediante A*.
- Se registra el numero de movimientos y la puntuacion.

## Reglas generales

- Una ficha solamente puede desplazarse hacia el espacio vacio.
- No se permite mover fichas fuera de los limites.
- No se permite intercambiar fichas que no sean adyacentes.
- El juego termina cuando el tablero coincide con la meta.

## Nota

La diferenciacion definitiva de los niveles queda sujeta
a la autorizacion del profesor.
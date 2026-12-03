#ifndef JUEGO_H
#define JUEGO_H

#include <string>
#include "tablero.h"
#include "nivel.h"
#include "buscador.h"
#include "puntajes.h"

/**
 * Controla las partidas: el modo manual (el jugador mueve las fichas)
 * y el modo inteligente (el programa resuelve con A* y se ve paso a paso).
 */
class Juego {
private:
    Buscador buscador;

    // Una partida completa de un nivel. Regresa true si el jugador quiere otra.
    bool jugarPartida(Nivel* nivel, const std::string& alias, RegistroPuntajes& puntajes);

    // Cuenta los movimientos de la mejor solucion (para calcular los puntos)
    int calcularMovimientosOptimos(const Tablero& inicio, const Tablero& meta);

    // Sugiere la ficha a mover usando A* con profundidad limitada
    bool sugerirMovimiento(const Tablero& tablero, const Tablero& meta);

public:
    Juego() {}

    void jugarManual(RegistroPuntajes& puntajes);
    void jugarInteligente();
};

#endif

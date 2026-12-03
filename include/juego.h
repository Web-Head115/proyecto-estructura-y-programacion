#ifndef JUEGO_H
#define JUEGO_H

#include <string>
#include "tablero.h"
#include "nivel.h"
#include "buscador.h"
#include "puntajes.h"
#include "vista.h"

/**
 * Controla las partidas: el modo manual (el jugador mueve las fichas)
 * y el modo inteligente (el programa resuelve con A* y se ve paso a paso).
 * Para mostrar todo usa un objeto Vista (consola o ventana grafica).
 */
class Juego {
private:
    Buscador buscador;

    // Una partida completa de un nivel. Regresa true si el jugador quiere otra.
    bool jugarPartida(Nivel* nivel, const std::string& alias, RegistroPuntajes& puntajes, Vista& vista);

    // Cuenta los movimientos de la mejor solucion (para calcular los puntos)
    int calcularMovimientosOptimos(const Tablero& inicio, const Tablero& meta);

    // Busca con A* (profundidad limitada) la ficha que conviene mover.
    // Regresa 0 si no hay sugerencia.
    int buscarSugerencia(const Tablero& tablero, const Tablero& meta);

public:
    Juego() {}

    void jugarManual(RegistroPuntajes& puntajes, Vista& vista);
    void jugarInteligente(Vista& vista);
};

#endif

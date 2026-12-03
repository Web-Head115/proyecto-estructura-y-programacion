#ifndef VISTA_H
#define VISTA_H

#include <string>
#include "tablero.h"

/** Acciones que puede pedir el jugador durante una partida manual. */
enum TipoAccion {
    ACCION_NINGUNA,
    ACCION_MOVER,      // quiere mover la ficha de (fila, columna)
    ACCION_SUGERIR,
    ACCION_NUEVO,
    ACCION_SALIR
};

struct Accion {
    TipoAccion tipo;
    int fila;
    int columna;
};

/** Sonidos del juego. */
enum Sonido {
    SONIDO_MOVER,
    SONIDO_ERROR,
    SONIDO_GANAR,
    SONIDO_SUGERENCIA
};

/**
 * Clase base abstracta de la interfaz con el usuario.
 * La clase Juego solo conoce esta interfaz, asi que funciona igual con
 * VistaConsola o con VistaGrafica (polimorfismo).
 */
class Vista {
public:
    virtual ~Vista() {}

    virtual void iniciar() = 0;     // se llama al empezar una partida (abre la ventana)
    virtual void terminar() = 0;    // se llama al acabar la partida (cierra la ventana)

    // Modo manual
    virtual void mostrarPartida(const Tablero& tablero, const Tablero& meta, int movimientos,
                                int sugerencias, int fichaResaltada, const std::string& mensaje) = 0;
    virtual Accion pedirAccion() = 0;

    // Modo inteligente: numero 0 es el tablero inicial
    virtual void mostrarPaso(const Tablero& tablero, const Tablero& meta, int numero,
                             int total, const std::string& mensaje) = 0;
    virtual bool esperarSiguientePaso() = 0;   // false si el usuario quiere salir

    // Pantalla final de una partida
    virtual void mostrarResultado(const Tablero& tablero, const Tablero& meta,
                                  const std::string& texto) = 0;

    virtual void reproducir(Sonido sonido) = 0;
};

#endif

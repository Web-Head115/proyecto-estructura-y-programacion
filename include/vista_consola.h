#ifndef VISTA_CONSOLA_H
#define VISTA_CONSOLA_H

#include "vista.h"

/**
 * Interfaz en modo texto (consola). Hereda de Vista.
 */
class VistaConsola : public Vista {
private:
    Tablero tablero;   // ultimo tablero mostrado
    Tablero meta;      // ultima meta mostrada

public:
    void iniciar();
    void terminar();

    void mostrarPartida(const Tablero& tablero, const Tablero& meta, int movimientos,
                        int sugerencias, int fichaResaltada, const std::string& mensaje);
    Accion pedirAccion();

    void mostrarPaso(const Tablero& tablero, const Tablero& meta, int numero,
                     int total, const std::string& mensaje);
    bool esperarSiguientePaso();

    void mostrarResultado(const Tablero& tablero, const Tablero& meta, const std::string& texto);
    void reproducir(Sonido sonido);
};

#endif

#ifndef VISTA_GRAFICA_H
#define VISTA_GRAFICA_H

#include "vista.h"

// Datos de SFML (ventana, fuente, sonidos). Se definen en vista_grafica.cpp
// para que este encabezado no dependa de SFML.
struct DatosVentana;

/**
 * Interfaz grafica con SFML. Hereda de Vista.
 * Dibuja el tablero en una ventana, se juega haciendo clic en las fichas,
 * y reproduce sonidos y musica (tecla M para activar o pausar la musica).
 */
class VistaGrafica : public Vista {
private:
    DatosVentana* datos;

    VistaGrafica(const VistaGrafica&);              // no se permite copiar
    VistaGrafica& operator=(const VistaGrafica&);

public:
    VistaGrafica();
    ~VistaGrafica();

    // Dado un clic en (x, y) dice cual casilla del tablero se toco.
    // Regresa false si el clic cayo fuera de las fichas.
    static bool obtenerCasillaDeClic(int x, int y, int& fila, int& columna);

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

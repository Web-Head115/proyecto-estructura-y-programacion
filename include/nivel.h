#ifndef NIVEL_H
#define NIVEL_H

#include <string>
#include "tablero.h"

/**
 * Clase base (abstracta) de los niveles del juego.
 * Cada nivel decide como se prepara el tablero y como se calculan los puntos.
 * Los hijos redefinen los metodos virtuales (polimorfismo).
 */
class Nivel {
protected:
    // Formula de puntos compartida por los niveles: se parte de una base y se
    // restan puntos por movimientos de mas y por sugerencias usadas (minimo 10).
    int calcularConBase(int base, int movimientos, int movimientosOptimos, int sugerencias) const;

public:
    virtual ~Nivel() {}

    virtual std::string obtenerNombre() const = 0;
    virtual std::string obtenerDescripcion() const = 0;

    // Deja listos el tablero de inicio y la meta de la partida
    virtual void prepararJuego(Tablero& inicio, Tablero& meta) = 0;

    virtual int calcularPuntos(int movimientos, int movimientosOptimos, int sugerencias) const = 0;
};

/**
 * Nivel 1 (basico): meta fija 1 2 3 / 4 5 6 / 7 8 _ y tablero poco revuelto.
 */
class Nivel1 : public Nivel {
public:
    std::string obtenerNombre() const;
    std::string obtenerDescripcion() const;
    void prepararJuego(Tablero& inicio, Tablero& meta);
    int calcularPuntos(int movimientos, int movimientosOptimos, int sugerencias) const;
};

/**
 * Nivel 2 (avanzado): el jugador puede escribir su propia meta y el tablero
 * inicial queda mas lejos de ella.
 */
class Nivel2 : public Nivel {
public:
    std::string obtenerNombre() const;
    std::string obtenerDescripcion() const;
    void prepararJuego(Tablero& inicio, Tablero& meta);
    int calcularPuntos(int movimientos, int movimientosOptimos, int sugerencias) const;
};

#endif

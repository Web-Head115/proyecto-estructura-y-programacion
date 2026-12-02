#ifndef NODO_H
#define NODO_H

#include "tablero.h"

/**
 * Nodo del arbol de busqueda de A*.
 * Guarda un estado del tablero, su costo g, su heuristica h y el nodo padre.
 */
class Nodo {
private:
    Tablero estado;
    int g;          // movimientos hechos desde el inicio
    int h;          // distancia Manhattan a la meta
    Nodo* padre;

public:
    Nodo(const Tablero& estado, int g, int h, Nodo* padre)
        : estado(estado), g(g), h(h), padre(padre) {}

    const Tablero& obtenerEstado() const { return estado; }
    int obtenerG() const { return g; }
    int obtenerH() const { return h; }
    int obtenerF() const { return g + h; }
    Nodo* obtenerPadre() const { return padre; }
};

#endif

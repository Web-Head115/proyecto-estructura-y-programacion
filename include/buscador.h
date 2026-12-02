#ifndef BUSCADOR_H
#define BUSCADOR_H

#include "tablero.h"
#include "nodo.h"
#include "pila.h"

/**
 * Implementa el algoritmo A* para el 8-puzzle con la heuristica Manhattan.
 */
class Buscador {
private:
    Nodo** todosLosNodos;      // registro de todos los nodos creados (para liberarlos)
    int cantidadNodos;
    int capacidadNodos;
    int* mejorG;               // mejor costo conocido de cada estado (indice 0..362879)
    int nodosExpandidos;

    Buscador(const Buscador&);              // no se permite copiar
    Buscador& operator=(const Buscador&);

    Nodo* crearNodo(const Tablero& estado, int g, int h, Nodo* padre);
    void liberarNodos();

public:
    Buscador();
    ~Buscador();

    /**
     * Busca el camino de inicio a meta.
     * profundidadMaxima: limite de movimientos (0 = sin limite).
     * ruta: se llena con los tableros a seguir; el primer paso queda en la cima.
     * Regresa true si llego a la meta. Si no, la ruta lleva al estado mas cercano que encontro.
     */
    bool buscar(const Tablero& inicio, const Tablero& meta, int profundidadMaxima, Pila<Tablero>& ruta);

    int obtenerNodosExpandidos() const;
};

#endif

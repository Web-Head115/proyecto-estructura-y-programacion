#ifndef MONTICULO_H
#define MONTICULO_H

#include "nodo.h"

/**
 * Monticulo minimo (cola de prioridad) de nodos.
 * Siempre saca primero el nodo con menor f = g + h.
 * Si hay empate, saca el que tenga menor h.
 */
class Monticulo {
private:
    Nodo** datos;
    int tamano;
    int capacidad;

    Monticulo(const Monticulo&);              // no se permite copiar
    Monticulo& operator=(const Monticulo&);

    bool esMenor(const Nodo* a, const Nodo* b) const;
    void subir(int posicion);
    void bajar(int posicion);
    void agrandar();

public:
    Monticulo();
    ~Monticulo();   // libera el arreglo, pero no los nodos (los libera el Buscador)

    void insertar(Nodo* nodo);
    Nodo* extraerMinimo();   // regresa 0 si esta vacio
    bool estaVacio() const;
    int obtenerTamano() const;
};

#endif

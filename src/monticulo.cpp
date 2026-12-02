#include "monticulo.h"

Monticulo::Monticulo() {
    capacidad = 64;
    tamano = 0;
    datos = new Nodo*[capacidad];
}

Monticulo::~Monticulo() {
    delete[] datos;
}

// Compara por f y, si empatan, por h
bool Monticulo::esMenor(const Nodo* a, const Nodo* b) const {
    if (a->obtenerF() != b->obtenerF()) {
        return a->obtenerF() < b->obtenerF();
    }
    return a->obtenerH() < b->obtenerH();
}

// Duplica el tamano del arreglo cuando se llena
void Monticulo::agrandar() {
    int nuevaCapacidad = capacidad * 2;
    Nodo** nuevo = new Nodo*[nuevaCapacidad];
    for (int i = 0; i < tamano; i++) {
        nuevo[i] = datos[i];
    }
    delete[] datos;
    datos = nuevo;
    capacidad = nuevaCapacidad;
}

// Sube el nodo mientras sea menor que su padre
void Monticulo::subir(int posicion) {
    while (posicion > 0) {
        int padre = (posicion - 1) / 2;
        if (!esMenor(datos[posicion], datos[padre])) break;
        Nodo* temporal = datos[posicion];
        datos[posicion] = datos[padre];
        datos[padre] = temporal;
        posicion = padre;
    }
}

// Baja el nodo mientras algun hijo sea menor
void Monticulo::bajar(int posicion) {
    while (true) {
        int izquierdo = 2 * posicion + 1;
        int derecho = 2 * posicion + 2;
        int menor = posicion;
        if (izquierdo < tamano && esMenor(datos[izquierdo], datos[menor])) menor = izquierdo;
        if (derecho < tamano && esMenor(datos[derecho], datos[menor])) menor = derecho;
        if (menor == posicion) break;
        Nodo* temporal = datos[posicion];
        datos[posicion] = datos[menor];
        datos[menor] = temporal;
        posicion = menor;
    }
}

void Monticulo::insertar(Nodo* nodo) {
    if (tamano == capacidad) {
        agrandar();
    }
    datos[tamano] = nodo;
    subir(tamano);
    tamano++;
}

Nodo* Monticulo::extraerMinimo() {
    if (tamano == 0) return 0;
    Nodo* minimo = datos[0];
    tamano--;
    datos[0] = datos[tamano];
    bajar(0);
    return minimo;
}

bool Monticulo::estaVacio() const {
    return tamano == 0;
}

int Monticulo::obtenerTamano() const {
    return tamano;
}

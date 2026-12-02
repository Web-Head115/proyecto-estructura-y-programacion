#ifndef PILA_H
#define PILA_H

/**
 * Pila hecha con nodos enlazados (sin usar la STL).
 * Se usa para guardar la ruta de la solucion: el primer paso queda arriba.
 */
template <typename T>
class Pila {
private:
    struct NodoPila {
        T dato;
        NodoPila* siguiente;
        NodoPila(const T& dato, NodoPila* siguiente) : dato(dato), siguiente(siguiente) {}
    };

    NodoPila* cima;
    int cantidad;

    Pila(const Pila&);              // no se permite copiar
    Pila& operator=(const Pila&);

public:
    Pila() : cima(0), cantidad(0) {}

    ~Pila() { vaciar(); }

    void apilar(const T& dato) {
        cima = new NodoPila(dato, cima);
        cantidad++;
    }

    // Quita el elemento de arriba. Regresa false si la pila estaba vacia.
    bool desapilar(T& dato) {
        if (cima == 0) return false;
        NodoPila* viejo = cima;
        dato = viejo->dato;
        cima = viejo->siguiente;
        delete viejo;
        cantidad--;
        return true;
    }

    // Ve el elemento de arriba sin quitarlo
    bool verCima(T& dato) const {
        if (cima == 0) return false;
        dato = cima->dato;
        return true;
    }

    bool estaVacia() const { return cima == 0; }
    int obtenerCantidad() const { return cantidad; }

    void vaciar() {
        T basura;
        while (desapilar(basura)) {}
    }
};

#endif

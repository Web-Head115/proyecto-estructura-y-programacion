#include "buscador.h"
#include "monticulo.h"

const int TOTAL_ESTADOS = 362880;   // 9! formas de acomodar las fichas
const int SIN_VISITAR = 1000000;

Buscador::Buscador() {
    capacidadNodos = 1024;
    cantidadNodos = 0;
    todosLosNodos = new Nodo*[capacidadNodos];
    mejorG = new int[TOTAL_ESTADOS];
    nodosExpandidos = 0;
}

Buscador::~Buscador() {
    liberarNodos();
    delete[] todosLosNodos;
    delete[] mejorG;
}

// Crea un nodo y lo guarda en el registro para poder borrarlo despues
Nodo* Buscador::crearNodo(const Tablero& estado, int g, int h, Nodo* padre) {
    if (cantidadNodos == capacidadNodos) {
        int nuevaCapacidad = capacidadNodos * 2;
        Nodo** nuevo = new Nodo*[nuevaCapacidad];
        for (int i = 0; i < cantidadNodos; i++) {
            nuevo[i] = todosLosNodos[i];
        }
        delete[] todosLosNodos;
        todosLosNodos = nuevo;
        capacidadNodos = nuevaCapacidad;
    }
    Nodo* nodo = new Nodo(estado, g, h, padre);
    todosLosNodos[cantidadNodos] = nodo;
    cantidadNodos++;
    return nodo;
}

void Buscador::liberarNodos() {
    for (int i = 0; i < cantidadNodos; i++) {
        delete todosLosNodos[i];
    }
    cantidadNodos = 0;
}

bool Buscador::buscar(const Tablero& inicio, const Tablero& meta, int profundidadMaxima, Pila<Tablero>& ruta) {
    liberarNodos();
    ruta.vaciar();
    nodosExpandidos = 0;
    for (int i = 0; i < TOTAL_ESTADOS; i++) {
        mejorG[i] = SIN_VISITAR;
    }

    // Si no tiene solucion y no hay limite, nunca terminaria
    if (profundidadMaxima == 0 && !inicio.esResolublePara(meta)) {
        return false;
    }

    Monticulo abiertos;
    Nodo* raiz = crearNodo(inicio, 0, inicio.calcularManhattan(meta), 0);
    mejorG[inicio.calcularIndice()] = 0;
    abiertos.insertar(raiz);

    Nodo* mejorNodo = raiz;   // el nodo mas cercano a la meta que se ha visto
    bool llegoAMeta = false;

    while (!abiertos.estaVacio()) {
        Nodo* actual = abiertos.extraerMinimo();

        // Si ya se encontro un camino mas corto a este estado, este nodo sobra
        if (actual->obtenerG() > mejorG[actual->obtenerEstado().calcularIndice()]) {
            continue;
        }
        nodosExpandidos++;

        if (actual->obtenerH() < mejorNodo->obtenerH() ||
            (actual->obtenerH() == mejorNodo->obtenerH() && actual->obtenerG() < mejorNodo->obtenerG())) {
            mejorNodo = actual;
        }

        if (actual->obtenerEstado().esIgual(meta)) {
            llegoAMeta = true;
            mejorNodo = actual;
            break;
        }

        if (profundidadMaxima > 0 && actual->obtenerG() >= profundidadMaxima) {
            continue;   // no se baja mas en el arbol
        }

        // Generar sucesores: mover el hueco en las 4 direcciones
        for (int direccion = 0; direccion < 4; direccion++) {
            Tablero siguiente = actual->obtenerEstado();
            if (!siguiente.moverHueco(direccion)) continue;

            int nuevaG = actual->obtenerG() + 1;
            int indice = siguiente.calcularIndice();
            if (nuevaG >= mejorG[indice]) continue;   // ya se llego antes igual o mejor

            mejorG[indice] = nuevaG;
            abiertos.insertar(crearNodo(siguiente, nuevaG, siguiente.calcularManhattan(meta), actual));
        }
    }

    // Armar la ruta de atras hacia adelante: el primer paso queda arriba de la pila
    Nodo* recorrido = mejorNodo;
    while (recorrido->obtenerPadre() != 0) {
        ruta.apilar(recorrido->obtenerEstado());
        recorrido = recorrido->obtenerPadre();
    }
    return llegoAMeta;
}

int Buscador::obtenerNodosExpandidos() const {
    return nodosExpandidos;
}

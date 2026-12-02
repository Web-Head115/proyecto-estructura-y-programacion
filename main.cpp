#include <iostream>
#include <cstdlib>
#include <ctime>
#include "tablero.h"
#include "buscador.h"
#include "pila.h"
using namespace std;

int main() {
    srand((unsigned)time(0));

    cout << "================================\n";
    cout << "          JUEGO 8-PUZZLE\n";
    cout << "================================\n";

    // Prueba de A*: se mezcla un tablero y se busca la solucion
    Tablero meta;
    Tablero tablero;
    tablero.mezclar(40);

    cout << "\nTablero inicial:\n";
    tablero.mostrar();

    Buscador buscador;
    Pila<Tablero> ruta;
    bool resuelto = buscador.buscar(tablero, meta, 0, ruta);

    if (resuelto) {
        cout << "\nSolucion en " << ruta.obtenerCantidad() << " movimientos ("
             << buscador.obtenerNodosExpandidos() << " nodos expandidos)\n";
        Tablero paso;
        int numero = 1;
        while (ruta.desapilar(paso)) {
            cout << "\nPaso " << numero << ":";
            paso.mostrar();
            numero++;
        }
    } else {
        cout << "\nEste tablero no tiene solucion.\n";
    }
    return 0;
}

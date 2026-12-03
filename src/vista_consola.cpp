#include <iostream>
#include "vista_consola.h"
#include "entrada.h"
using namespace std;

void VistaConsola::iniciar() {
    // En consola no hay ventana que abrir
}

void VistaConsola::terminar() {
    // En consola no hay ventana que cerrar
}

void VistaConsola::mostrarPartida(const Tablero& tablero, const Tablero& meta, int movimientos,
                                  int sugerencias, int fichaResaltada, const string& mensaje) {
    // Se guardan para poder mostrar la meta y buscar fichas despues
    this->tablero = tablero;
    this->meta = meta;
    (void)fichaResaltada;   // la consola no resalta fichas

    if (!mensaje.empty()) {
        cout << "\n" << mensaje << "\n";
    }
    cout << "\nMovimientos: " << movimientos << "   Sugerencias usadas: " << sugerencias;
    tablero.mostrar();
}

Accion VistaConsola::pedirAccion() {
    Accion accion;
    accion.tipo = ACCION_NINGUNA;
    accion.fila = -1;
    accion.columna = -1;

    while (accion.tipo == ACCION_NINGUNA) {
        cout << "1) Mover una ficha\n";
        cout << "2) Sugerir un movimiento\n";
        cout << "3) Ver la meta\n";
        cout << "4) Nuevo juego\n";
        cout << "5) Salir al menu\n";
        int opcion = Entrada::leerEntero("Opcion: ", 1, 5);

        if (opcion == 1) {
            int ficha = Entrada::leerEntero("Numero de la ficha a mover (1-8): ", 1, 8);
            tablero.buscarPosicion(ficha, accion.fila, accion.columna);
            accion.tipo = ACCION_MOVER;
        } else if (opcion == 2) {
            accion.tipo = ACCION_SUGERIR;
        } else if (opcion == 3) {
            cout << "Meta:";
            meta.mostrar();
        } else if (opcion == 4) {
            accion.tipo = ACCION_NUEVO;
        } else {
            accion.tipo = ACCION_SALIR;
        }
    }
    return accion;
}

void VistaConsola::mostrarPaso(const Tablero& tablero, const Tablero& meta, int numero,
                               int total, const string& mensaje) {
    (void)meta;
    (void)total;
    if (numero == 0) {
        cout << "\n" << mensaje;
    } else {
        cout << "Paso " << numero << ": " << mensaje;
    }
    tablero.mostrar();
}

bool VistaConsola::esperarSiguientePaso() {
    Entrada::esperarEnter("\nPresiona Enter para ver el siguiente paso...");
    return true;
}

void VistaConsola::mostrarResultado(const Tablero& tablero, const Tablero& meta, const string& texto) {
    (void)meta;
    tablero.mostrar();
    cout << "\n" << texto << "\n";
}

void VistaConsola::reproducir(Sonido sonido) {
    (void)sonido;   // sin sonido en consola
}

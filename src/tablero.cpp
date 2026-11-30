#include <iostream>
#include "Tablero.h"

using namespace std;

// Constructor del tablero
Tablero::Tablero() {

    int inicial[TAMANO][TAMANO] = {
        {1, 2, 3},
        {4, 0, 5},
        {7, 8, 6}
    };

    for (int i = 0; i < TAMANO; i++) {
        for (int j = 0; j < TAMANO; j++) {
            matriz[i][j] = inicial[i][j];
        }
    }
}

// Muestra el tablero
void Tablero::mostrar() const {

    cout << "\n";

    for (int i = 0; i < TAMANO; i++) {

        cout << "+---+---+---+\n";

        for (int j = 0; j < TAMANO; j++) {

            if (matriz[i][j] == 0) {
                cout << "|   ";
            } else {
                cout << "| " << matriz[i][j] << " ";
            }
        }

        cout << "|\n";
    }

    cout << "+---+---+---+\n";
}

// Mueve una ficha si está junto al espacio vacío
bool Tablero::moverFicha(int fila, int columna) {
    if (fila < 0 || fila >= TAMANO ||
        columna < 0 || columna >= TAMANO) {
        return false;
    }

    int filaVacia = -1;
    int columnaVacia = -1;

    for (int i = 0; i < TAMANO; i++) {
        for (int j = 0; j < TAMANO; j++) {

            if (matriz[i][j] == 0) {
                filaVacia = i;
                columnaVacia = j;
            }
        }
    }

    int distanciaFila = abs(fila - filaVacia);
    int distanciaColumna = abs(columna - columnaVacia);

    if (distanciaFila + distanciaColumna != 1) {
        return false;
    }
    matriz[filaVacia][columnaVacia] = matriz[fila][columna];
    matriz[fila][columna] = 0;

    return true;
}
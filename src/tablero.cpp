#include <iostream>
#include "../include/Tablero.h"
using namespace std;
Tablero::Tablero() {
    int inicial[3][3] = {
        {1, 2, 3},
        {4, 0, 5},
        {7, 8, 6}
    };
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            matriz[i][j] = inicial[i][j];
        }
    }
}
void Tablero::mostrar() const {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (matriz[i][j] == 0) {
                cout << "   ";
            } else {
                cout << " " << matriz[i][j] << " ";
            }
        }
        cout << endl;
    }
}
bool Tablero::moverFicha(int fila, int columna) {
    if (fila < 0 || fila >= 3 ||
        columna < 0 || columna >= 3) {
        return false;
    }
    int filaVacia = -1;
    int columnaVacia = -1;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (matriz[i][j] == 0) {
                filaVacia = i;
                columnaVacia = j;
            }
        }
    }
    bool movimientoValido = false;
    if (fila == filaVacia &&
        (columna == columnaVacia - 1 ||
         columna == columnaVacia + 1)) {
        movimientoValido = true;
    }
    if (columna == columnaVacia &&
        (fila == filaVacia - 1 ||
         fila == filaVacia + 1)) {
        movimientoValido = true;
    }
    if (!movimientoValido) {
        return false;
    }
    int temporal = matriz[fila][columna];
    matriz[fila][columna] = 0;
    matriz[filaVacia][columnaVacia] = temporal;
    return true;
}
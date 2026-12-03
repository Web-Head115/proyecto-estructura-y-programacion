#include <iostream>
#include <cstdlib>
#include "tablero.h"

using namespace std;

// Busca donde esta el 0 y guarda su posicion
void Tablero::buscarVacio() {
    for (int i = 0; i < TAMANO; i++) {
        for (int j = 0; j < TAMANO; j++) {
            if (matriz[i][j] == 0) {
                filaVacia = i;
                columnaVacia = j;
            }
        }
    }
}

// Constructor del tablero: queda resuelto (1 2 3 / 4 5 6 / 7 8 _)
Tablero::Tablero() {
    int valor = 1;
    for (int i = 0; i < TAMANO; i++) {
        for (int j = 0; j < TAMANO; j++) {
            matriz[i][j] = valor;
            valor++;
        }
    }
    matriz[TAMANO - 1][TAMANO - 1] = 0;
    buscarVacio();
}

// Constructor con los valores que se le pasen
Tablero::Tablero(const int valores[3][3]) {
    for (int i = 0; i < TAMANO; i++) {
        for (int j = 0; j < TAMANO; j++) {
            matriz[i][j] = valores[i][j];
        }
    }
    buscarVacio();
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

// Regresa la ficha de una casilla (-1 si la posicion no existe)
int Tablero::obtenerFicha(int fila, int columna) const {
    if (fila < 0 || fila >= TAMANO || columna < 0 || columna >= TAMANO) {
        return -1;
    }
    return matriz[fila][columna];
}

// Compara dos tableros casilla por casilla
bool Tablero::esIgual(const Tablero& otro) const {
    for (int i = 0; i < TAMANO; i++) {
        for (int j = 0; j < TAMANO; j++) {
            if (matriz[i][j] != otro.matriz[i][j]) {
                return false;
            }
        }
    }
    return true;
}

// Mueve una ficha si está junto al espacio vacío
bool Tablero::moverFicha(int fila, int columna) {
    if (fila < 0 || fila >= TAMANO ||
        columna < 0 || columna >= TAMANO) {
        return false;
    }

    int distanciaFila = abs(fila - filaVacia);
    int distanciaColumna = abs(columna - columnaVacia);

    if (distanciaFila + distanciaColumna != 1) {
        return false;
    }

    matriz[filaVacia][columnaVacia] = matriz[fila][columna];
    matriz[fila][columna] = 0;
    filaVacia = fila;
    columnaVacia = columna;

    return true;
}

// Mueve el hueco: 0 arriba, 1 abajo, 2 izquierda, 3 derecha
bool Tablero::moverHueco(int direccion) {
    int nuevaFila = filaVacia;
    int nuevaColumna = columnaVacia;

    if (direccion == 0) nuevaFila--;
    else if (direccion == 1) nuevaFila++;
    else if (direccion == 2) nuevaColumna--;
    else if (direccion == 3) nuevaColumna++;
    else return false;

    return moverFicha(nuevaFila, nuevaColumna);
}

// Mezcla haciendo movimientos validos al azar. Asi siempre tiene solucion.
void Tablero::mezclar(int cantidadMovimientos) {
    int hechos = 0;
    while (hechos < cantidadMovimientos) {
        if (moverHueco(rand() % 4)) {
            hechos++;
        }
    }
}

// Suma de las distancias de cada ficha a su lugar en la meta
int Tablero::calcularManhattan(const Tablero& meta) const {
    int total = 0;
    for (int i = 0; i < TAMANO; i++) {
        for (int j = 0; j < TAMANO; j++) {
            int ficha = matriz[i][j];
            if (ficha == 0) continue;   // el espacio no cuenta
            for (int a = 0; a < TAMANO; a++) {
                for (int b = 0; b < TAMANO; b++) {
                    if (meta.matriz[a][b] == ficha) {
                        total += abs(i - a) + abs(j - b);
                    }
                }
            }
        }
    }
    return total;
}

// Cuenta inversiones de un tablero (sin contar el 0)
static int contarInversiones(const int valores[9]) {
    int inversiones = 0;
    for (int i = 0; i < 9; i++) {
        for (int j = i + 1; j < 9; j++) {
            if (valores[i] != 0 && valores[j] != 0 && valores[i] > valores[j]) {
                inversiones++;
            }
        }
    }
    return inversiones;
}

// En un tablero de 3x3 hay solucion si ambos tienen la misma paridad de inversiones
bool Tablero::esResolublePara(const Tablero& meta) const {
    int mio[9];
    int deMeta[9];
    for (int i = 0; i < 9; i++) {
        mio[i] = matriz[i / TAMANO][i % TAMANO];
        deMeta[i] = meta.matriz[i / TAMANO][i % TAMANO];
    }
    return contarInversiones(mio) % 2 == contarInversiones(deMeta) % 2;
}

// Numero unico para cada acomodo de las fichas (permutacion), de 0 a 362879
int Tablero::calcularIndice() const {
    int factorial[9] = {40320, 5040, 720, 120, 24, 6, 2, 1, 1};
    int valores[9];
    for (int i = 0; i < 9; i++) {
        valores[i] = matriz[i / TAMANO][i % TAMANO];
    }

    int indice = 0;
    for (int i = 0; i < 9; i++) {
        int menores = 0;
        for (int j = i + 1; j < 9; j++) {
            if (valores[j] < valores[i]) {
                menores++;
            }
        }
        indice += menores * factorial[i];
    }
    return indice;
}

// Dice cual ficha de este tablero se movio para llegar al tablero "siguiente".
// Es la ficha que esta en el lugar donde el siguiente tiene el hueco.
bool Tablero::obtenerFichaQueSeMueve(const Tablero& siguiente, int& fila, int& columna) const {
    fila = siguiente.filaVacia;
    columna = siguiente.columnaVacia;
    return !esIgual(siguiente);
}

// Busca en que casilla esta una ficha. Regresa false si la ficha no existe.
bool Tablero::buscarPosicion(int ficha, int& fila, int& columna) const {
    for (int i = 0; i < TAMANO; i++) {
        for (int j = 0; j < TAMANO; j++) {
            if (matriz[i][j] == ficha) {
                fila = i;
                columna = j;
                return true;
            }
        }
    }
    return false;
}

// Revisa que los valores sean los numeros del 0 al 8 sin repetirse
bool Tablero::sonValoresValidos(const int valores[3][3]) {
    bool usado[9] = {false, false, false, false, false, false, false, false, false};
    for (int i = 0; i < TAMANO; i++) {
        for (int j = 0; j < TAMANO; j++) {
            int valor = valores[i][j];
            if (valor < 0 || valor > 8 || usado[valor]) {
                return false;
            }
            usado[valor] = true;
        }
    }
    return true;
}

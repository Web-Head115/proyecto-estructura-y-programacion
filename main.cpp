#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <cmath>
#include <map>
#include <set>
#include <limits>
#include "include/Tablero.h"
using namespace std;
int main() {
    cout << "================================\n";
    cout << "          JUEGO 8-PUZZLE\n";
    cout << "================================\n";
    Tablero tablero;
    cout << "\nTablero inicial:\n";
    tablero.mostrar();
    cout << "\nPrueba de movimiento:\n";
    if (tablero.moverFicha(1, 2)) {
        cout << "Movimiento realizado correctamente.\n";
    } else {
        cout << "Movimiento no valido.\n";
    }
    tablero.mostrar();
    return 0;
}
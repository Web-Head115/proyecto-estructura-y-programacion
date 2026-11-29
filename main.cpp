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
    cout << "============================" << endl;
    cout << "        JUEGO 8-PUZZLE" << endl;
    cout << "============================" << endl;
    Tablero tablero;
    cout << "\nTablero inicial:\n";
    tablero.mostrar();
    return 0;
}
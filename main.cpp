#include <iostream>
#include <cstdlib>
#include <ctime>
#include "juego.h"
#include "puntajes.h"
#include "entrada.h"
using namespace std;

int main() {
    srand((unsigned)time(0));

    RegistroPuntajes puntajes("puntajes.txt");
    puntajes.cargar();
    Juego juego;

    int opcion = 0;
    while (opcion != 4) {
        cout << "\n================================\n";
        cout << "          JUEGO 8-PUZZLE\n";
        cout << "================================\n";
        cout << "1) Modo manual\n";
        cout << "2) Modo inteligente\n";
        cout << "3) Ver puntajes\n";
        cout << "4) Salir\n";
        opcion = Entrada::leerEntero("Opcion: ", 1, 4);

        if (opcion == 1) {
            juego.jugarManual(puntajes);
        } else if (opcion == 2) {
            juego.jugarInteligente();
        } else if (opcion == 3) {
            puntajes.mostrarReporte();
        }
    }

    cout << "\nHasta luego.\n";
    return 0;
}

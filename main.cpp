#include <iostream>
#include <cstdlib>
#include <ctime>
#include "juego.h"
#include "puntajes.h"
#include "entrada.h"
#include "vista_consola.h"
#ifdef USAR_SFML
#include "vista_grafica.h"
#endif
using namespace std;

int main() {
    srand((unsigned)time(0));

    RegistroPuntajes puntajes("puntajes.txt");
    puntajes.cargar();
    Juego juego;

    // Las dos interfaces heredan de Vista; el juego funciona igual con cualquiera
    VistaConsola vistaConsola;
#ifdef USAR_SFML
    VistaGrafica vistaGrafica;
#endif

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

        if (opcion == 1 || opcion == 2) {
            Vista* vista = &vistaConsola;
#ifdef USAR_SFML
            if (Entrada::leerEntero("Interfaz: 1) Ventana grafica  2) Consola: ", 1, 2) == 1) {
                vista = &vistaGrafica;
            }
#endif
            if (opcion == 1) {
                juego.jugarManual(puntajes, *vista);
            } else {
                juego.jugarInteligente(*vista);
            }
        } else if (opcion == 3) {
            puntajes.mostrarReporte();
        }
    }

    cout << "\nHasta luego.\n";
    return 0;
}

#include <iostream>
#include "juego.h"
#include "entrada.h"
#include "pila.h"
using namespace std;

// Limite de movimientos que revisa A* al sugerir (el arbol no puede crecer sin control)
const int PROFUNDIDAD_SUGERENCIA = 15;

int Juego::calcularMovimientosOptimos(const Tablero& inicio, const Tablero& meta) {
    Pila<Tablero> ruta;
    buscador.buscar(inicio, meta, 0, ruta);
    return ruta.obtenerCantidad();
}

// Muestra cual ficha conviene mover. Regresa false si no hay sugerencia.
bool Juego::sugerirMovimiento(const Tablero& tablero, const Tablero& meta) {
    Pila<Tablero> ruta;
    buscador.buscar(tablero, meta, PROFUNDIDAD_SUGERENCIA, ruta);

    Tablero siguiente;
    if (!ruta.verCima(siguiente)) {
        cout << "No hay ninguna sugerencia para este tablero.\n";
        return false;
    }

    int fila, columna;
    tablero.obtenerFichaQueSeMueve(siguiente, fila, columna);
    cout << "Sugerencia: mueve la ficha " << tablero.obtenerFicha(fila, columna) << ".\n";
    return true;
}

bool Juego::jugarPartida(Nivel* nivel, const string& alias, RegistroPuntajes& puntajes) {
    Tablero inicio;
    Tablero meta;
    nivel->prepararJuego(inicio, meta);

    Tablero tablero = inicio;
    int movimientos = 0;
    int sugerencias = 0;
    int movimientosOptimos = calcularMovimientosOptimos(inicio, meta);

    cout << "\n--- " << nivel->obtenerNombre() << " ---\n";
    cout << "Meta a alcanzar:";
    meta.mostrar();

    while (!tablero.esIgual(meta)) {
        cout << "\nMovimientos: " << movimientos << "   Sugerencias usadas: " << sugerencias;
        tablero.mostrar();

        cout << "1) Mover una ficha\n";
        cout << "2) Sugerir un movimiento\n";
        cout << "3) Ver la meta\n";
        cout << "4) Nuevo juego\n";
        cout << "5) Salir al menu\n";
        int opcion = Entrada::leerEntero("Opcion: ", 1, 5);

        if (opcion == 1) {
            int ficha = Entrada::leerEntero("Numero de la ficha a mover (1-8): ", 1, 8);
            int fila, columna;
            tablero.buscarPosicion(ficha, fila, columna);
            if (tablero.moverFicha(fila, columna)) {
                movimientos++;
            } else {
                cout << "Esa ficha no esta junto al espacio vacio.\n";
            }
        } else if (opcion == 2) {
            if (sugerirMovimiento(tablero, meta)) {
                sugerencias++;
            }
        } else if (opcion == 3) {
            cout << "Meta:";
            meta.mostrar();
        } else if (opcion == 4) {
            return true;    // se descarta esta partida y se empieza otra
        } else {
            return false;   // salir al menu
        }
    }

    // El jugador llego a la meta
    tablero.mostrar();
    int puntos = nivel->calcularPuntos(movimientos, movimientosOptimos, sugerencias);
    cout << "\nLo lograste en " << movimientos << " movimientos (lo mejor posible era "
         << movimientosOptimos << ").\n";
    cout << "Puntos ganados: " << puntos << "\n";

    puntajes.sumarPuntos(alias, puntos);
    if (!puntajes.guardar()) {
        cout << "Aviso: no se pudo guardar el archivo de puntajes.\n";
    }

    return Entrada::leerEntero("\nJugar otra vez? 1) Si  2) No: ", 1, 2) == 1;
}

void Juego::jugarManual(RegistroPuntajes& puntajes) {
    cout << "\n===== MODO MANUAL =====\n";
    string alias = Entrada::leerAlias("Escribe tu alias: ");

    cout << "\n1) Nivel 1 - Basico\n";
    cout << "2) Nivel 2 - Avanzado\n";
    int eleccion = Entrada::leerEntero("Elige el nivel: ", 1, 2);

    // El mismo codigo funciona con cualquier nivel (polimorfismo)
    Nivel* nivel;
    if (eleccion == 1) {
        nivel = new Nivel1();
    } else {
        nivel = new Nivel2();
    }
    cout << nivel->obtenerDescripcion() << "\n";

    bool otraPartida = true;
    while (otraPartida) {
        otraPartida = jugarPartida(nivel, alias, puntajes);
    }

    delete nivel;
}

void Juego::jugarInteligente() {
    cout << "\n===== MODO INTELIGENTE =====\n";

    Tablero meta;
    if (Entrada::leerEntero("Meta: 1) predeterminada  2) personalizada: ", 1, 2) == 2) {
        meta = Entrada::leerTablero("Escribe la meta:");
    }

    Tablero inicio = meta;
    if (Entrada::leerEntero("Inicio: 1) aleatorio  2) personalizado: ", 1, 2) == 1) {
        do {
            inicio = meta;
            inicio.mezclar(60);
        } while (inicio.esIgual(meta));
    } else {
        inicio = Entrada::leerTablero("Escribe el punto de inicio:");
    }

    cout << "\nInicio:";
    inicio.mostrar();
    cout << "Meta:";
    meta.mostrar();

    if (!inicio.esResolublePara(meta)) {
        cout << "\nDesde ese inicio no se puede llegar a esa meta (no tiene solucion).\n";
        return;
    }
    if (inicio.esIgual(meta)) {
        cout << "\nEl tablero ya esta en la meta.\n";
        return;
    }

    Pila<Tablero> ruta;
    buscador.buscar(inicio, meta, 0, ruta);
    cout << "\nSolucion encontrada en " << ruta.obtenerCantidad() << " movimientos ("
         << buscador.obtenerNodosExpandidos() << " nodos expandidos).\n";

    // Mostrar la traza de la solucion paso a paso
    Tablero actual = inicio;
    Tablero paso;
    int numero = 1;
    while (ruta.desapilar(paso)) {
        Entrada::esperarEnter("\nPresiona Enter para ver el paso " + to_string(numero) + "...");
        int fila, columna;
        actual.obtenerFichaQueSeMueve(paso, fila, columna);
        cout << "Paso " << numero << ": se mueve la ficha " << actual.obtenerFicha(fila, columna);
        paso.mostrar();
        actual = paso;
        numero++;
    }
    cout << "\nLlegaste a la meta.\n";
}

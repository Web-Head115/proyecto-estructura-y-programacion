#include <iostream>
#include <sstream>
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

// Regresa el numero de la ficha sugerida o 0 si no hay sugerencia
int Juego::buscarSugerencia(const Tablero& tablero, const Tablero& meta) {
    Pila<Tablero> ruta;
    buscador.buscar(tablero, meta, PROFUNDIDAD_SUGERENCIA, ruta);

    Tablero siguiente;
    if (!ruta.verCima(siguiente)) {
        return 0;
    }

    int fila, columna;
    tablero.obtenerFichaQueSeMueve(siguiente, fila, columna);
    return tablero.obtenerFicha(fila, columna);
}

bool Juego::jugarPartida(Nivel* nivel, const string& alias, RegistroPuntajes& puntajes, Vista& vista) {
    Tablero inicio;
    Tablero meta;
    nivel->prepararJuego(inicio, meta);

    Tablero tablero = inicio;
    int movimientos = 0;
    int sugerencias = 0;
    int movimientosOptimos = calcularMovimientosOptimos(inicio, meta);

    cout << "\n--- " << nivel->obtenerNombre() << " ---\n";

    vista.iniciar();

    string mensaje;
    int fichaSugerida = 0;      // ficha resaltada hasta el siguiente movimiento
    bool quiereSalir = false;
    bool quiereNuevo = false;

    while (!tablero.esIgual(meta) && !quiereSalir && !quiereNuevo) {
        vista.mostrarPartida(tablero, meta, movimientos, sugerencias, fichaSugerida, mensaje);
        mensaje = "";

        Accion accion = vista.pedirAccion();

        if (accion.tipo == ACCION_MOVER) {
            if (tablero.moverFicha(accion.fila, accion.columna)) {
                movimientos++;
                fichaSugerida = 0;
                vista.reproducir(SONIDO_MOVER);
            } else {
                mensaje = "Esa ficha no esta junto al espacio vacio.";
                vista.reproducir(SONIDO_ERROR);
            }
        } else if (accion.tipo == ACCION_SUGERIR) {
            fichaSugerida = buscarSugerencia(tablero, meta);
            if (fichaSugerida == 0) {
                mensaje = "No hay ninguna sugerencia para este tablero.";
            } else {
                sugerencias++;
                ostringstream texto;
                texto << "Sugerencia: mueve la ficha " << fichaSugerida << ".";
                mensaje = texto.str();
                vista.reproducir(SONIDO_SUGERENCIA);
            }
        } else if (accion.tipo == ACCION_NUEVO) {
            quiereNuevo = true;
        } else if (accion.tipo == ACCION_SALIR) {
            quiereSalir = true;
        }
    }

    // Salio o pidio otro juego sin terminar: no se dan puntos
    if (!tablero.esIgual(meta)) {
        vista.terminar();
        return quiereNuevo;
    }

    // El jugador llego a la meta
    int puntos = nivel->calcularPuntos(movimientos, movimientosOptimos, sugerencias);
    ostringstream resultado;
    resultado << "Lo lograste en " << movimientos << " movimientos (lo mejor posible era "
              << movimientosOptimos << ").\nPuntos ganados: " << puntos;

    vista.reproducir(SONIDO_GANAR);
    vista.mostrarResultado(tablero, meta, resultado.str());
    vista.terminar();

    puntajes.sumarPuntos(alias, puntos);
    if (!puntajes.guardar()) {
        cout << "Aviso: no se pudo guardar el archivo de puntajes.\n";
    }

    return Entrada::leerEntero("\nJugar otra vez? 1) Si  2) No: ", 1, 2) == 1;
}

void Juego::jugarManual(RegistroPuntajes& puntajes, Vista& vista) {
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
        otraPartida = jugarPartida(nivel, alias, puntajes, vista);
    }

    delete nivel;
}

void Juego::jugarInteligente(Vista& vista) {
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

    if (!inicio.esResolublePara(meta)) {
        cout << "\nInicio:";
        inicio.mostrar();
        cout << "Meta:";
        meta.mostrar();
        cout << "\nDesde ese inicio no se puede llegar a esa meta (no tiene solucion).\n";
        return;
    }
    if (inicio.esIgual(meta)) {
        cout << "\nEl tablero ya esta en la meta.\n";
        return;
    }

    Pila<Tablero> ruta;
    buscador.buscar(inicio, meta, 0, ruta);
    int total = ruta.obtenerCantidad();
    cout << "\nSolucion encontrada en " << total << " movimientos ("
         << buscador.obtenerNodosExpandidos() << " nodos expandidos).\n";

    vista.iniciar();

    // Paso 0: el tablero inicial
    vista.mostrarPaso(inicio, meta, 0, total, "Tablero inicial");

    // Mostrar la traza de la solucion paso a paso
    Tablero actual = inicio;
    Tablero paso;
    int numero = 1;
    bool salio = false;
    while (!salio && ruta.desapilar(paso)) {
        if (!vista.esperarSiguientePaso()) {
            salio = true;
        } else {
            int fila, columna;
            actual.obtenerFichaQueSeMueve(paso, fila, columna);
            ostringstream texto;
            texto << "se mueve la ficha " << actual.obtenerFicha(fila, columna);
            vista.mostrarPaso(paso, meta, numero, total, texto.str());
            vista.reproducir(SONIDO_MOVER);
            actual = paso;
            numero++;
        }
    }

    if (!salio) {
        vista.reproducir(SONIDO_GANAR);
        vista.mostrarResultado(actual, meta, "Llegaste a la meta.");
    }
    vista.terminar();
}

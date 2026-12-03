#include <iostream>
#include "nivel.h"
#include "entrada.h"
using namespace std;

// ---------- Nivel (base) ----------

int Nivel::calcularConBase(int base, int movimientos, int movimientosOptimos, int sugerencias) const {
    int movimientosDeMas = movimientos - movimientosOptimos;
    if (movimientosDeMas < 0) {
        movimientosDeMas = 0;
    }
    int puntos = base - 5 * movimientosDeMas - 3 * sugerencias;
    if (puntos < 10) {
        puntos = 10;
    }
    return puntos;
}

// ---------- Nivel 1 ----------

string Nivel1::obtenerNombre() const {
    return "Nivel 1 (Basico)";
}

string Nivel1::obtenerDescripcion() const {
    return "Meta fija 1 2 3 / 4 5 6 / 7 8 _. El tablero empieza poco revuelto.";
}

void Nivel1::prepararJuego(Tablero& inicio, Tablero& meta) {
    meta = Tablero();   // meta predeterminada
    do {
        inicio = meta;
        inicio.mezclar(25);
    } while (inicio.calcularManhattan(meta) < 4);   // evita tableros casi resueltos
}

int Nivel1::calcularPuntos(int movimientos, int movimientosOptimos, int sugerencias) const {
    return calcularConBase(60, movimientos, movimientosOptimos, sugerencias);
}

// ---------- Nivel 2 ----------

string Nivel2::obtenerNombre() const {
    return "Nivel 2 (Avanzado)";
}

string Nivel2::obtenerDescripcion() const {
    return "Puedes escribir tu propia meta. El tablero empieza mas revuelto.";
}

void Nivel2::prepararJuego(Tablero& inicio, Tablero& meta) {
    meta = Tablero();
    int opcion = Entrada::leerEntero("Meta: 1) predeterminada  2) personalizada: ", 1, 2);
    if (opcion == 2) {
        meta = Entrada::leerTablero("Escribe la meta que quieres alcanzar:");
    }

    // El inicio se obtiene mezclando la meta con movimientos validos,
    // asi siempre existe una solucion.
    do {
        inicio = meta;
        inicio.mezclar(80);
    } while (inicio.calcularManhattan(meta) < 10);
}

int Nivel2::calcularPuntos(int movimientos, int movimientosOptimos, int sugerencias) const {
    return calcularConBase(120, movimientos, movimientosOptimos, sugerencias);
}

#ifndef TABLERO_H
#define TABLERO_H

/**
 * Representa el tablero del 8-puzzle (cuadricula de 3x3).
 * El numero 0 representa el espacio vacio.
 */
class Tablero {
private:
    static const int TAMANO = 3;
    int matriz[TAMANO][TAMANO];
    int filaVacia;
    int columnaVacia;

    void buscarVacio();   // actualiza filaVacia y columnaVacia

public:
    Tablero();                              // crea el tablero resuelto
    Tablero(const int valores[3][3]);       // crea un tablero con valores dados

    void mostrar() const;
    int obtenerFicha(int fila, int columna) const;
    bool esIgual(const Tablero& otro) const;

    bool moverFicha(int fila, int columna); // mueve la ficha si esta junto al hueco
    bool moverHueco(int direccion);         // 0 arriba, 1 abajo, 2 izquierda, 3 derecha
    void mezclar(int cantidadMovimientos);  // mezcla con movimientos validos

    int calcularManhattan(const Tablero& meta) const;
    bool esResolublePara(const Tablero& meta) const;
    int calcularIndice() const;             // numero unico (0 a 362879) de cada estado
    bool obtenerFichaQueSeMueve(const Tablero& siguiente, int& fila, int& columna) const;

    bool buscarPosicion(int ficha, int& fila, int& columna) const;   // donde esta una ficha
    static bool sonValoresValidos(const int valores[3][3]);          // tiene del 0 al 8 sin repetir
};

#endif

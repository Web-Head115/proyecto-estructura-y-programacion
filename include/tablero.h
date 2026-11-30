#ifndef TABLERO_H
#define TABLERO_H

class Tablero {
private:
    static const int TAMANO = 3;
    int matriz[TAMANO][TAMANO];

public:
    Tablero();
    void mostrar() const;
    bool moverFicha(int fila, int columna);

};

#endif
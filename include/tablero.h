#ifndef TABLERO_H
#define TABLERO_H
class Tablero {
private:
    int matriz[3][3];
public:
    Tablero();
    void mostrar() const;
    bool moverFicha(int fila, int columna);
};
#endif
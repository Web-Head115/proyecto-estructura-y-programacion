#ifndef ENTRADA_H
#define ENTRADA_H

#include <string>
#include "tablero.h"

/**
 * Funciones para leer datos del teclado validando que no se capture algo incorrecto.
 * Asi el programa no se cae si el usuario escribe letras o numeros fuera de rango.
 */
class Entrada {
private:
    static std::string leerLinea();   // lee una linea completa

public:
    // Pide un entero entre minimo y maximo. Repite hasta que sea valido.
    static int leerEntero(const std::string& mensaje, int minimo, int maximo);

    // Pide un alias: no vacio, maximo 20 caracteres y sin el simbolo ';'
    static std::string leerAlias(const std::string& mensaje);

    // Espera a que el usuario presione Enter
    static void esperarEnter(const std::string& mensaje);

    // Pide un tablero escribiendo 3 filas de 3 numeros (0 es el espacio vacio)
    static Tablero leerTablero(const std::string& titulo);
};

#endif

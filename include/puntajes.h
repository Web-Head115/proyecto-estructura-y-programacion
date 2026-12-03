#ifndef PUNTAJES_H
#define PUNTAJES_H

#include <string>

/**
 * Datos de un jugador guardado en el archivo de puntajes.
 */
struct Jugador {
    std::string alias;
    int puntos;
    std::string fecha;   // fecha de la ultima partida
};

/**
 * Lleva el registro de puntajes en un archivo de texto.
 * Cada linea del archivo tiene el formato: alias;puntos;fecha
 * Si un jugador juega otra vez, sus puntos se acumulan.
 * Los jugadores se guardan en un arreglo dinamico propio.
 */
class RegistroPuntajes {
private:
    Jugador* jugadores;
    int cantidad;
    int capacidad;
    std::string nombreArchivo;

    RegistroPuntajes(const RegistroPuntajes&);              // no se permite copiar
    RegistroPuntajes& operator=(const RegistroPuntajes&);

    void agrandar();
    int buscarJugador(const std::string& alias) const;
    void agregarJugador(const std::string& alias, int puntos, const std::string& fecha);
    void ordenarDeMayorAMenor();
    static std::string fechaActual();

public:
    RegistroPuntajes(const std::string& nombreArchivo);
    ~RegistroPuntajes();

    bool cargar();            // lee el archivo (si no existe todavia, no pasa nada)
    bool guardar() const;     // escribe todos los jugadores en el archivo
    void sumarPuntos(const std::string& alias, int puntos);
    void mostrarReporte();    // muestra los jugadores de mayor a menor puntuacion
};

#endif

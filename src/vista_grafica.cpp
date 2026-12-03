#include <iostream>
#include <sstream>
#include <string>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include "vista_grafica.h"
using namespace std;

// ---------- Constantes del dibujo ----------

namespace {

const int ANCHO_VENTANA = 640;
const int ALTO_VENTANA = 770;

// Tablero principal (3x3 fichas)
const int TABLERO_X = 87;
const int TABLERO_Y = 75;
const int TAM_FICHA = 150;
const int SEPARACION = 8;

// Tablero pequeno que muestra la meta
const int META_X = 40;
const int META_Y = 668;
const int META_FICHA = 28;
const int META_SEPARACION = 3;

struct Boton {
    int x;
    int y;
    int ancho;
    int alto;
    const char* texto;
};

const Boton BOTON_SUGERIR   = {40, 600, 180, 50, "Sugerir"};
const Boton BOTON_NUEVO     = {230, 600, 180, 50, "Nuevo juego"};
const Boton BOTON_SALIR     = {420, 600, 180, 50, "Salir"};
const Boton BOTON_SIGUIENTE = {40, 600, 370, 50, "Siguiente paso"};
const Boton BOTON_CONTINUAR = {170, 600, 300, 50, "Continuar"};

enum Pantalla {
    PANTALLA_MANUAL,
    PANTALLA_PASOS,
    PANTALLA_RESULTADO
};

// Archivos de sonido, en el mismo orden que el enum Sonido
const char* ARCHIVOS_SONIDO[4] = {
    "assets/mover.wav",
    "assets/error.wav",
    "assets/ganar.wav",
    "assets/sugerencia.wav"
};

bool dentroDeBoton(const Boton& boton, int x, int y) {
    return x >= boton.x && x <= boton.x + boton.ancho &&
           y >= boton.y && y <= boton.y + boton.alto;
}

}  // fin del namespace anonimo

// ---------- Datos de la ventana ----------

struct DatosVentana {
    sf::RenderWindow ventana;

    sf::Font fuente;
    bool fuenteCargada;

    // Los buffers van antes que los sonidos para que se destruyan despues
    sf::SoundBuffer buffers[4];
    sf::Sound sonidos[4];
    bool sonidoCargado[4];

    sf::Music musica;
    bool musicaCargada;
    bool musicaActiva;

    // Lo que se esta mostrando
    Pantalla pantalla;
    Tablero tablero;
    Tablero meta;
    int movimientos;
    int sugerencias;
    int fichaResaltada;
    int numeroPaso;
    int totalPasos;
    string mensaje;

    DatosVentana()
        : fuenteCargada(false), musicaCargada(false), musicaActiva(true),
          pantalla(PANTALLA_MANUAL), movimientos(0), sugerencias(0),
          fichaResaltada(0), numeroPaso(0), totalPasos(0) {
        for (int i = 0; i < 4; i++) {
            sonidoCargado[i] = false;
        }
    }
};

// ---------- Funciones de dibujo (internas) ----------

namespace {

// Dibuja un texto centrado en (centroX, centroY)
void dibujarTexto(DatosVentana& d, const string& texto, float centroX, float centroY,
                  unsigned int tamano, sf::Color color) {
    if (!d.fuenteCargada) {
        return;   // sin fuente no se puede escribir
    }
    sf::Text letrero;
    letrero.setFont(d.fuente);
    letrero.setString(texto);
    letrero.setCharacterSize(tamano);
    letrero.setFillColor(color);

    sf::FloatRect caja = letrero.getLocalBounds();
    letrero.setOrigin(caja.left + caja.width / 2.f, caja.top + caja.height / 2.f);
    letrero.setPosition(centroX, centroY);
    d.ventana.draw(letrero);
}

void dibujarBoton(DatosVentana& d, const Boton& boton) {
    sf::RectangleShape forma(sf::Vector2f((float)boton.ancho, (float)boton.alto));
    forma.setPosition((float)boton.x, (float)boton.y);
    forma.setFillColor(sf::Color(60, 90, 150));
    forma.setOutlineThickness(2.f);
    forma.setOutlineColor(sf::Color(140, 170, 230));
    d.ventana.draw(forma);

    dibujarTexto(d, boton.texto, boton.x + boton.ancho / 2.f, boton.y + boton.alto / 2.f,
                 22, sf::Color::White);
}

// Dibuja un tablero 3x3 en (x0, y0) con fichas del tamano indicado
void dibujarTablero(DatosVentana& d, const Tablero& tablero, int x0, int y0, int tamFicha,
                    int separacion, unsigned int tamLetra, int fichaResaltada) {
    for (int fila = 0; fila < 3; fila++) {
        for (int columna = 0; columna < 3; columna++) {
            int ficha = tablero.obtenerFicha(fila, columna);
            float x = (float)(x0 + columna * (tamFicha + separacion));
            float y = (float)(y0 + fila * (tamFicha + separacion));

            sf::RectangleShape forma(sf::Vector2f((float)tamFicha, (float)tamFicha));
            forma.setPosition(x, y);

            if (ficha == 0) {
                forma.setFillColor(sf::Color(38, 40, 56));   // casilla vacia
                d.ventana.draw(forma);
                continue;
            }

            forma.setFillColor(sf::Color(70, 130, 200));
            if (ficha == fichaResaltada) {
                forma.setOutlineThickness(5.f);
                forma.setOutlineColor(sf::Color(255, 210, 60));   // sugerida
            } else {
                forma.setOutlineThickness(2.f);
                forma.setOutlineColor(sf::Color(30, 60, 110));
            }
            d.ventana.draw(forma);

            ostringstream numero;
            numero << ficha;
            dibujarTexto(d, numero.str(), x + tamFicha / 2.f, y + tamFicha / 2.f,
                         tamLetra, sf::Color::White);
        }
    }
}

// Dibuja toda la ventana segun la pantalla actual
void dibujarTodo(DatosVentana& d) {
    d.ventana.clear(sf::Color(24, 26, 38));

    dibujarTexto(d, "8-PUZZLE", ANCHO_VENTANA / 2.f, 28.f, 30, sf::Color(230, 230, 240));

    // Linea de informacion arriba del tablero
    ostringstream info;
    if (d.pantalla == PANTALLA_MANUAL) {
        info << "Movimientos: " << d.movimientos << "     Sugerencias: " << d.sugerencias;
    } else if (d.pantalla == PANTALLA_PASOS) {
        info << "Paso " << d.numeroPaso << " de " << d.totalPasos;
    }
    dibujarTexto(d, info.str(), ANCHO_VENTANA / 2.f, 55.f, 18, sf::Color(170, 175, 200));

    dibujarTablero(d, d.tablero, TABLERO_X, TABLERO_Y, TAM_FICHA, SEPARACION, 64, d.fichaResaltada);

    // Mensaje (sugerencias, errores, resultado)
    dibujarTexto(d, d.mensaje, ANCHO_VENTANA / 2.f, 566.f, 19, sf::Color(255, 220, 120));

    // Botones segun la pantalla
    if (d.pantalla == PANTALLA_MANUAL) {
        dibujarBoton(d, BOTON_SUGERIR);
        dibujarBoton(d, BOTON_NUEVO);
        dibujarBoton(d, BOTON_SALIR);
    } else if (d.pantalla == PANTALLA_PASOS) {
        dibujarBoton(d, BOTON_SIGUIENTE);
        dibujarBoton(d, BOTON_SALIR);
    } else {
        dibujarBoton(d, BOTON_CONTINUAR);
    }

    // Meta en pequeno
    dibujarTablero(d, d.meta, META_X, META_Y, META_FICHA, META_SEPARACION, 16, 0);
    dibujarTexto(d, "Meta", 150.f, 710.f, 18, sf::Color(170, 175, 200));

    dibujarTexto(d, "M: musica", 560.f, 750.f, 14, sf::Color(120, 125, 150));

    d.ventana.display();
}

// Pausa o reanuda la musica
void alternarMusica(DatosVentana& d) {
    if (!d.musicaCargada) {
        return;
    }
    d.musicaActiva = !d.musicaActiva;
    if (d.musicaActiva) {
        d.musica.play();
    } else {
        d.musica.pause();
    }
}

}  // fin del namespace anonimo

// ---------- VistaGrafica ----------

VistaGrafica::VistaGrafica() {
    datos = new DatosVentana();

    // Fuente: se prueban varias rutas comunes
    const char* rutasFuente[] = {
        "assets/fuente.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };
    for (int i = 0; i < 5 && !datos->fuenteCargada; i++) {
        datos->fuenteCargada = datos->fuente.loadFromFile(rutasFuente[i]);
    }
    if (!datos->fuenteCargada) {
        cout << "Aviso: no se encontro ninguna fuente, la ventana no mostrara textos.\n";
    }

    // Sonidos (si falta alguno, el juego sigue sin ese sonido)
    for (int i = 0; i < 4; i++) {
        if (datos->buffers[i].loadFromFile(ARCHIVOS_SONIDO[i])) {
            datos->sonidos[i].setBuffer(datos->buffers[i]);
            datos->sonidoCargado[i] = true;
        }
    }

    // Musica de fondo
    datos->musicaCargada = datos->musica.openFromFile("assets/musica.wav");
    if (datos->musicaCargada) {
        datos->musica.setLoop(true);
        datos->musica.setVolume(25.f);
    }
}

VistaGrafica::~VistaGrafica() {
    delete datos;
}

bool VistaGrafica::obtenerCasillaDeClic(int x, int y, int& fila, int& columna) {
    int dx = x - TABLERO_X;
    int dy = y - TABLERO_Y;
    if (dx < 0 || dy < 0) {
        return false;
    }

    int paso = TAM_FICHA + SEPARACION;
    int c = dx / paso;
    int f = dy / paso;
    if (c > 2 || f > 2) {
        return false;
    }
    // Si cayo en el espacio entre fichas no cuenta
    if (dx - c * paso >= TAM_FICHA || dy - f * paso >= TAM_FICHA) {
        return false;
    }

    fila = f;
    columna = c;
    return true;
}

void VistaGrafica::iniciar() {
    datos->ventana.create(sf::VideoMode(ANCHO_VENTANA, ALTO_VENTANA), "Juego 8-Puzzle",
                          sf::Style::Titlebar | sf::Style::Close);
    datos->ventana.setFramerateLimit(60);

    if (datos->musicaCargada && datos->musicaActiva) {
        datos->musica.play();
    }
}

void VistaGrafica::terminar() {
    datos->musica.stop();
    datos->ventana.close();
}

void VistaGrafica::mostrarPartida(const Tablero& tablero, const Tablero& meta, int movimientos,
                                  int sugerencias, int fichaResaltada, const string& mensaje) {
    datos->pantalla = PANTALLA_MANUAL;
    datos->tablero = tablero;
    datos->meta = meta;
    datos->movimientos = movimientos;
    datos->sugerencias = sugerencias;
    datos->fichaResaltada = fichaResaltada;
    datos->mensaje = mensaje;
    dibujarTodo(*datos);
}

Accion VistaGrafica::pedirAccion() {
    Accion accion;
    accion.tipo = ACCION_NINGUNA;
    accion.fila = -1;
    accion.columna = -1;

    while (datos->ventana.isOpen()) {
        sf::Event evento;
        while (datos->ventana.pollEvent(evento)) {
            if (evento.type == sf::Event::Closed) {
                accion.tipo = ACCION_SALIR;
                return accion;
            }
            if (evento.type == sf::Event::KeyPressed && evento.key.code == sf::Keyboard::M) {
                alternarMusica(*datos);
            }
            if (evento.type == sf::Event::MouseButtonPressed &&
                evento.mouseButton.button == sf::Mouse::Left) {
                int x = evento.mouseButton.x;
                int y = evento.mouseButton.y;

                int fila, columna;
                if (obtenerCasillaDeClic(x, y, fila, columna)) {
                    accion.tipo = ACCION_MOVER;
                    accion.fila = fila;
                    accion.columna = columna;
                    return accion;
                }
                if (dentroDeBoton(BOTON_SUGERIR, x, y)) {
                    accion.tipo = ACCION_SUGERIR;
                    return accion;
                }
                if (dentroDeBoton(BOTON_NUEVO, x, y)) {
                    accion.tipo = ACCION_NUEVO;
                    return accion;
                }
                if (dentroDeBoton(BOTON_SALIR, x, y)) {
                    accion.tipo = ACCION_SALIR;
                    return accion;
                }
            }
        }
        dibujarTodo(*datos);
    }

    accion.tipo = ACCION_SALIR;   // la ventana se cerro
    return accion;
}

void VistaGrafica::mostrarPaso(const Tablero& tablero, const Tablero& meta, int numero,
                               int total, const string& mensaje) {
    datos->pantalla = PANTALLA_PASOS;
    datos->tablero = tablero;
    datos->meta = meta;
    datos->numeroPaso = numero;
    datos->totalPasos = total;
    datos->fichaResaltada = 0;
    datos->mensaje = mensaje;
    dibujarTodo(*datos);
}

bool VistaGrafica::esperarSiguientePaso() {
    while (datos->ventana.isOpen()) {
        sf::Event evento;
        while (datos->ventana.pollEvent(evento)) {
            if (evento.type == sf::Event::Closed) {
                return false;
            }
            if (evento.type == sf::Event::KeyPressed) {
                if (evento.key.code == sf::Keyboard::M) {
                    alternarMusica(*datos);
                } else if (evento.key.code == sf::Keyboard::Return ||
                           evento.key.code == sf::Keyboard::Space) {
                    return true;
                } else if (evento.key.code == sf::Keyboard::Escape) {
                    return false;
                }
            }
            if (evento.type == sf::Event::MouseButtonPressed &&
                evento.mouseButton.button == sf::Mouse::Left) {
                int x = evento.mouseButton.x;
                int y = evento.mouseButton.y;
                if (dentroDeBoton(BOTON_SIGUIENTE, x, y)) {
                    return true;
                }
                if (dentroDeBoton(BOTON_SALIR, x, y)) {
                    return false;
                }
            }
        }
        dibujarTodo(*datos);
    }
    return false;
}

void VistaGrafica::mostrarResultado(const Tablero& tablero, const Tablero& meta, const string& texto) {
    datos->pantalla = PANTALLA_RESULTADO;
    datos->tablero = tablero;
    datos->meta = meta;
    datos->fichaResaltada = 0;
    datos->mensaje = texto;

    // Se queda mostrando el resultado hasta que el jugador continue
    while (datos->ventana.isOpen()) {
        sf::Event evento;
        while (datos->ventana.pollEvent(evento)) {
            if (evento.type == sf::Event::Closed) {
                return;
            }
            if (evento.type == sf::Event::KeyPressed) {
                if (evento.key.code == sf::Keyboard::M) {
                    alternarMusica(*datos);
                } else if (evento.key.code == sf::Keyboard::Return ||
                           evento.key.code == sf::Keyboard::Space ||
                           evento.key.code == sf::Keyboard::Escape) {
                    return;
                }
            }
            if (evento.type == sf::Event::MouseButtonPressed &&
                evento.mouseButton.button == sf::Mouse::Left &&
                dentroDeBoton(BOTON_CONTINUAR, evento.mouseButton.x, evento.mouseButton.y)) {
                return;
            }
        }
        dibujarTodo(*datos);
    }
}

void VistaGrafica::reproducir(Sonido sonido) {
    int posicion = (int)sonido;
    if (datos->sonidoCargado[posicion]) {
        datos->sonidos[posicion].play();
    }
}

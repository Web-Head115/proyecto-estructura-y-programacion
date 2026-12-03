#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <ctime>
#include <cctype>
#include "puntajes.h"
using namespace std;

RegistroPuntajes::RegistroPuntajes(const string& nombreArchivo) {
    this->nombreArchivo = nombreArchivo;
    capacidad = 16;
    cantidad = 0;
    jugadores = new Jugador[capacidad];
}

RegistroPuntajes::~RegistroPuntajes() {
    delete[] jugadores;
}

// Duplica el arreglo cuando se llena
void RegistroPuntajes::agrandar() {
    int nuevaCapacidad = capacidad * 2;
    Jugador* nuevo = new Jugador[nuevaCapacidad];
    for (int i = 0; i < cantidad; i++) {
        nuevo[i] = jugadores[i];
    }
    delete[] jugadores;
    jugadores = nuevo;
    capacidad = nuevaCapacidad;
}

// Compara dos textos sin importar mayusculas y minusculas
static bool mismoAlias(const string& a, const string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return false;
        }
    }
    return true;
}

// Regresa la posicion del jugador o -1 si no existe
int RegistroPuntajes::buscarJugador(const string& alias) const {
    for (int i = 0; i < cantidad; i++) {
        if (mismoAlias(jugadores[i].alias, alias)) {
            return i;
        }
    }
    return -1;
}

void RegistroPuntajes::agregarJugador(const string& alias, int puntos, const string& fecha) {
    if (cantidad == capacidad) {
        agrandar();
    }
    jugadores[cantidad].alias = alias;
    jugadores[cantidad].puntos = puntos;
    jugadores[cantidad].fecha = fecha;
    cantidad++;
}

// Fecha de hoy en formato DD/MM/AAAA
string RegistroPuntajes::fechaActual() {
    time_t ahora = time(0);
    tm* fecha = localtime(&ahora);
    ostringstream texto;
    texto << setfill('0') << setw(2) << fecha->tm_mday << "/"
          << setw(2) << (fecha->tm_mon + 1) << "/" << (fecha->tm_year + 1900);
    return texto.str();
}

bool RegistroPuntajes::cargar() {
    ifstream archivo(nombreArchivo.c_str());
    if (!archivo.is_open()) {
        return true;   // todavia no hay archivo, se creara al guardar
    }

    string linea;
    while (getline(archivo, linea)) {
        // Separar la linea en alias;puntos;fecha
        size_t primera = linea.find(';');
        size_t segunda = (primera == string::npos) ? string::npos : linea.find(';', primera + 1);
        if (primera == string::npos || segunda == string::npos || primera == 0) {
            continue;   // linea mal formada, se ignora
        }

        string alias = linea.substr(0, primera);
        string textoPuntos = linea.substr(primera + 1, segunda - primera - 1);
        string fecha = linea.substr(segunda + 1);

        istringstream flujo(textoPuntos);
        int puntos;
        string sobrante;
        if (!(flujo >> puntos) || (flujo >> sobrante) || puntos < 0) {
            continue;
        }

        int posicion = buscarJugador(alias);
        if (posicion == -1) {
            agregarJugador(alias, puntos, fecha);
        } else {
            jugadores[posicion].puntos += puntos;
            jugadores[posicion].fecha = fecha;
        }
    }
    return true;
}

bool RegistroPuntajes::guardar() const {
    ofstream archivo(nombreArchivo.c_str());
    if (!archivo.is_open()) {
        return false;
    }
    for (int i = 0; i < cantidad; i++) {
        archivo << jugadores[i].alias << ";" << jugadores[i].puntos << ";"
                << jugadores[i].fecha << "\n";
    }
    return archivo.good();
}

void RegistroPuntajes::sumarPuntos(const string& alias, int puntos) {
    int posicion = buscarJugador(alias);
    if (posicion == -1) {
        agregarJugador(alias, puntos, fechaActual());
    } else {
        jugadores[posicion].puntos += puntos;
        jugadores[posicion].fecha = fechaActual();
    }
}

// Ordenamiento por insercion, de mayor a menor puntuacion
void RegistroPuntajes::ordenarDeMayorAMenor() {
    for (int i = 1; i < cantidad; i++) {
        Jugador actual = jugadores[i];
        int j = i - 1;
        while (j >= 0 && jugadores[j].puntos < actual.puntos) {
            jugadores[j + 1] = jugadores[j];
            j--;
        }
        jugadores[j + 1] = actual;
    }
}

void RegistroPuntajes::mostrarReporte() {
    cout << "\n===== REPORTE DE JUGADORES =====\n";
    if (cantidad == 0) {
        cout << "Todavia no hay puntajes registrados.\n";
        return;
    }

    ordenarDeMayorAMenor();
    cout << left << setw(5) << "Pos" << setw(22) << "Jugador"
         << setw(10) << "Puntos" << "Ultima partida\n";
    cout << "------------------------------------------------------\n";
    for (int i = 0; i < cantidad; i++) {
        cout << left << setw(5) << (i + 1) << setw(22) << jugadores[i].alias
             << setw(10) << jugadores[i].puntos << jugadores[i].fecha << "\n";
    }
}

#include <iostream>
#include <sstream>
#include <cstdlib>
#include "entrada.h"
using namespace std;

// Lee una linea. Si ya no hay entrada (Ctrl+Z / Ctrl+D) termina el programa.
string Entrada::leerLinea() {
    string linea;
    if (!getline(cin, linea)) {
        cout << "\nSe cerro la entrada. Fin del programa.\n";
        exit(0);
    }
    return linea;
}

int Entrada::leerEntero(const string& mensaje, int minimo, int maximo) {
    while (true) {
        cout << mensaje;
        string linea = leerLinea();

        istringstream flujo(linea);
        int numero;
        string sobrante;
        if ((flujo >> numero) && !(flujo >> sobrante) && numero >= minimo && numero <= maximo) {
            return numero;
        }
        cout << "Entrada no valida. Escribe un numero entre " << minimo
             << " y " << maximo << ".\n";
    }
}

string Entrada::leerAlias(const string& mensaje) {
    while (true) {
        cout << mensaje;
        string alias = leerLinea();

        // Quitar espacios al inicio y al final
        size_t inicio = alias.find_first_not_of(' ');
        size_t fin = alias.find_last_not_of(' ');
        if (inicio == string::npos) {
            cout << "El alias no puede estar vacio.\n";
            continue;
        }
        alias = alias.substr(inicio, fin - inicio + 1);

        if (alias.size() > 20) {
            cout << "El alias puede tener maximo 20 caracteres.\n";
        } else if (alias.find(';') != string::npos) {
            cout << "El alias no puede tener el simbolo ';'.\n";
        } else {
            return alias;
        }
    }
}

void Entrada::esperarEnter(const string& mensaje) {
    cout << mensaje;
    leerLinea();
}

Tablero Entrada::leerTablero(const string& titulo) {
    while (true) {
        cout << "\n" << titulo << "\n";
        cout << "Escribe 3 filas de 3 numeros separados por espacio (0 = espacio vacio).\n";

        int valores[3][3];
        bool correcto = true;

        for (int i = 0; i < 3 && correcto; i++) {
            cout << "Fila " << (i + 1) << ": ";
            istringstream flujo(leerLinea());
            string sobrante;
            if (!(flujo >> valores[i][0] >> valores[i][1] >> valores[i][2]) || (flujo >> sobrante)) {
                cout << "Cada fila debe tener exactamente 3 numeros.\n";
                correcto = false;
            }
        }

        if (correcto && !Tablero::sonValoresValidos(valores)) {
            cout << "Deben aparecer los numeros del 0 al 8 una sola vez.\n";
            correcto = false;
        }

        if (correcto) {
            return Tablero(valores);
        }
        cout << "Intentalo de nuevo.\n";
    }
}

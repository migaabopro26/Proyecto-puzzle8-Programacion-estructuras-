#include <iostream>
#include <vector>
#include <string>
#include "Tablero.h"
#include "Jugador.h"
#include "Modo_de_Juego.h"
#include "Modo_manual.h"
#include "Modo_Inteligente.h"

using namespace std;

//  Cuenta cuantos pares de numeros estan "desordenados" (inversiones) ignorando el 0
int contar_Inversiones(int matriz[3][3]) {
    vector<int> lista;

    // Pasamos la matriz 3x3 a una fila de 8 numeros (sin el 0)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (matriz[i][j] != 0) {
                lista.push_back(matriz[i][j]);
            }
        }
    }

    int inversiones = 0;
    // Comparamos cada numero con los que vienen despues de el
    for (int i = 0; i < lista.size(); i++) {
        for (int j = i + 1; j < lista.size(); j++) {
            if (lista[i] > lista[j]) {
                inversiones++;
            }
        }
    }
    return inversiones;
}

// 2. Revisa si es posible llegar del tablero inicio al tablero meta
// Regla matematica del 8-Puzzle dice que  ambos deben tener cantidad par o ambos impar de inversiones
bool es_Resoluble(int inicio[3][3], int meta[3][3]) {
    return (contar_Inversiones(inicio) % 2) == (contar_Inversiones(meta) % 2);
}

// Pide al usuario llenar una matriz 3x3 validando que use numeros del 0 al 8 sin repetir
void pedir_Matriz(int matriz[3][3], string titulo) {
    bool usados[9] = {false}; // Lleva el control de que numeros ya se escribieron
    cout << "\nIngresa los numeros del 0 al 8 (sin repetir) para el " << titulo << ":" << endl;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int numero;
            while (true) {
                cout << "Fila " << i << ", Columna " << j << ": ";
                cin >> numero;

                // Validamos que no haya escrito letras, numeros fuera de 0-8, o repetidos
                if (cin.fail() || numero < 0 || numero > 8 || usados[numero]) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "[!] Dato invalido o repetido. Intenta con un numero del 0 al 8 disponible." << endl;
                } else {
                    usados[numero] = true;
                    matriz[i][j] = numero;
                    break;
                }
            }
        }
    }
}

int main() {
    // Tablero inicial por defecto 
    int matriz_inicial[3][3] = {
        {1, 2, 3},
        {4, 0, 6},
        {7, 5, 8}
    };

    // Tablero meta clasico por defecto
    int matriz_meta[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 0}
    };

    int opcion = 0;

    while (true) {
        cout << "\n::::::::::::::::::::::::::::::::::::::" << endl;
        cout << "        JUEGO DEL 8-PUZZLE (A*)          " << endl;
        cout << "::::::::::::::::::::::::::::::::::::::::" << endl;
        cout << "1. Ingresar tablero inicial y meta personalizados" << endl;
        cout << "2. Jugar en Modo Manual (Jugador + Pistas A*)" << endl;
        cout << "3. Jugar en Modo Inteligente (Automatico A*)" << endl;
        cout << "4. Ver tabla de mejores puntajes" << endl;
        cout << "5. Salir" << endl;
        cout << "Elige una opcion: ";
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\n[!] Por favor ingresa un numero del 1 al 5." << endl;
            continue;
        }

        if (opcion == 5) {
            cout << "\n¡Gracias por jugar! Exito en tu exposicion." << endl;
            break;
        }

        if (opcion == 1) {
            pedir_Matriz(matriz_inicial, "Tablero Inicial");
            pedir_Matriz(matriz_meta, "Tablero Meta");

            if (!es_Resoluble(matriz_inicial, matriz_meta)) {
                cout << "\n[ADVERTENCIA] Este tablero NO tiene solucion matematica hacia esa meta." << endl;
                cout << "Configura otro antes de iniciar una partida." << endl;
            } else {
                cout << "\n[OK] Tableros validos y resolubles guardados correctamente." << endl;
            }
        }
        else if (opcion == 2 || opcion == 3) {
            // Revisamos antes de empezar que el tablero si tenga solucion
            if (!es_Resoluble(matriz_inicial, matriz_meta)) {
                cout << "\n[!] Error: La combinacion actual NO tiene solucion." << endl;
                cout << "Usa la opcion 1 para ingresar una combinacion resoluble." << endl;
                continue;
            }

            Modo_de_Juego* juego = nullptr;

            if (opcion == 2) {
                juego = new Modo_manual(matriz_inicial, matriz_meta);
            } else {
                juego = new Modo_Inteligente(matriz_inicial, matriz_meta);
            }

            // Ejecuta el iniciar() correspondiente al modo elegido
            juego->iniciar();

            // Liberamos la memoria usada con new
            delete juego;
        }
        else if (opcion == 4) {
            cout << "\n=== TABLA DE MEJORES PUNTAJES ===" << endl;
            vector<Jugador> ranking = Jugador::get_mejores_puntajes();

            if (ranking.empty()) {
                cout << "Aun no hay puntuaciones guardadas en Puntuaciones.txt." << endl;
            } else {
                for (int i = 0; i < ranking.size(); i++) {
                    cout << (i + 1) << ". " << ranking[i].get_Nombre_del_Jugador()
                         << " - " << ranking[i].get_Puntaje_del_jugador() << " pts" << endl;
                }
            }
        }
        else {
            cout << "\n[!] Opcion no valida. Elige entre 1 y 5." << endl;
        }
    }

    return 0;
}
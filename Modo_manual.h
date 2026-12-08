#pragma once 
#include <iostream>
#include "Modo_de_Juego.h"
#include "Jugador.h"

using namespace std;

class Modo_manual : public Modo_de_Juego
{
private:
    Tablero meta; //es nuestro tablero objetivo al que queremos completar 


public:

// constructor 
    Modo_manual(int matriz_inicial[3][3], int matriz_meta[3][3]) : Modo_de_Juego(matriz_inicial){
        meta = Tablero(matriz_meta);
    }

    void iniciar() override {
        int movimientos = 0;
        char opcion;

        cout << " INICIANDO MODO MANUAL " << endl;

        while (true)
        {
            cout << "Movimientos realizdos: " << movimientos << endl;

            actual_Tablero.imprimir();

            if (actual_Tablero.comparar_Combinacion_del_usuario(meta))
            { //revisamos si ya termino o gano 
                
                cout << "FELICIDADES " << endl;
                cout << "Puzzle completado" << endl;

                string nombre_jugador;

                cout << "Ingresa tu nombre (Solo una palabra) para guardar el puntaje: ";
                cin >> nombre_jugador;

                // mientras menos movimientos mayor puntaje 
                int puntaje_final = 1000 - (movimientos * 10);
                if (puntaje_final < 10) {
                    puntaje_final = 10;
                }

                Jugador ganador(nombre_jugador,puntaje_final);
                ganador.salvar_Datos_en_Archivo();

                cout << "Puntaje de: " << puntaje_final << "pts guardado exitosamente " << endl;
                break;

            }

            //aciones de usuario 
            cout << endl << "CONTROLES: [W] Arriba | [S] Abajo| [A] Izquierda | [D] Derecha " << endl;
            cout << "Ayudas:    [P] Pedir Pista (A*) | [Q] Rendirse y salir" << endl;
            cout << "Elige una opcion" << endl;
            cin >> opcion;

            opcion = tolower(opcion); //para volver mayusculas 

            if (opcion == 'q')
            {
                cout << endl << " Hasta  la protzima " << endl;
                break;
            } else if (opcion == 'p')
            
            {
                cout << endl << "Calculando mejor movimiento..." << endl;
                string solucion = algoritmo_A(meta);

                if (!solucion.empty())
                {
                    cout << "PISTA: presiona ' " << (char)toupper(solucion[0]) << "' " << endl;

                } else {
                    cout << "Solucion NO disponible" << endl;

                }


                
            }else  if (opcion == 'w' || opcion == 'a' || opcion == 's' || opcion == 'd')
            {
                if (actual_Tablero.traducir_letra(opcion))
                {
                    movimientos ++ ;
                } else {
                    cout << " Movimiento invalido: pared encontrada " << endl;
                }
                
            } else {
                cout << " TECLA INVALIDA . Intenta de nuevo" << endl;
            }
            
        }
            
        
        
    }
    
};



#pragma once 
#include <iostream>
#include <thread> //para hacer pausas entre movimientos
#include <chrono> // para el tiempo de la pausa en milisegundos
#include "Modo_de_Juego.h"


using namespace std;

class Modo_Inteligente : public Modo_de_Juego
{
private:
  Tablero meta;
public:

    // mi constructor para la matriz inicial al papa y que guarde la matri zobjetuivo 
    Modo_Inteligente(int matriz_incial[3][3], int matriz_meta[3][3]) : Modo_de_Juego(matriz_incial){
        meta = Tablero(matriz_meta);
    }

    void iniciar() override {
    cout << "INCIANDO MODO INTELIGENTE (ALGORITMO A*) " << endl;
    cout << "TABLERO INICIAL: " << endl;
    actual_Tablero.imprimir();

    // revisamos a ver si ya viene solucionado 
    if(actual_Tablero.comparar_Combinacion_del_usuario(meta)){

        cout << "Tablero ya resuelto desde el inicio " << endl;
        return;
    }

    cout << "Calculando la mejor ruta con A* ..." << endl;
    string solucion = algoritmo_A(meta);

    // si no hay solucion matematica va a devolver 0

    if (solucion.empty())
    {
        cout << "Tablero sin solucion " << endl;
        return;
    }
    
    cout << "Solucion encontrada en " << solucion.length() << "Movimientos" << endl;
    cout << "Seciencia de teclas: " << solucion << endl;

    for (int i = 0; i < solucion.length(); i++)
    {//para mostrar como se va solucionando el tablero y cuantos movimientos son y cuales 
        char tecla = solucion[i];

        // pausa de 700 milisegundos 
        this_thread::sleep_for(chrono::milliseconds(700));

        actual_Tablero.traducir_letra(tecla); //para mover la ficha 

        cout << ":::::::::::::::::::::::::::::::::" << endl;
        cout << "Paso " << (i + 1) << " de " << solucion.length() << endl << "Movimiento" << (char)toupper(tecla) << endl;
        actual_Tablero.imprimir();

    }
    
    cout << "TABLERO TERMINADO EN " << solucion.length() << "PASOS" << endl;

   
}


};
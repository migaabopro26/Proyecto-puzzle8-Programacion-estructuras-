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

    // ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
    // PUENTES PARA LA PARTE GRAFICA (Qt)
    // lo mismo que iniciar() pero en pedacitos: la ventana calcula la solucion
    // y luego va moviendo paso por paso con un QTimer en vez de sleep_for
    // ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

    // regla de las inversiones: si inicio y meta tienen la misma paridad (los dos par o los dos impar)
    // si se puede llegar, si no ni el A* lo resuelve
    bool tiene_Solucion() const {
        return (actual_Tablero.contar_Inversiones() % 2) == (meta.contar_Inversiones() % 2);
    }

    // revisa si el tablero ya viene igual a la meta
    bool ya_Esta_Resuelto() const {
        return actual_Tablero.comparar_Combinacion_del_usuario(meta);
    }

    // le pide al A* toda la secuencia de teclas (w a s d) para llegar a la meta
    string calcular_Solucion(){
        return algoritmo_A(meta);
    }

    // mueve el hueco una vez con la letra de la solucion
    bool hacer_Paso(char tecla){
        return actual_Tablero.traducir_letra(tecla);
    }


};
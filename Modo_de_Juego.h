#pragma once
#include <iostream>
#include <cmath> // libreria para la funcion abs() (valor absoluto)  todo numero negativo lo vuelve positivo
#include <queue> //para la cola de prioridad para algoritmo A* y que el de menor esfuerzo sea prioridad
#include <set> // para usar set string guardar lo que se recorrio y no repetir tableros 
#include <vector> //
#include "Tablero.h" //necesitamos nuestro tablero 


using namespace std;

class Modo_de_Juego //clase papa
{
protected:

    Tablero actual_Tablero;
    
public:
    //  cuando creamos el modo juego (ya sea inteligente o manual )
    // Hacemos nuestro constructor en la que RECIBE nuestra matriz para hacer 
    // el tablero 

// bsucamos un tablero vacio 
    Modo_de_Juego(int matriz_inicial[3][3]) {
        //vamos a meter un objeto (actual tablero) dentro de otro (modo juego)

        actual_Tablero = Tablero(matriz_inicial);
        //metemos los numeros a mi tablero vacio y lo llenamos 

    }

    int distancia_Manhattab(const Tablero& actual_Tablero, const Tablero& matriz_solucionada ){
        // compara donde esta la ficha ahorita y donde deberia estar 

        int distnacia_total = 0; // aqui se suman los pasos que le faltan a cada fichita

       /*1 for*/ for (int fila = 0; fila < 3; fila++)// primeros dos for es para recorrer el tablero actual y agarrar fichas 
        {
         /*2 for*/   for (int columna = 0; columna < 3; columna++) 
            {
                int cuadrito = actual_Tablero.get_Valor(fila,columna); //para ver la coordenada del cuadrito del tablero actual y trabajar con el 
                // como el cero no se toma en cuenta 
                if (cuadrito != 0) //para no agarrar la ficha que tiene cero
                {
            /*3 for*/for (int fila_de_la_meta = 0; fila_de_la_meta< 3; fila_de_la_meta++) //busca la ficha dentro del tablero meta y saber su fila y columna 
                    { //recorre la matriz solucionada
                /*4 for*/ for (int columna_de_la_meta = 0; columna_de_la_meta < 3; columna_de_la_meta++)
                    {
                        if (matriz_solucionada.get_Valor(fila_de_la_meta,columna_de_la_meta) == cuadrito)
                        {//si en la matriz solucionada las coordenadas de la ficha son iguales al de la ficha que se compara con el desordenado 
                            // sumar los pasos verticales y horizontales que faltan 
                            distnacia_total = distnacia_total + abs(fila-fila_de_la_meta) + abs(columna - columna_de_la_meta);
                            // en que fila esta menos en la que deberia estar al igual que las columnas
                            // guardarlo en distancia total los pasos que faltan para poder ganar 
                        }
                        
                    }
                    
                     }
                }
                
            
                
            }
            
        }

        return distnacia_total;
        

    }
    

    virtual ~Modo_de_Juego(){
        //Destructor virtual para poder usar herencia
    }

    // funcion para que modo manual e inteligente creen su funcion de iniciar 
    virtual void iniciar() = 0;


};


struct Nodo
{
    Tablero copia; //para ver el tablero como se ve en el paso actual 
    int costo_real; // cuantos movimientos llevamos desde que se empezo 
    int distancia_de_M; //distancia de manhattan que son los pasos posibles que nos faltan 
    vector<pair<int, int>> pasos; //vector que guarda dos numeros enteros eso  es un pair 
    // entonces es un vector de dos numeros en cada espacio para guardar las coordenadas de los cuadritos que se movieron 
};

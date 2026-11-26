
#pragma once 
#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

class Tablero
{
private:
    // Tablero que sera de 3 x 3
    int matriz[3][3];
    // mi fila con el cero 
    int fila_con_cero;
    // mi columna con cero 
    int columna_con_cero;

public:
    Tablero(int valores[3][3]){ 
    // constructor para crear e inicializar tablero con numeros 
    // y guardar la coordenada por asi decirlo del hueco o del 
    // lugar donde queda el esapcio vacio 

        for (int i = 0; i < 3; i++) //  filas
        {
            for (int j = 0; j < 3; j++) //columnas 
            {
                matriz[i][j] = valores[i][j];
                // matriz en la posicion de i y j es igual a los valores en la posicion i y  j

                if (matriz[i][j]==0) 
                // para saber donde esta el cuadradito vacio
                {
                    fila_con_cero = i;
                    columna_con_cero = j;
                    // y guardar las coordenadas donde esta vacio 
                }
                
            }
            
        }
/*
        MATRIZ 
          _0_1_2 -> columnas = j
         0|1 2 3
filas<-  1|4 5 6
         2|7 8 0
        

*/        
    }

    void imprimir() const {

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (matriz[i][j] == 0)
                {
                    cout << "_ ";

                } else{
                    cout << matriz [i][j] << " ";
                }
                cout << ":::::\n";
            }
            
        }
        
    }
// revisamos el cuadrito que selecciono el jugador que quiere mover 
    bool moverCuadrito(int fila_Cuadrito, int columna_Cuadrito){
    // en esta funcion se confirma si se pudo mover el cuadrito o no 
    // o si fue un movimiento invalido como un clic fuera de la matriz 
    // o un clic en un numero donde no se puede cambiar de posicion como en diagonal y regresa false si es asi 
    
    if (fila_Cuadrito < 0 || fila_Cuadrito > 2 || columna_Cuadrito < 0 || columna_Cuadrito > 2)
    { //revisamos que no salga del tablero es decir que sea solo o 0, o 1 o 2
        return false;
        // significa que exccede digamos el limite de la matriz
        // y es un movimiento invalido entonces no hacemos nada

    }

    bool esta_Arriba = (fila_Cuadrito == fila_con_cero - 1 && columna_Cuadrito == columna_con_cero);
    bool esta_Abajo = (fila_Cuadrito == fila_con_cero + 1 && columna_Cuadrito == columna_con_cero);
    bool esta_Izquierda = (fila_Cuadrito == fila_con_cero && columna_Cuadrito == columna_con_cero - 1);
    bool esta_Derecha = (fila_Cuadrito == fila_con_cero && columna_Cuadrito == columna_con_cero + 1);

    }
    
};


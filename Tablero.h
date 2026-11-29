
#pragma once 
#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <cstdlib>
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

int get_Valor(int fila, int columna) const {

        return matriz[fila][columna];
}

//::::::::::::::::::::::::::::::::::::::::::::::::::::
    // estas funciones nos dicen en que fila y en que columna se enceuntra el cuadrito con cero
    // donde esta el hueco
int get_Fila_con_cero() const {
        return fila_con_cero;
}

int get_columna_con_cero() const {
        return columna_con_cero;
}
// ::::::::::::::::::::::::::::::::::::::::::::::::::::
    void imprimir() const { // solo vamos a imprimir no modificar ningun valor

        for (int i = 0; i < 3; i++)
        {//fors para recorrer nuestra matriz
            for (int j = 0; j < 3; j++)
            {
                if (matriz[i][j] == 0)
                {
                    cout << "_ "; // para imrimir el hueco donde no va ningun numero  

                } else{
                    cout << matriz [i][j] << " "; // si no imrpimir el numero que este 
                }
            }
            cout << "\n";
        }
        
        cout << ":::::\n";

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

    // confirmacion para verificar que el cuadrito que se selecciono esta arriba abajo izquiera o derecha 
    // es decir que a fuerza sea uno de los que estan junto al hueco para ver si es valido que se pueda mover 

    
    bool esta_Arriba = (fila_Cuadrito == fila_con_cero - 1 && columna_Cuadrito == columna_con_cero);
    bool esta_Abajo = (fila_Cuadrito == fila_con_cero + 1 && columna_Cuadrito == columna_con_cero);
    bool esta_Izquierda = (fila_Cuadrito == fila_con_cero && columna_Cuadrito == columna_con_cero - 1);
    bool esta_Derecha = (fila_Cuadrito == fila_con_cero && columna_Cuadrito == columna_con_cero + 1);

    // si cumple cualquiera de las condiciones arriba entonces si se puede mover el fila_Cuadrito

    if (esta_Arriba|| esta_Abajo || esta_Izquierda || esta_Derecha)
    {
        // asignamos el numero que seleccionamos en donde estaba vacio
        matriz[fila_con_cero][columna_con_cero] = matriz[fila_Cuadrito][columna_Cuadrito];
        // y reemplazamos con cero al cuadrito que tenia numero 
        matriz[fila_Cuadrito][columna_Cuadrito] = 0;
        //Actualizar las coordenadas de donde se encuentra el cuadrito vacio 
        fila_con_cero = fila_Cuadrito;
        columna_con_cero = columna_Cuadrito;
        return true;

    } // si no se cumple entonces no hay que mover nada 
    
    return false;

    }
    
void revolver(int numero_de_movimientos = 40){ 
    int movimientos_realizados = 0;
    // funcion para desadorndenar los cuadritos del tablero antes de iniciar 
    //nos sirve para el modo manual 

    // iniciamos con la matriz ordenada y vamos haciendo numero_de_movimientos
    // para desordenarla
    // para garantizar que haga combinaciones que se puedan resolver 
    int mover_Fila[4] = {-1, 1, 0, 0, };
    int mover_columna[4] = {0, 0, -1, 1};

    // fila -1, col 0 -> Va para arriba 
    // fila 1,  col 0 -> Va para abajo 
    // fila 0, col -1 -> Va para la izquierda
    // fila 0, col 1 -> Va para la derecha 


    while (movimientos_realizados < numero_de_movimientos)
    {

        // indicandonos la direccion del movimiento aleatorio 
        int numero_aleatorio = rand() %4; // numero aleatorio del 0 al 3 para la direccion
        // posicion del caudro de al lado que queremos mover 
        int nueva_Fila = fila_con_cero + mover_Fila[numero_aleatorio];
        int nueva_Columna = columna_con_cero + mover_columna[numero_aleatorio];
        
        // verificamos que se movio el cuadrito o no 
        if (moverCuadrito(nueva_Fila, nueva_Columna) == true)
        {
            movimientos_realizados ++;
        }//si no se movio ningun cuadrto no hacer nada 
        
        
    }
    

}//:::::::::::::::::::::::::::::::::::::::::::::::::::

    bool matriz_solucionada() const{ 
        //compara a cada rato si la 
        //matriz que acomoda el jugador es igual a la matriz meta
        // y devuelve si es igual o no 

        int meta[3][3]{ // matriz correcta 

            {1, 2, 3},
            {4, 5, 6},
            {7, 8, 0},

        };

        for (int i = 0; i < 3; i++) //fors para recorrer lasmatrices 
        // e ir comparando si estan bien cuadro por cuadro 
        {
            for (int j = 0; j < 3; j++)
            {
                if (matriz[i][j] != meta[i][j])  
                //si son diferentes automaticamente 
                // retornar que pues no son iguales 
                {
                    return false;
                }
                
            }
            
        }
        
        return true;
        // si resulta que los nueve cuadritos son iguales 
        // entonces el jugador gano y se termina el juego 
    }


    string convertir_A_texto() const {
        string texto = "";

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                texto = texto + to_string(matriz[i][j]);
            }
            
        }
        
        return texto;
    }
};



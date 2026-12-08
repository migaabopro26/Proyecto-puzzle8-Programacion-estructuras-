#pragma once
#include <iostream>
#include <cmath> // libreria para la funcion abs() (valor absoluto)  todo numero negativo lo vuelve positivo
#include <queue> //para la cola de prioridad para algoritmo A* y que el de menor esfuerzo sea prioridad
#include <set> // para usar set string guardar lo que se recorrio y no repetir tableros
#include <vector> //
#include "Tablero.h" //necesitamos nuestro tablero

using namespace std;

struct Nodo // para guardar las jugadas que pueden pasar y cuandos pasos ya llevamos y cuantos faltan
// y que coordenadas se movieron
// y acomodar los de menor pasos
{
    Tablero copia; //para ver el tablero como se ve en el paso actual
    int costo_real; // cuantos movimientos llevamos desde que se empezo
    int distancia_de_M; //distancia de manhattan que son los pasos posibles que nos faltan
    string pasos; //vector que guarda dos numeros enteros eso  es un pair
    // entonces es un vector de dos numeros en cada espacio para guardar las coordenadas de los cuadritos que se movieron

    // comparamos dos nodos uno mas que otro usando operator  para wsaber cual
    // tiene menos pasos para ganar
    bool operator> (const Nodo& nodo_nuevecito) const {
        // pasos que ya hice mas los pasos que me faltan para que me de el esfuerzo total
        return (costo_real + distancia_de_M) > (nodo_nuevecito.costo_real + nodo_nuevecito.distancia_de_M);
    }
    //
};

class Modo_de_Juego //clase papa
{
protected:

    Tablero actual_Tablero;

    string algoritmo_A(Tablero meta){ // da pistas en el modo manual dando la primera letra
        // y /o resuelve todo el juego pero nada mas en el modo inteligente
        // nuestra cola de pririoridad con menos esfuerzo
        priority_queue<Nodo, vector <Nodo>, greater<Nodo>> cola;
        // y donde lo vamos a anotar los tableros que ya se visitaron
        set<string> combinaciones_visitadas;

        // armmos donde este el tablero actual
        Nodo comienzo;
        comienzo.copia = actual_Tablero;
        // abrimos la copia para ver el tablero actual
        comienzo.costo_real = 0;
        // cual es el esfuerzo
        comienzo.distancia_de_M = distancia_Manhattab(actual_Tablero,meta);
        comienzo.pasos = "";

        // metemos el iniciio a la cola
        cola.push(comienzo);
        combinaciones_visitadas.insert(comienzo.copia.convertir_A_texto());

        while (!cola.empty())
        {
            // vemos quien esta hasta adelante
            Nodo actual = cola.top();

            // y sacamos a la que ya vamos a revisar
            cola.pop();

            // el tablero copia que tenemos ahora es el mismo al del meta usando la funcion pcmparar combinacion
            if (actual.copia.comparar_Combinacion_del_usuario(meta))
            {
                return actual.pasos;
            }

            // para probar las teclas
            char teclas[4] =  {'w','a','s','d'};

            // vamos a ir probando una tecla a la vez
            for (int  i = 0; i < 4; i++)
            {
                char tecla_actual = teclas[i];

                Tablero tablero_nuevo = actual.copia;
                // tablero auxiliar para pponer los psoibles movimientos

                if (tablero_nuevo.traducir_letra(tecla_actual))
                {//revisamos si se pudo mover los cuadritos

                    string en_texto = tablero_nuevo.convertir_A_texto();
                    // convertir el tavlero auxiliar a texto para buscar si ya esta esa combinacion

                    if (combinaciones_visitadas.count(en_texto) == 0)
                    { //aqui por si no se ha visitado el tablero o esa combinacion

                        combinaciones_visitadas.insert(en_texto);
                        // y lo guardamos para no olvidar la nueva combinacion

                        // creamos el nuevo nodo para meterlo a la cola y comparamos si costo y distancia y los pasos
                        Nodo siguiente;
                        siguiente.copia = tablero_nuevo;
                        siguiente.costo_real = actual.costo_real + 1;
                        siguiente.distancia_de_M = distancia_Manhattab(tablero_nuevo, meta);
                        siguiente.pasos = actual.pasos + tecla_actual; //y aqui pegamos la letra nueva de la combinacion

                        cola.push(siguiente);
                    }
                }
            }
        }

        return "";
    }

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

    // PUENTE PARA LO GRAFICO: deja que la ventana vea (sin modificar) como va el tablero
    // regresa una referencia constante para no copiarlo y que nadie lo cambie desde afuera
    const Tablero& get_Tablero() const {
        return actual_Tablero;
    }

    virtual ~Modo_de_Juego(){
        //Destructor virtual para poder usar herencia
    }

    // funcion para que modo manual e inteligente creen su funcion de iniciar
    virtual void iniciar() = 0;
};

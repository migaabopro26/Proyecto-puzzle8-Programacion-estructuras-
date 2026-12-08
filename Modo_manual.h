#pragma once 
#include <iostream>
#include "Modo_de_Juego.h"
#include "Jugador.h"

using namespace std;

class Modo_manual : public Modo_de_Juego
{
private:
    Tablero meta; //es nuestro tablero objetivo al que queremos completar

    // para la parte grafica: contadores de la partida (en consola se usa la variable local de iniciar)
    int movimientos_hechos = 0; // cuantas veces movio un cuadrito el jugador
    int pistas_usadas = 0; // cuantas veces pidio ayuda al A*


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

    // ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
    // PUENTES PARA LA PARTE GRAFICA (Qt)
    // son las mismas acciones que hace iniciar() en consola pero separadas en pedacitos
    // para que la ventana las llame cuando el jugador hace clic, en vez de usar cin
    // ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::

    // revuelve el tablero haciendo movimientos validos (asi siempre tiene solucion)
    void revolver_Tablero(int numero_de_movimientos){
        actual_Tablero.revolver(numero_de_movimientos);
    }

    // cuando el jugador hace clic en un cuadrito: si se pudo mover sumamos un movimiento
    bool mover_Con_Clic(int fila, int columna){
        if (actual_Tablero.moverCuadrito(fila, columna))
        {
            movimientos_hechos++;
            return true;
        }
        return false; // clic en un cuadrito que no esta junto al hueco
    }

    // lo mismo pero con las teclas w a s d (mueven el hueco como en consola)
    bool mover_Con_Tecla(char letra){
        if (actual_Tablero.traducir_letra(letra))
        {
            movimientos_hechos++;
            return true;
        }
        return false; // se topo con la pared
    }

    // pide la pista al A* y regresa solo la primera letra del camino
    // si no hay solucion regresa un espacio ' '
    char pedir_Pista(){
        string solucion = algoritmo_A(meta);
        if (solucion.empty())
        {
            return ' ';
        }
        pistas_usadas++;
        return solucion[0];
    }

    // revisa si el tablero ya quedo igual a la meta
    bool ya_Gano() const {
        return actual_Tablero.comparar_Combinacion_del_usuario(meta);
    }

    int get_Movimientos() const { // cuantos movimientos lleva
        return movimientos_hechos;
    }

    int get_Pistas_Usadas() const { // cuantas pistas lleva
        return pistas_usadas;
    }

    // calcula los puntos segun el nivel (reglas del documento de niveles)
    // nivel 1: 100 - movimientos - 5 por pista (minimo 10)
    // nivel 2: 200 - movimientos - 20 por pista - segundos/10 (minimo 20)
    int calcular_Puntaje(int nivel, int segundos) const {
        int puntos = 0;
        if (nivel == 1)
        {
            puntos = 100 - movimientos_hechos - 5 * pistas_usadas;
            if (puntos < 10) {
                puntos = 10;
            }
        } else {
            puntos = 200 - movimientos_hechos - 20 * pistas_usadas - segundos / 10;
            if (puntos < 20) {
                puntos = 20;
            }
        }
        return puntos;
    }
};

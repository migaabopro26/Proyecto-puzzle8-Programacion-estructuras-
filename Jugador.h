#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

class Jugador
{
private:
    string nombre;
    int puntaje;
    
public:

// Constructor del objeto tipo Jugador que recibe el nombre y el puntaje de los jugadores
    Jugador(string nombre_Del_Jugador, int puntaje_Del_Jugador ){

        nombre_Del_Jugador = nombre;
        puntaje_Del_Jugador = puntaje;
    }

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
    int get_Puntaje_del_jugador() const {
// Funcion para acceder al puntaje del jugador que es un dato privado
        return puntaje;
    }
    string get_Nombre_del_Jugador() const {
// Funcion para acceder al nombre del jugador que es un dato privado 
        return nombre;
    }

    void salvar_Datos_en_Archivo() const {

        // vector de tipo jugador que se va a llamar lista de jugadores para juntarlos
        vector<Jugador> lista_de_jugadores;

        // leer jugadores que ya estaban guardados en el archivo 
        ifstream archivo_para_Leer("Puntuaciones.txt");//abriendo el archivo en modo lectura 

        if (archivo_para_Leer.is_open())
        {
            string nombre_que_ya_se_leyo;
            int puntaje_que_ya_se_vio;


            while (archivo_para_Leer >> nombre_que_ya_se_leyo >> puntaje_que_ya_se_vio)
            {// leer renglon por renglon mientras haya datos en el archivo 
                lista_de_jugadores.push_back(Jugador(nombre_que_ya_se_leyo,puntaje_que_ya_se_vio));
                // entonces en la lista de jugadores se meten al final recibiendo el nombre y puntaje que ya se leyo del jugador 
            }
            
            archivo_para_Leer.close(); // y luego cerramos el archivo que vamos a leer 
        }

        // se agrega el nuevo jugador a la lista 
        lista_de_jugadores.push_back(Jugador(nombre,puntaje));
        
        // Abrimos archivo donde se escriben los datos completos 
        ofstream archivo_para_Escribir("Puntuaciones.txt");

        //confirmamos como siempre si se pudo abrir exitosamente el archivo 

        if (archivo_para_Escribir.is_open())
        {
            for (int i = 0; i < lista_de_jugadores.size(); i++) // abrimos archivo y escribimos los nuevos datos 
            {
                archivo_para_Escribir << lista_de_jugadores[i].get_Nombre_del_Jugador() << " " << lista_de_jugadores[i].get_Puntaje_del_jugador() << endl;
            }
               
            archivo_para_Escribir.close();
            // cerramos archivo cuando acabamos 
        } 
    }

    static vector<Jugador> get_mejores_puntajes () { //funcion que modifica el orden de los puntos
        // modificamos los puntajes de mayor a menor de los jugadores 
        vector<Jugador> lista_de_jugadores;
        // en este vector meteremos los puntajes de los jugadores 
        ifstream archivo_para_leer("Puntuaciones.txt");
        // indicamos que archivo vamos a leer

        if (archivo_para_leer.is_open())
        {
            string nombre_que_ya_se_leyo;
            int puntaje_ya_se_vio;

            while (archivo_para_leer >> nombre_que_ya_se_leyo >> puntaje_ya_se_vio)
            {
                lista_de_jugadores.push_back(Jugador(nombre_que_ya_se_leyo,puntaje_ya_se_vio));
            }
            archivo_para_leer.close();
        }
        

        // ordenamos lista de puntajes 

        int total = lista_de_jugadores.size();
        
        for (int i = 0; i < total-1 ; i++) // con metodo de burbuja 
        {
            for (int j = 0; j < total -i -1 ; j++)
            {
                if (lista_de_jugadores[j].get_Puntaje_del_jugador() < lista_de_jugadores[j +1].get_Puntaje_del_jugador())
                {//si el puntaje del jugador actual [j] es menor al siguiente [j +1] los reemplazamos uno con el otro 
                    Jugador temporal = lista_de_jugadores[j]; // creamos un jugador temporal que tiene los valores de la lista de jugadores en la posicion j
                    lista_de_jugadores[j] = lista_de_jugadores[j+1];
                    lista_de_jugadores[j+1]= temporal;
                }
                
            }
            
        }
        

        return lista_de_jugadores;
    }
};


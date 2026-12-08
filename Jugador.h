#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <ctime> // para sacar la fecha de hoy

using namespace std;

class Jugador
{
private:
    string nombre;
    int puntaje;
    string fecha; // dia en que jugo por ultima vez (dd/mm/aaaa)
    
public:

// Constructor del objeto tipo Jugador que recibe el nombre y el puntaje de los jugadores
    // la fecha es opcional: si no la mandan se pone la de hoy
    Jugador(string nombre_Del_Jugador, int puntaje_Del_Jugador, string fecha_Del_Juego = fecha_De_Hoy() ){

        nombre = nombre_Del_Jugador;
        puntaje = puntaje_Del_Jugador;
        fecha = fecha_Del_Juego;
    }

    // regresa la fecha de hoy como texto dd/mm/aaaa (sin espacios para poder leerla con >>)
    static string fecha_De_Hoy(){
        time_t ahora = time(0); // segundos desde 1970
        tm* partes = localtime(&ahora); // lo partimos en dia, mes, anio...
        char texto[11]; // "07/12/2026" son 10 letras + el fin de cadena
        strftime(texto, sizeof(texto), "%d/%m/%Y", partes);
        return string(texto);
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
    string get_Fecha() const {
// Funcion para acceder a la fecha del jugador que es un dato privado
        return fecha;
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
            string fecha_que_ya_se_leyo;


            while (archivo_para_Leer >> nombre_que_ya_se_leyo >> puntaje_que_ya_se_vio >> fecha_que_ya_se_leyo)
            {// leer renglon por renglon mientras haya datos en el archivo 
                lista_de_jugadores.push_back(Jugador(nombre_que_ya_se_leyo,puntaje_que_ya_se_vio,fecha_que_ya_se_leyo));
                // entonces en la lista de jugadores se meten al final recibiendo el nombre y puntaje que ya se leyo del jugador 
            }
            
            archivo_para_Leer.close(); // y luego cerramos el archivo que vamos a leer 
        }

        // buscamos si el alias ya estaba: si si, le sumamos los puntos nuevos y actualizamos la fecha
        bool ya_existia = false;
        for (int i = 0; i < lista_de_jugadores.size(); i++)
        {
            if (lista_de_jugadores[i].get_Nombre_del_Jugador() == nombre)
            {
                lista_de_jugadores[i] = Jugador(nombre, lista_de_jugadores[i].get_Puntaje_del_jugador() + puntaje, fecha);
                ya_existia = true;
            }
        }

        // si es nuevo se agrega el jugador al final de la lista 
        if (!ya_existia)
        {
            lista_de_jugadores.push_back(Jugador(nombre,puntaje,fecha));
        }
        
        // Abrimos archivo donde se escriben los datos completos 
        ofstream archivo_para_Escribir("Puntuaciones.txt");

        //confirmamos como siempre si se pudo abrir exitosamente el archivo 

        if (archivo_para_Escribir.is_open())
        {
            for (int i = 0; i < lista_de_jugadores.size(); i++) // abrimos archivo y escribimos los nuevos datos 
            {
                archivo_para_Escribir << lista_de_jugadores[i].get_Nombre_del_Jugador() << " " << lista_de_jugadores[i].get_Puntaje_del_jugador() << " " << lista_de_jugadores[i].get_Fecha() << endl;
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
            string fecha_ya_se_leyo;

            while (archivo_para_leer >> nombre_que_ya_se_leyo >> puntaje_ya_se_vio >> fecha_ya_se_leyo)
            {
                lista_de_jugadores.push_back(Jugador(nombre_que_ya_se_leyo,puntaje_ya_se_vio,fecha_ya_se_leyo));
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


#pragma once
#include <QSoundEffect>
#include <QUrl>
#include <QString>
#include <QObject>

using namespace std;

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// Sonidos: guarda los efectos cortitos (.wav) ya cargados para que suenen al instante
// la ventana principal crea UNO solo y se lo pasa a cada pantalla (asi no hay variables globales)
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class Sonidos
{
private:
    QSoundEffect clic; // cuando se mueve un cuadrito
    QSoundEffect error; // cuando el movimiento no se puede
    QSoundEffect pista; // cuando el A* da una pista
    QSoundEffect ganar; // cuando se arma el puzzle
    QSoundEffect boton; // cuando se pica un boton del menu
    bool activados = true; // por si el jugador los quiere apagar

    // carga un archivo de los recursos (qrc) en un efecto y le pone volumen
    void cargar(QSoundEffect& efecto, const QString& archivo){
        efecto.setSource(QUrl("qrc:/sonidos/" + archivo));
        efecto.setVolume(0.6);
    }

    // toca un efecto solo si los sonidos estan prendidos
    void tocar(QSoundEffect& efecto){
        if (activados)
        {
            efecto.play();
        }
    }

public:
    Sonidos(){
        cargar(clic, "clic.wav");
        cargar(error, "error.wav");
        cargar(pista, "pista.wav");
        cargar(ganar, "ganar.wav");
        cargar(boton, "boton.wav");
    }

    // funciones cortitas para que las pantallas solo digan sonidos->tocar_Clic() etc.
    void tocar_Clic() { tocar(clic); }
    void tocar_Error() { tocar(error); }
    void tocar_Pista() { tocar(pista); }
    void tocar_Ganar() { tocar(ganar); }
    void tocar_Boton() { tocar(boton); }

    // prende o apaga todos los sonidos y regresa como quedaron
    bool prender_Apagar(){
        activados = !activados;
        return activados;
    }
};

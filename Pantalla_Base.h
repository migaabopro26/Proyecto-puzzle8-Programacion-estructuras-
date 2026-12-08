#pragma once
#include <QWidget>
#include <QPixmap>
#include <QPainter>
#include <QString>
#include "Estilo_Cutie.h"
#include "Sonidos.h"
#include "Boton_Imagen.h"

using namespace std;

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// Pantalla_Base: clase PAPA de todas las pantallas (inicio, menu, manual, inteligente...)
// igual que Modo_de_Juego es papa de Modo_manual y Modo_Inteligente
// - todas tienen un fondo (imagen del diseño)
// - todas pueden pedir cambiar de pantalla con la señal ir_A
// - al_Entrar() es VIRTUAL: cada hija decide que hacer cuando aparece (polimorfismo)
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class Pantalla_Base : public QWidget
{
    Q_OBJECT

protected:
    QPixmap fondo; // la imagen de fondo ya escalada al tamaño de la ventana
    Sonidos* sonidos; // los efectos de sonido (los crea la ventana principal, aqui solo los usamos)

    // crea el boton chiquito de "MENU" arriba a la izquierda para regresar
    Boton_Imagen* crear_Boton_Regresar(){
        QPixmap imagen_menu = Estilo_Cutie::recortar(":/5.png", QRect(266, 125, 1388, 749)); // 5.png = MENU
        Boton_Imagen* regresar = new Boton_Imagen(imagen_menu, 58, this);
        regresar->move(22, 16);
        connect(regresar, &Boton_Imagen::clic, this, [this](){
            sonidos->tocar_Boton();
            emit ir_A(MENU);
        });
        return regresar;
    }

public:
    // numeritos para cada pantalla (el orden en que se meten a la ventana principal)
    enum Pantallas { INICIO = 0, MENU, MANUAL, INTELIGENTE, SCORE, AYUDA, GANAR };

    Pantalla_Base(const QString& ruta_del_fondo, Sonidos* los_sonidos, QWidget* padre = nullptr) : QWidget(padre){
        sonidos = los_sonidos;
        setFixedSize(Estilo_Cutie::ANCHO, Estilo_Cutie::ALTO);
        // escalamos el fondo UNA vez aqui (y no cada vez que se dibuja) para que sea rapido
        fondo = QPixmap(ruta_del_fondo).scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    }

    virtual ~Pantalla_Base(){
        // destructor virtual por la herencia (como en Modo_de_Juego)
    }

    // se llama cada vez que la pantalla aparece; las hijas lo sobreescriben si necesitan
    virtual void al_Entrar(){
        // por defecto no hace nada
    }

    // se llama cuando la pantalla se va (por ejemplo para pausar relojes)
    virtual void al_Salir(){
        // por defecto no hace nada
    }

signals:
    void ir_A(int pantalla); // pide a la ventana principal que cambie a otra pantalla

protected:
    // dibuja el fondo (las esquinas de las imagenes son transparentes y redonditas)
    void paintEvent(QPaintEvent*) override {
        QPainter pintor(this);
        pintor.drawPixmap(0, 0, fondo);
    }
};

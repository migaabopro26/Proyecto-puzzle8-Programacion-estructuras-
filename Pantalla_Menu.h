#pragma once
#include <QPropertyAnimation>
#include <QTimer>
#include "Pantalla_Base.h"

using namespace std;

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// Pantalla_Menu: el titulo MENU arriba y los botones-imagen del diseño:
// MODO MANUAL, MODO INTELIGENTE, SCORE GLOBAL, AYUDA y SALIR
// cada vez que entras los botones "caen" suavecito uno tras otro
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class Pantalla_Menu : public Pantalla_Base
{
    Q_OBJECT

private:
    Boton_Imagen* botones[5]; // manual, inteligente, score, ayuda, salir
    QLabel* texto_jugador; // "Jugando como: ..."
    QPoint lugares[5]; // donde se queda cada boton

    // crea un boton-imagen, lo pone en su lugar y conecta que pasa al picarle
    Boton_Imagen* crear_Opcion(int indice, const QString& imagen, const QRect& recorte, int alto, int destino){
        Boton_Imagen* boton = new Boton_Imagen(Estilo_Cutie::recortar(imagen, recorte), alto, this);
        botones[indice] = boton;
        connect(boton, &Boton_Imagen::clic, this, [this, destino](){
            sonidos->tocar_Boton();
            emit ir_A(destino); // destino -1 significa SALIR
        });
        return boton;
    }

public:
    Pantalla_Menu(Sonidos* los_sonidos, QWidget* padre = nullptr) : Pantalla_Base(":/FONDO.png", los_sonidos, padre){
        // titulo MENU (5.png), no es boton, es solo imagen
        QLabel* titulo = new QLabel(this);
        titulo->setPixmap(Estilo_Cutie::recortar(":/5.png", QRect(266, 125, 1388, 749))
                              .scaledToHeight(130, Qt::SmoothTransformation));
        titulo->adjustSize();
        titulo->move((width() - titulo->width()) / 2, 28);

        // fila de arriba: los 3 botones grandes (9 = MODO MANUAL, 10 = MODO INTELIGENTE, 11 = SCORE GLOBAL)
        crear_Opcion(0, ":/9.png", QRect(365, 130, 1190, 842), 150, MANUAL);
        crear_Opcion(1, ":/10.png", QRect(154, 130, 1585, 842), 150, INTELIGENTE);
        crear_Opcion(2, ":/11.png", QRect(365, 130, 1190, 842), 150, SCORE);
        // fila de abajo: AYUDA (7.png) y SALIR (6.png) mas chiquitos
        crear_Opcion(3, ":/7.png", QRect(79, 233, 1762, 641), 78, AYUDA);
        crear_Opcion(4, ":/6.png", QRect(365, 236, 1190, 638), 78, -1);

        // acomodamos la fila de arriba centrada con 34 px entre botones
        int espacio = 34;
        int ancho_fila = botones[0]->width() + botones[1]->width() + botones[2]->width() + 2 * espacio;
        int x = (width() - ancho_fila) / 2;
        for (int i = 0; i < 3; i++)
        {
            lugares[i] = QPoint(x, 205);
            x = x + botones[i]->width() + espacio;
        }
        // y la fila de abajo
        int ancho_abajo = botones[3]->width() + botones[4]->width() + 70;
        lugares[3] = QPoint((width() - ancho_abajo) / 2, 445);
        lugares[4] = QPoint(lugares[3].x() + botones[3]->width() + 70, 445);

        for (int i = 0; i < 5; i++)
        {
            botones[i]->move(lugares[i]);
        }

        // abajo: quien esta jugando y un botoncito para cambiar de jugador (regresa a REGISTRATE)
        texto_jugador = Estilo_Cutie::crear_Texto("", this, 20);
        texto_jugador->setAlignment(Qt::AlignCenter);
        texto_jugador->setGeometry(0, 568, width(), 34);
        QPushButton* boton_cambiar = Estilo_Cutie::crear_Boton("cambiar jugador", this, 14);
        boton_cambiar->setStyleSheet(Estilo_Cutie::estilo_Boton().replace("border-radius: 21px", "border-radius: 17px"));
        boton_cambiar->setFixedHeight(36); // chiquito y redondito
        boton_cambiar->adjustSize();
        boton_cambiar->move((width() - boton_cambiar->width()) / 2, 608);
        connect(boton_cambiar, &QPushButton::clicked, this, [this](){
            sonidos->tocar_Boton();
            emit ir_A(INICIO);
        });
    }

    // la ventana nos dice quien se registro
    void set_Jugador(const QString& alias){
        texto_jugador->setText("Jugando como: " + alias + "  ✿");
    }

    // cada vez que entramos al menu: los botones bajan desde un poquito arriba, uno por uno
    void al_Entrar() override {
        for (int i = 0; i < 5; i++)
        {
            Boton_Imagen* boton = botones[i];
            QPoint destino = lugares[i];
            boton->move(destino + QPoint(0, -18));
            QTimer::singleShot(60 * i, boton, [boton, destino](){
                QPropertyAnimation* caer = new QPropertyAnimation(boton, "pos", boton);
                caer->setDuration(420);
                caer->setStartValue(destino + QPoint(0, -18));
                caer->setEndValue(destino);
                caer->setEasingCurve(QEasingCurve::OutBack); // rebotito
                caer->start(QAbstractAnimation::DeleteWhenStopped);
            });
        }
    }
};

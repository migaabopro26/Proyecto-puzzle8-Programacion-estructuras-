#pragma once
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QVariantAnimation>
#include <QTimer>
#include <QPainter>
#include <QPainterPath>
#include <vector>
#include <cstdlib>
#include <cmath>
#include "Pantalla_Base.h"
#include "Jugador.h"

using namespace std;

// un petalito que cae en la pantalla de felicidades (solo es dibujo)
struct Petalo
{
    double x, y; // donde esta
    double velocidad; // que tan rapido cae
    double tamano; // que tan grande es
    double giro; // cuanto esta girado
    double velocidad_giro; // que tan rapido gira
    double balanceo; // para que se mueva de lado a lado como hojita
    QColor color;
};

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// Pantalla_Ganar: el fondo de ¡CONGRATULATIONS! con petalitos cayendo,
// los puntos contando del 0 hasta el total, y se guardan solos a nombre del jugador registrado
// el guardado lo hace la clase Jugador (archivo Puntuaciones.txt)
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class Pantalla_Ganar : public Pantalla_Base
{
    Q_OBJECT

private:
    vector<Petalo> petalos; // todos los petalitos
    QTimer* animador; // mueve los petalitos ~33 veces por segundo
    QLabel* texto_resumen; // "Nivel 2 · 23 movimientos · 01:12"
    QLabel* texto_puntos; // "+154 puntos"
    QLabel* texto_guardado; // "Guardado a nombre de ..."
    QString jugador_actual = ""; // el alias con el que se registro al principio
    int puntos = 0; // puntos de la partida que se acaba de ganar
    bool ya_guardo = false; // para no guardar dos veces la misma partida

    // crea un petalito arriba de la pantalla en un lugar al azar
    Petalo petalo_Nuevo(bool en_cualquier_altura){
        QColor colores[4] = {QColor(255, 255, 255, 210), QColor(255, 190, 215, 220),
                             QColor(249, 207, 125, 220), QColor(214, 170, 240, 220)};
        Petalo p;
        p.x = rand() % width();
        p.y = en_cualquier_altura ? rand() % height() : -20 - rand() % 60;
        p.velocidad = 1.0 + (rand() % 100) / 50.0; // entre 1 y 3 px por cuadro
        p.tamano = 6 + rand() % 8;
        p.giro = rand() % 360;
        p.velocidad_giro = -3 + rand() % 7;
        p.balanceo = rand() % 628 / 100.0;
        p.color = colores[rand() % 4];
        return p;
    }

    // un cuadro de la animacion: cada petalito baja, gira y se balancea
    void mover_Petalos(){
        for (int i = 0; i < petalos.size(); i++)
        {
            petalos[i].y += petalos[i].velocidad;
            petalos[i].balanceo += 0.05;
            petalos[i].x += sin(petalos[i].balanceo) * 0.8;
            petalos[i].giro += petalos[i].velocidad_giro;
            if (petalos[i].y > height() + 20) // si ya se salio por abajo, que vuelva a salir arriba
            {
                petalos[i] = petalo_Nuevo(false);
            }
        }
        update(); // volver a dibujar
    }

    // guarda los puntos a nombre del jugador registrado con la clase Jugador
    void guardar(){
        if (ya_guardo || jugador_actual.isEmpty())
        {
            return;
        }
        Jugador ganador(jugador_actual.toStdString(), puntos); // la fecha la pone sola (hoy)
        ganador.salvar_Datos_en_Archivo(); // como el alias ya existe le SUMA los puntos
        ya_guardo = true;
        texto_guardado->setText("♥ Se guardaron a nombre de " + jugador_actual);
    }

public:
    Pantalla_Ganar(Sonidos* los_sonidos, QWidget* padre = nullptr) : Pantalla_Base(":/ganar.png", los_sonidos, padre){
        // panel de abajo (debajo del ¡CONGRATULATIONS!)
        QFrame* panel = new QFrame(this);
        panel->setObjectName("panel");
        panel->setStyleSheet("#panel {" + Estilo_Cutie::estilo_Panel() + "}");
        panel->setGeometry(270, 452, 660, 200);
        QVBoxLayout* columna = new QVBoxLayout(panel);
        columna->setContentsMargins(26, 12, 26, 14);
        columna->setSpacing(6);

        QHBoxLayout* fila_resumen = new QHBoxLayout();
        texto_resumen = Estilo_Cutie::crear_Texto("", panel, 17, false);
        texto_puntos = Estilo_Cutie::crear_Texto("", panel, 30);
        texto_puntos->setStyleSheet("color: #fff3b0; background: transparent; border: none;");
        fila_resumen->addWidget(texto_resumen, 1);
        fila_resumen->addWidget(texto_puntos);
        columna->addLayout(fila_resumen);

        texto_guardado = Estilo_Cutie::crear_Texto("", panel, 19, false);
        texto_guardado->setAlignment(Qt::AlignCenter);
        columna->addWidget(texto_guardado);

        QHBoxLayout* fila_otros = new QHBoxLayout();
        QPushButton* boton_score = Estilo_Cutie::crear_Boton("Ver score  ♛", panel, 17);
        QPushButton* boton_otra = Estilo_Cutie::crear_Boton("Jugar otra vez", panel, 17);
        QPushButton* boton_menu = Estilo_Cutie::crear_Boton("Menú", panel, 17);
        fila_otros->addStretch();
        fila_otros->addWidget(boton_score);
        fila_otros->addWidget(boton_otra);
        fila_otros->addWidget(boton_menu);
        fila_otros->addStretch();
        columna->addLayout(fila_otros);
        connect(boton_score, &QPushButton::clicked, this, [this](){
            sonidos->tocar_Boton();
            emit ir_A(SCORE);
        });
        connect(boton_otra, &QPushButton::clicked, this, [this](){
            sonidos->tocar_Boton();
            emit ir_A(MANUAL);
        });
        connect(boton_menu, &QPushButton::clicked, this, [this](){
            sonidos->tocar_Boton();
            emit ir_A(MENU);
        });

        animador = new QTimer(this);
        connect(animador, &QTimer::timeout, this, &Pantalla_Ganar::mover_Petalos);
    }

    // la ventana nos dice quien se registro al principio
    void set_Jugador(const QString& alias){
        jugador_actual = alias;
    }

    // la ventana le manda los datos de la partida antes de mostrar esta pantalla
    void preparar(int puntos_ganados, int movimientos, int segundos, int nivel, int pistas){
        puntos = puntos_ganados;
        ya_guardo = false;
        texto_guardado->setText("");
        QString tiempo = QString("%1:%2").arg(segundos / 60, 2, 10, QChar('0')).arg(segundos % 60, 2, 10, QChar('0'));
        texto_resumen->setText(QString("Nivel %1 · %2 movimientos · %3 · %4 pista%5")
                                   .arg(nivel).arg(movimientos).arg(tiempo).arg(pistas).arg(pistas == 1 ? "" : "s"));
        texto_puntos->setText("+0");
    }

    // al entrar: salen los petalitos y los puntos cuentan del 0 al total
    void al_Entrar() override {
        petalos.clear();
        for (int i = 0; i < 45; i++)
        {
            petalos.push_back(petalo_Nuevo(true));
        }
        animador->start(30);

        QVariantAnimation* contar = new QVariantAnimation(this);
        contar->setDuration(1100);
        contar->setStartValue(0);
        contar->setEndValue(puntos);
        contar->setEasingCurve(QEasingCurve::OutCubic);
        connect(contar, &QVariantAnimation::valueChanged, this, [this](const QVariant& valor){
            texto_puntos->setText(QString("+%1 pts").arg(valor.toInt()));
        });
        contar->start(QAbstractAnimation::DeleteWhenStopped);
        guardar(); // se guarda solito, ya sabemos quien es
    }

    // al salir apagamos la animacion para no gastar compu
    void al_Salir() override {
        animador->stop();
    }

protected:
    // fondo + petalitos (cada uno es una elipse girada)
    void paintEvent(QPaintEvent* evento) override {
        Pantalla_Base::paintEvent(evento); // primero el fondo (lo dibuja el papa)
        QPainter pintor(this);
        pintor.setRenderHint(QPainter::Antialiasing);
        pintor.setPen(Qt::NoPen);
        for (int i = 0; i < petalos.size(); i++)
        {
            pintor.save(); // guardamos como estaba el pintor
            pintor.translate(petalos[i].x, petalos[i].y);
            pintor.rotate(petalos[i].giro);
            pintor.setBrush(petalos[i].color);
            pintor.drawEllipse(QRectF(-petalos[i].tamano, -petalos[i].tamano / 2, petalos[i].tamano * 2, petalos[i].tamano));
            pintor.restore(); // y lo regresamos
        }
    }
};

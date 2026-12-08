#pragma once
#include <QWidget>
#include <QLabel>
#include <QPixmap>
#include <QPainter>
#include <QMouseEvent>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QTimer>
#include "Tablero.h"
#include "Estilo_Cutie.h"

using namespace std;

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// Tablero_Grafico: es el DIBUJO del tablero (la logica sigue siendo la clase Tablero de Nancy)
// - recorta los 8 cuadritos de cuadritos.png
// - los acomoda segun lo que tenga un Tablero
// - los mueve con animacion cuando cambian de lugar
// - avisa con una señal en que fila y columna hizo clic el jugador
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class Tablero_Grafico : public QWidget
{
    Q_OBJECT

private:
    QLabel* fichas[9]; // fichas[1] es el cuadrito 1 ... fichas[8] el 8 (la [0] no se usa, es el hueco)
    QLabel* brillo; // marco brillante para señalar la pista
    int tamano_ficha; // lo que mide cada cuadrito
    int separacion; // espacio entre cuadritos
    int margen; // espacio entre el borde del panel y los cuadritos
    bool se_puede_tocar = true; // para bloquear clics mientras se revuelve o se resuelve solo

    // en que lugar (pixeles) va el cuadrito que esta en fila, columna
    QPoint posicion_De(int fila, int columna) const {
        return QPoint(margen + columna * (tamano_ficha + separacion), margen + fila * (tamano_ficha + separacion));
    }

    // en que rectangulo de cuadritos.png esta dibujado cada numero
    // (en la imagen estan acomodados 1 2 3 / 4 _ 5 / 6 7 8, cada uno de 324 px con 20 px de espacio)
    static QRect recorte_Del_Numero(int numero){
        int fila_en_imagen[9] = {0, 0, 0, 0, 1, 1, 2, 2, 2};
        int columna_en_imagen[9] = {0, 0, 1, 2, 0, 2, 0, 1, 2};
        return QRect(454 + columna_en_imagen[numero] * 344, 34 + fila_en_imagen[numero] * 344, 324, 324);
    }

public:
    Tablero_Grafico(int tamano_de_ficha, QWidget* padre = nullptr) : QWidget(padre){
        tamano_ficha = tamano_de_ficha;
        separacion = tamano_de_ficha / 12;
        margen = tamano_de_ficha / 8;
        int lado = 2 * margen + 3 * tamano_ficha + 2 * separacion; // lo que mide todo el tablero
        setFixedSize(lado, lado);
        setCursor(Qt::PointingHandCursor);

        QPixmap hoja(":/cuadritos.png"); // la imagen con los 8 cuadritos juntos
        fichas[0] = nullptr; // el hueco no tiene dibujo
        for (int numero = 1; numero <= 8; numero++)
        {
            // recortamos SOLO el pedazo de ese numero y lo hacemos del tamaño de la ficha
            QPixmap pedazo = hoja.copy(recorte_Del_Numero(numero))
                                 .scaled(tamano_ficha, tamano_ficha, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            fichas[numero] = new QLabel(this);
            fichas[numero]->setPixmap(pedazo);
            fichas[numero]->setFixedSize(tamano_ficha, tamano_ficha);
            fichas[numero]->setAttribute(Qt::WA_TransparentForMouseEvents); // el clic lo recibe el tablero, no la ficha
        }

        // marco amarillito para la pista (se pega a la ficha que hay que mover)
        brillo = new QLabel(this);
        brillo->setFixedSize(tamano_ficha, tamano_ficha);
        brillo->setStyleSheet(QString("border: %1px solid rgb(255,226,80); border-radius: %2px;"
                                      "background: rgba(255,244,170,120);").arg(tamano_ficha / 18 + 3).arg(tamano_ficha / 5));
        brillo->setAttribute(Qt::WA_TransparentForMouseEvents);
        brillo->hide();
    }

    // acomoda los cuadritos como esten en el Tablero; si animado es true se deslizan
    void dibujar(const Tablero& tablero, bool animado){
        for (int fila = 0; fila < 3; fila++)
        {
            for (int columna = 0; columna < 3; columna++)
            {
                int numero = tablero.get_Valor(fila, columna);
                if (numero == 0) // el hueco no se dibuja
                {
                    continue;
                }
                QPoint destino = posicion_De(fila, columna);
                QLabel* ficha = fichas[numero];
                if (animado && ficha->pos() != destino)
                {
                    // animacion de deslizar de donde esta a donde debe estar
                    QPropertyAnimation* deslizar = new QPropertyAnimation(ficha, "pos", ficha);
                    deslizar->setDuration(150);
                    deslizar->setStartValue(ficha->pos());
                    deslizar->setEndValue(destino);
                    deslizar->setEasingCurve(QEasingCurve::OutCubic); // empieza rapido y frena suave
                    deslizar->start(QAbstractAnimation::DeleteWhenStopped); // se borra sola al terminar
                } else {
                    ficha->move(destino);
                }
            }
        }
    }

    // pone el marco brillante en el cuadrito "numero" y lo hace parpadear suave
    void resaltar(int numero){
        if (numero < 1 || numero > 8)
        {
            return;
        }
        brillo->setParent(fichas[numero]); // lo pegamos a la ficha para que se mueva con ella
        brillo->move(0, 0);
        brillo->show();
        brillo->raise();

        QGraphicsOpacityEffect* opacidad = new QGraphicsOpacityEffect(brillo);
        brillo->setGraphicsEffect(opacidad);
        QPropertyAnimation* parpadeo = new QPropertyAnimation(opacidad, "opacity", brillo);
        parpadeo->setDuration(700);
        parpadeo->setKeyValueAt(0.0, 1.0); // al inicio se ve
        parpadeo->setKeyValueAt(0.5, 0.35); // a la mitad se ve menos
        parpadeo->setKeyValueAt(1.0, 1.0); // y regresa
        parpadeo->setLoopCount(4); // 4 parpadeos
        connect(parpadeo, &QPropertyAnimation::finished, brillo, &QLabel::hide);
        parpadeo->start(QAbstractAnimation::DeleteWhenStopped);
    }

    // quita el marco de pista (por ejemplo cuando el jugador ya se movio)
    void quitar_Resaltado(){
        brillo->hide();
    }

    // sacudida chiquita de "no se puede" en el cuadrito que se pico
    void sacudir(int numero){
        if (numero < 1 || numero > 8)
        {
            return;
        }
        QLabel* ficha = fichas[numero];
        QPoint inicio = ficha->pos();
        QPropertyAnimation* sacudida = new QPropertyAnimation(ficha, "pos", ficha);
        sacudida->setDuration(260);
        sacudida->setKeyValueAt(0.0, inicio);
        sacudida->setKeyValueAt(0.2, inicio + QPoint(-7, 0));
        sacudida->setKeyValueAt(0.5, inicio + QPoint(6, 0));
        sacudida->setKeyValueAt(0.8, inicio + QPoint(-3, 0));
        sacudida->setKeyValueAt(1.0, inicio);
        sacudida->start(QAbstractAnimation::DeleteWhenStopped);
    }

    // festejo: cada cuadrito da un brinquito, uno tras otro
    void festejar(){
        for (int numero = 1; numero <= 8; numero++)
        {
            QLabel* ficha = fichas[numero];
            // esperamos un poquito distinto para cada ficha y luego brinca
            QTimer::singleShot(numero * 70, ficha, [ficha](){
                QPoint inicio = ficha->pos();
                QPropertyAnimation* brinco = new QPropertyAnimation(ficha, "pos", ficha);
                brinco->setDuration(360);
                brinco->setKeyValueAt(0.0, inicio);
                brinco->setKeyValueAt(0.4, inicio + QPoint(0, -16));
                brinco->setKeyValueAt(1.0, inicio);
                brinco->setEasingCurve(QEasingCurve::OutQuad);
                brinco->start(QAbstractAnimation::DeleteWhenStopped);
            });
        }
    }

    // bloquea o desbloquea los clics del jugador
    void set_Se_Puede_Tocar(bool valor){
        se_puede_tocar = valor;
        setCursor(valor ? Qt::PointingHandCursor : Qt::ArrowCursor);
    }

signals:
    void clic_En_Casilla(int fila, int columna); // en que casilla pico el jugador

protected:
    // convertimos el pixel del clic a fila y columna del tablero
    void mousePressEvent(QMouseEvent* evento) override {
        if (!se_puede_tocar || evento->button() != Qt::LeftButton)
        {
            return;
        }
        QPoint punto = evento->position().toPoint() - QPoint(margen, margen); // quitamos el margen
        if (punto.x() < 0 || punto.y() < 0)
        {
            return; // pico en el borde
        }
        int columna = punto.x() / (tamano_ficha + separacion);
        int fila = punto.y() / (tamano_ficha + separacion);
        if (fila <= 2 && columna <= 2)
        {
            emit clic_En_Casilla(fila, columna); // la pantalla decide que hacer (le pregunta al Modo_manual)
        }
    }

    // dibujamos el "panel de cristal" detras de los cuadritos
    void paintEvent(QPaintEvent*) override {
        QPainter pintor(this);
        pintor.setRenderHint(QPainter::Antialiasing);
        pintor.setPen(QPen(QColor(255, 255, 255, 130), 2));
        pintor.setBrush(QColor(255, 255, 255, 40));
        pintor.drawRoundedRect(rect().adjusted(1, 1, -1, -1), margen * 2, margen * 2);
    }
};

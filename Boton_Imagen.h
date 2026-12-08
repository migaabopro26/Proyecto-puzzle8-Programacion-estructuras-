#pragma once
#include <QWidget>
#include <QPixmap>
#include <QPainter>
#include <QVariantAnimation>
#include <QMouseEvent>
#include <QEnterEvent>
#include <QEasingCurve>
#include "Estilo_Cutie.h"

using namespace std;

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// Boton_Imagen: boton hecho con una de las imagenes de texto del diseño (INICIO, MENU, SALIR...)
// cuando pasas el mouse se hace un poquito mas grande (animacion) y al picarle se "aplasta"
// hereda de QWidget y nosotros mismos lo dibujamos en paintEvent
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class Boton_Imagen : public QWidget
{
    Q_OBJECT // necesario para poder tener señales (signals) propias

private:
    QPixmap imagen; // la imagen ya recortada y escalada
    QSize tamano_normal; // lo que mide la imagen sin crecer
    double escala_actual = 1.0; // 1.0 normal, 1.1 cuando pasa el mouse, 0.93 al picar
    QVariantAnimation* animacion; // anima el numero de la escala poco a poco

    // arranca la animacion desde la escala actual hasta la que pidamos
    void animar_A(double escala_final){
        animacion->stop();
        animacion->setStartValue(escala_actual);
        animacion->setEndValue(escala_final);
        animacion->start();
    }

public:
    // recibe la imagen recortada y el alto que queremos que tenga el boton
    Boton_Imagen(const QPixmap& imagen_original, int alto, QWidget* padre = nullptr) : QWidget(padre){
        int ancho = imagen_original.width() * alto / imagen_original.height(); // misma proporcion
        tamano_normal = QSize(ancho, alto);
        // la guardamos un poco mas grande (x1.15) para que al crecer no se vea pixeleada
        imagen = imagen_original.scaled(tamano_normal * 1.15, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        setFixedSize(tamano_normal * 1.15); // dejamos espacio extra para que pueda crecer
        setCursor(Qt::PointingHandCursor); // manita
        Estilo_Cutie::poner_Sombra(this, 16, QColor(70, 20, 110, 140)); // sombrita para que se lea sobre el fondo

        animacion = new QVariantAnimation(this);
        animacion->setDuration(180);
        animacion->setEasingCurve(QEasingCurve::OutBack); // rebotito al final
        // cada vez que cambia el valor guardamos la escala y volvemos a dibujar
        connect(animacion, &QVariantAnimation::valueChanged, this, [this](const QVariant& valor){
            escala_actual = valor.toDouble();
            update();
        });
    }

signals:
    void clic(); // se emite cuando el jugador le pica al boton

protected:
    // el mouse entro al boton -> crecer
    void enterEvent(QEnterEvent* evento) override {
        animar_A(1.10);
        QWidget::enterEvent(evento);
    }

    // el mouse salio -> regresar a normal
    void leaveEvent(QEvent* evento) override {
        animar_A(1.0);
        QWidget::leaveEvent(evento);
    }

    // al presionar se aplasta un poquito
    void mousePressEvent(QMouseEvent* evento) override {
        if (evento->button() == Qt::LeftButton)
        {
            animar_A(0.93);
        }
    }

    // al soltar: si el mouse sigue encima cuenta como clic
    void mouseReleaseEvent(QMouseEvent* evento) override {
        bool sigue_encima = rect().contains(evento->position().toPoint());
        animar_A(sigue_encima ? 1.10 : 1.0);
        if (sigue_encima && evento->button() == Qt::LeftButton)
        {
            emit clic();
        }
    }

    // dibujamos la imagen centrada y del tamaño de la escala actual
    void paintEvent(QPaintEvent*) override {
        QPainter pintor(this);
        pintor.setRenderHint(QPainter::SmoothPixmapTransform); // que se vea suavecito al escalar
        int ancho = tamano_normal.width() * escala_actual;
        int alto = tamano_normal.height() * escala_actual;
        QRect donde((width() - ancho) / 2, (height() - alto) / 2, ancho, alto); // centrado
        pintor.drawPixmap(donde, imagen);
    }
};

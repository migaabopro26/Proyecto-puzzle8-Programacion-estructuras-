#pragma once
#include <QFrame>
#include <QHBoxLayout>
#include "Pantalla_Base.h"

using namespace std;

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// Pantalla_Ayuda: las reglas del juego y de los niveles (lo que pide el profe en el documento de reglas)
// son dos columnas de texto dentro de un panel de cristal
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class Pantalla_Ayuda : public Pantalla_Base
{
    Q_OBJECT

private:
    // crea una columna de texto con formato (titulos en amarillito)
    QLabel* crear_Columna(const QString& html, QWidget* padre){
        QLabel* texto = new QLabel(html, padre);
        texto->setFont(Estilo_Cutie::fuente(14, false));
        texto->setTextFormat(Qt::RichText);
        texto->setWordWrap(true);
        texto->setAlignment(Qt::AlignTop | Qt::AlignLeft);
        texto->setStyleSheet("color: white; background: transparent; border: none;");
        return texto;
    }

public:
    Pantalla_Ayuda(Sonidos* los_sonidos, QWidget* padre = nullptr) : Pantalla_Base(":/FONDO.png", los_sonidos, padre){
        crear_Boton_Regresar();

        // titulo AYUDA (7.png)
        QLabel* titulo = new QLabel(this);
        titulo->setPixmap(Estilo_Cutie::recortar(":/7.png", QRect(79, 233, 1762, 641))
                              .scaledToHeight(82, Qt::SmoothTransformation));
        titulo->adjustSize();
        titulo->move((width() - titulo->width()) / 2, 22);

        QFrame* panel = new QFrame(this);
        panel->setObjectName("panel");
        panel->setStyleSheet("#panel {" + Estilo_Cutie::estilo_Panel() + "}");
        panel->setGeometry(90, 118, 1020, 530);
        QHBoxLayout* columnas = new QHBoxLayout(panel);
        columnas->setContentsMargins(32, 16, 32, 16);
        columnas->setSpacing(40);

        QString titulo_html = "<p style='color:#fff3b0; font-size:19px; margin:0;'>";

        columnas->addWidget(crear_Columna(
            titulo_html + "¿Cómo se juega?</p>"
            "<p>Acomoda los cuadritos del 1 al 8 hasta que el tablero quede igual a la meta "
            "(1 2 3 / 4 5 6 / 7 8 y el hueco al final).</p>"
            "<p>Solo se mueve un cuadrito que esté <b>junto al hueco</b> (arriba, abajo, izquierda o derecha), "
            "nunca en diagonal. Pícale con el mouse o usa <b>W A S D</b> / flechas (mueven el hueco).</p>"
            "<p><b>Pista</b>: el algoritmo A* con distancia Manhattan te marca qué cuadrito mover.</p>"
            + titulo_html + "Modo inteligente</p>"
            "<p>Escribe el tablero de inicio y la meta (0 = hueco). El programa revisa que tenga solución "
            "(paridad de inversiones) y te enseña la solución paso a paso.</p>", panel));

        columnas->addWidget(crear_Columna(
            titulo_html + "Niveles</p>"
            "<p><b>Nivel 1 · fácil</b>: el tablero se revuelve con 15 movimientos, pistas sin límite y el tiempo no cuenta.<br>"
            "Puntos = 100 − movimientos − 5 por pista (mínimo 10).</p>"
            "<p><b>Nivel 2 · difícil</b>: se revuelve con 25 movimientos, solo 3 pistas y el tiempo sí cuenta.<br>"
            "Puntos = 200 − movimientos − 20 por pista − segundos/10 (mínimo 20).</p>"
            + titulo_html + "Score global</p>"
            "<p>Al ganar escribes tu alias (una palabra). Si ya existía se le <b>suman</b> los puntos nuevos "
            "y se actualiza la fecha. La tabla se ordena de mayor a menor.</p>"
            "<p style='color:rgba(255,255,255,170);'>Esc = regresar al menú</p>", panel));
    }
};

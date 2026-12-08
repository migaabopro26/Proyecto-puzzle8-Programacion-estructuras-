#pragma once
#include <QFrame>
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <vector>
#include "Pantalla_Base.h"
#include "Jugador.h"

using namespace std;

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// Pantalla_Score: muestra el reporte de puntuaciones (alias, puntos y fecha)
// ordenado de mayor a menor usando Jugador::get_mejores_puntajes() (burbuja de Nancy)
// se vuelve a leer el archivo cada vez que entras para que salga lo mas nuevo
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class Pantalla_Score : public Pantalla_Base
{
    Q_OBJECT

private:
    QTableWidget* tabla; // la tabla de puntajes
    QLabel* vacio; // mensajito por si todavia no hay nadie

    // crea una celda centrada con la letra cutie
    QTableWidgetItem* celda(const QString& texto, int tamano = 19){
        QTableWidgetItem* item = new QTableWidgetItem(texto);
        item->setTextAlignment(Qt::AlignCenter);
        item->setFont(Estilo_Cutie::fuente(tamano));
        item->setFlags(Qt::ItemIsEnabled); // solo se ve, no se edita ni se selecciona
        return item;
    }

public:
    Pantalla_Score(Sonidos* los_sonidos, QWidget* padre = nullptr) : Pantalla_Base(":/FONDO.png", los_sonidos, padre){
        crear_Boton_Regresar();

        // titulo SCORE GLOBAL (11.png)
        QLabel* titulo = new QLabel(this);
        titulo->setPixmap(Estilo_Cutie::recortar(":/11.png", QRect(365, 130, 1190, 842))
                              .scaledToHeight(135, Qt::SmoothTransformation));
        titulo->adjustSize();
        titulo->move((width() - titulo->width()) / 2, 14);

        QFrame* panel = new QFrame(this);
        panel->setObjectName("panel");
        panel->setStyleSheet("#panel {" + Estilo_Cutie::estilo_Panel() + "}");
        panel->setGeometry(250, 165, 700, 470);
        QVBoxLayout* columna = new QVBoxLayout(panel);
        columna->setContentsMargins(22, 18, 22, 18);

        tabla = new QTableWidget(0, 4, panel); // 0 renglones, 4 columnas
        tabla->setHorizontalHeaderLabels({"#", "Alias", "Puntos", "Fecha"});
        tabla->verticalHeader()->hide(); // sin numeritos a la izquierda
        tabla->horizontalHeader()->setFont(Estilo_Cutie::fuente(19));
        tabla->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); // columnas parejas
        tabla->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
        tabla->setColumnWidth(0, 70);
        tabla->verticalHeader()->setDefaultSectionSize(46); // alto de cada renglon
        tabla->setShowGrid(false);
        tabla->setFocusPolicy(Qt::NoFocus);
        tabla->setSelectionMode(QAbstractItemView::NoSelection);
        tabla->setStyleSheet(
            "QTableWidget { background: transparent; color: white; border: none; }"
            "QTableWidget::item { border-bottom: 1px solid rgba(255,255,255,60); }"
            "QHeaderView::section { color: white; border: none; padding: 6px; background: rgba(240,108,155,190); }"
            "QTableCornerButton::section { background: transparent; }"
            "QScrollBar:vertical { background: transparent; width: 10px; }"
            "QScrollBar::handle:vertical { background: rgba(255,255,255,120); border-radius: 5px; }"
            "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }");
        columna->addWidget(tabla);

        vacio = Estilo_Cutie::crear_Texto("Todavía no hay puntajes guardados.\n¡Gana una partida en modo manual! ✿", panel, 22);
        vacio->setAlignment(Qt::AlignCenter);
        columna->addWidget(vacio);
    }

    // cada vez que entras se lee el archivo y se llena la tabla
    void al_Entrar() override {
        vector<Jugador> ranking = Jugador::get_mejores_puntajes(); // ya viene de mayor a menor
        tabla->setRowCount(ranking.size());
        for (int i = 0; i < ranking.size(); i++)
        {
            QString lugar = QString::number(i + 1);
            if (i == 0) lugar = "1 ♛"; // coronita al primer lugar
            tabla->setItem(i, 0, celda(lugar));
            tabla->setItem(i, 1, celda(QString::fromStdString(ranking[i].get_Nombre_del_Jugador())));
            tabla->setItem(i, 2, celda(QString::number(ranking[i].get_Puntaje_del_jugador()), 21));
            tabla->setItem(i, 3, celda(QString::fromStdString(ranking[i].get_Fecha()), 17));
            if (i < 3) // los 3 primeros con fondito dorado
            {
                for (int columna = 0; columna < 4; columna++)
                {
                    tabla->item(i, columna)->setBackground(QColor(255, 236, 140, 55 - i * 15));
                }
            }
        }
        // si no hay nadie mostramos el mensajito en vez de la tabla vacia
        tabla->setVisible(!ranking.empty());
        vacio->setVisible(ranking.empty());
    }
};

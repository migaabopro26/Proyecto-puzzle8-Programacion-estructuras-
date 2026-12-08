#pragma once
#include <QTimer>
#include <QFrame>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QRegularExpressionValidator>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QGraphicsOpacityEffect>
#include <vector>
#include <functional> // para function<void()> (mandar "que hacer despues" a una funcion)
#include "Pantalla_Base.h"
#include "Jugador.h"

using namespace std;

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// Pantalla_Inicio: lo primero que se ve
// 1) solo el fondo principal (PUZZLE-8) durante 2 segundos
// 2) aparece flotando el texto "REGISTRATE" (lo primero que se le pide al jugador)
// 3) al picarle sale un panelito para escribir el alias
//    - si el alias ya estaba en Puntuaciones.txt lo saludamos con sus puntos
//    - si es nuevo lo guardamos con 0 puntos (con la clase Jugador)
// 4) ya registrado aparece "INICIO" flotando y al picarle -> menu
// si desde el menu le pican "cambiar jugador" regresamos aqui al paso 2
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class Pantalla_Inicio : public Pantalla_Base
{
    Q_OBJECT

private:
    Boton_Imagen* boton_registrar; // el texto REGISTRATE como boton
    Boton_Imagen* boton_inicio; // el texto INICIO como boton
    QFrame* panel_registro; // panelito con la cajita del alias
    QLineEdit* caja_alias; // donde escribe su alias
    QLabel* mensaje; // saludo o error
    QPropertyAnimation* flotando = nullptr; // la animacion de flotar del boton que se ve
    bool ya_aparecio = false; // para que los 2 segundos de puro fondo solo pasen la primera vez

    // en que lugar se queda cada boton (centrado abajo del titulo)
    QPoint lugar_De(Boton_Imagen* boton) const {
        return QPoint((width() - boton->width()) / 2, 530);
    }

    // hace aparecer cualquier widget: opacidad 0 -> 1 y sube 24 px al mismo tiempo
    // cuando termina llama a "despues" (por ejemplo para empezar a flotar)
    void aparecer(QWidget* cosa, QPoint lugar_final, function<void()> despues){
        cosa->move(lugar_final + QPoint(0, 24)); // empieza un poquito abajo
        cosa->show();
        cosa->raise();

        QGraphicsOpacityEffect* opacidad = new QGraphicsOpacityEffect(cosa);
        opacidad->setOpacity(0.0);
        cosa->setGraphicsEffect(opacidad);

        QParallelAnimationGroup* entrada = new QParallelAnimationGroup(this); // dos animaciones al mismo tiempo
        QPropertyAnimation* desvanecer = new QPropertyAnimation(opacidad, "opacity");
        desvanecer->setDuration(800);
        desvanecer->setStartValue(0.0);
        desvanecer->setEndValue(1.0);
        QPropertyAnimation* subir = new QPropertyAnimation(cosa, "pos");
        subir->setDuration(800);
        subir->setStartValue(lugar_final + QPoint(0, 24));
        subir->setEndValue(lugar_final);
        subir->setEasingCurve(QEasingCurve::OutCubic);
        entrada->addAnimation(desvanecer);
        entrada->addAnimation(subir);
        connect(entrada, &QParallelAnimationGroup::finished, this, [cosa, despues](){
            cosa->setGraphicsEffect(nullptr); // quitamos la transparencia para que se vea nitido
            despues();
        });
        entrada->start(QAbstractAnimation::DeleteWhenStopped);
    }

    // el boton sube y baja 7 px para siempre (loop infinito), muy suave
    void flotar(Boton_Imagen* boton){
        if (flotando != nullptr) // si otro boton estaba flotando lo paramos
        {
            flotando->stop();
            flotando->deleteLater();
        }
        Estilo_Cutie::poner_Sombra(boton, 16, QColor(70, 20, 110, 140)); // su sombrita de siempre
        QPoint lugar = lugar_De(boton);
        flotando = new QPropertyAnimation(boton, "pos", this);
        flotando->setDuration(2200);
        flotando->setKeyValueAt(0.0, lugar);
        flotando->setKeyValueAt(0.5, lugar + QPoint(0, -7));
        flotando->setKeyValueAt(1.0, lugar);
        flotando->setEasingCurve(QEasingCurve::InOutSine);
        flotando->setLoopCount(-1); // -1 = infinito
        flotando->start();
    }

    // paso 2: mostrar REGISTRATE (y esconder lo demas)
    void mostrar_Registrate(){
        boton_inicio->hide();
        panel_registro->hide();
        aparecer(boton_registrar, lugar_De(boton_registrar), [this](){ flotar(boton_registrar); });
    }

    // paso 3: le picaron a REGISTRATE -> se esconde y sale el panelito
    void mostrar_Panel(){
        sonidos->tocar_Boton();
        if (flotando != nullptr)
        {
            flotando->stop();
        }
        boton_registrar->hide();
        caja_alias->clear();
        mensaje->setText("Una sola palabra, sin espacios");
        QPoint lugar((width() - panel_registro->width()) / 2, 478);
        aparecer(panel_registro, lugar, [this](){ caja_alias->setFocus(); });
    }

    // revisa el alias, lo busca en el archivo y si es nuevo lo registra
    void registrar(){
        QString alias = caja_alias->text().trimmed();
        // (el validador solo cuida lo que se teclea; si lo pegan con espacios lo revisamos aqui)
        if (alias.isEmpty() || alias.contains(' '))
        {
            sonidos->tocar_Error();
            mensaje->setText("Escribe tu alias: una palabra, sin espacios");
            caja_alias->setFocus();
            return;
        }

        // buscamos si ya estaba registrado (leemos el archivo con la funcion de Jugador)
        vector<Jugador> registrados = Jugador::get_mejores_puntajes();
        int puntos_que_lleva = -1; // -1 = no estaba
        for (int i = 0; i < registrados.size(); i++)
        {
            if (QString::fromStdString(registrados[i].get_Nombre_del_Jugador()) == alias)
            {
                puntos_que_lleva = registrados[i].get_Puntaje_del_jugador();
            }
        }

        if (puntos_que_lleva >= 0)
        {
            mensaje->setText(QString("¡Qué gusto verte otra vez, %1! Llevas %2 pts").arg(alias).arg(puntos_que_lleva));
        } else {
            Jugador nuevo(alias.toStdString(), 0); // nuevo jugador con 0 puntos y la fecha de hoy
            nuevo.salvar_Datos_en_Archivo(); // queda registrado en Puntuaciones.txt
            mensaje->setText(QString("¡Hola, %1! Ya quedó tu registro ✿").arg(alias));
        }
        sonidos->tocar_Pista();
        emit registrado(alias); // la ventana se lo pasa a las demas pantallas

        // dejamos leer el saludo y luego cambiamos el panel por INICIO
        caja_alias->setEnabled(false);
        QTimer::singleShot(1400, this, [this](){
            panel_registro->hide();
            caja_alias->setEnabled(true);
            aparecer(boton_inicio, lugar_De(boton_inicio), [this](){ flotar(boton_inicio); });
        });
    }

public:
    Pantalla_Inicio(Sonidos* los_sonidos, QWidget* padre = nullptr) : Pantalla_Base(":/principal.png", los_sonidos, padre){
        // registrar.png = REGISTRATE y 8.png = INICIO; recortamos solo donde esta el texto
        boton_registrar = new Boton_Imagen(Estilo_Cutie::recortar(":/registrar.png", QRect(78, 278, 1764, 596)), 96, this);
        boton_inicio = new Boton_Imagen(Estilo_Cutie::recortar(":/8.png", QRect(330, 239, 1260, 635)), 104, this);
        boton_registrar->hide(); // al principio NO se ve nada, solo el fondo
        boton_inicio->hide();

        connect(boton_registrar, &Boton_Imagen::clic, this, &Pantalla_Inicio::mostrar_Panel);
        connect(boton_inicio, &Boton_Imagen::clic, this, [this](){
            sonidos->tocar_Boton();
            emit ir_A(MENU);
        });

        // ---- panelito de registro ----
        panel_registro = new QFrame(this);
        panel_registro->setObjectName("panel");
        panel_registro->setStyleSheet("#panel {" + Estilo_Cutie::estilo_Panel() + "}");
        panel_registro->setFixedSize(560, 170);
        QVBoxLayout* columna = new QVBoxLayout(panel_registro);
        columna->setContentsMargins(26, 14, 26, 14);
        columna->setSpacing(8);

        QLabel* pregunta = Estilo_Cutie::crear_Texto("¿Cómo te llamas?", panel_registro, 22);
        pregunta->setAlignment(Qt::AlignCenter);
        columna->addWidget(pregunta);

        QHBoxLayout* fila = new QHBoxLayout();
        caja_alias = new QLineEdit(panel_registro);
        caja_alias->setPlaceholderText("Tu alias");
        caja_alias->setFont(Estilo_Cutie::fuente(19));
        caja_alias->setMaxLength(12);
        caja_alias->setMinimumHeight(46);
        // solo letras, numeros y guion bajo (asi se puede leer con >> en el archivo)
        caja_alias->setValidator(new QRegularExpressionValidator(QRegularExpression("[A-Za-z0-9_ñÑáéíóúÁÉÍÓÚ]{0,12}"), caja_alias));
        caja_alias->setStyleSheet("QLineEdit { background: #fdf2f3; color: #1f1d77; border: 3px solid #f06c9b;"
                                  " border-radius: 22px; padding: 0 16px; }"
                                  "QLineEdit:focus { border: 3px solid #a35fb5; background: white; }");
        QPushButton* boton_entrar = Estilo_Cutie::crear_Boton("Entrar  ♥", panel_registro, 19);
        boton_entrar->setMinimumHeight(46);
        fila->addWidget(caja_alias, 1);
        fila->addWidget(boton_entrar);
        columna->addLayout(fila);
        connect(boton_entrar, &QPushButton::clicked, this, &Pantalla_Inicio::registrar);
        connect(caja_alias, &QLineEdit::returnPressed, this, &Pantalla_Inicio::registrar); // Enter tambien

        mensaje = Estilo_Cutie::crear_Texto("", panel_registro, 16, false);
        mensaje->setAlignment(Qt::AlignCenter);
        mensaje->setStyleSheet("color: #fff3b0; background: transparent; border: none;");
        columna->addWidget(mensaje);
        panel_registro->hide();
    }

    // la primera vez esperamos 2 segundos con solo el fondo;
    // si regresamos (cambiar jugador) mostramos REGISTRATE de una vez
    void al_Entrar() override {
        if (!ya_aparecio)
        {
            ya_aparecio = true;
            QTimer::singleShot(2000, this, [this](){ mostrar_Registrate(); });
        } else {
            mostrar_Registrate();
        }
    }

signals:
    void registrado(QString alias); // avisa quien se registro
};

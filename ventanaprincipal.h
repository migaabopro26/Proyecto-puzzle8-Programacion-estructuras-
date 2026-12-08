#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QWindow>
#include <vector>
#include "Estilo_Cutie.h"
#include "Sonidos.h"
#include "Pantalla_Base.h"
#include "Pantalla_Inicio.h"
#include "Pantalla_Menu.h"
#include "Pantalla_Manual.h"
#include "Pantalla_Inteligente.h"
#include "Pantalla_Score.h"
#include "Pantalla_Ayuda.h"
#include "Pantalla_Ganar.h"

using namespace std;

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// VentanaPrincipal: la ventana del juego
// - no tiene el marco feo de Windows (frameless) y su fondo es transparente,
//   asi se ven las esquinas redondas de las imagenes del diseño
// - tiene un QStackedWidget: como una pila de hojas, solo se ve una pantalla a la vez
// - cuando cambiamos de pantalla hace un desvanecido suave
// - se puede arrastrar desde cualquier parte del fondo
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class VentanaPrincipal : public QMainWindow
{
    Q_OBJECT

private:
    Sonidos sonidos; // los efectos (uno solo para todo el juego)
    QWidget* centro; // el widget central de la ventana
    QStackedWidget* pila; // las pantallas apiladas
    vector<Pantalla_Base*> pantallas; // apuntadores al PAPA: cada una es una hija distinta (polimorfismo)
    Pantalla_Ganar* pantalla_ganar; // la guardamos aparte porque le mandamos los datos de la partida
    QPushButton* botones_ventana[3]; // sonido, minimizar, cerrar

    // crea los botoncitos redondos de arriba a la derecha
    QPushButton* crear_Boton_Ventana(const QString& texto, int x){
        QPushButton* boton = new QPushButton(texto, centro);
        boton->setGeometry(x, 14, 34, 34);
        boton->setCursor(Qt::PointingHandCursor);
        boton->setFocusPolicy(Qt::NoFocus);
        boton->setFont(Estilo_Cutie::fuente(15));
        boton->setStyleSheet("QPushButton { color: white; background: rgba(255,255,255,45);"
                             " border: 2px solid rgba(255,255,255,140); border-radius: 17px; }"
                             "QPushButton:hover { background: rgba(255,255,255,95); }");
        return boton;
    }

    // cerrar con un desvanecido de toda la ventana
    void cerrar_Bonito(){
        QPropertyAnimation* desvanecer = new QPropertyAnimation(this, "windowOpacity", this);
        desvanecer->setDuration(300);
        desvanecer->setStartValue(1.0);
        desvanecer->setEndValue(0.0);
        connect(desvanecer, &QPropertyAnimation::finished, this, &QMainWindow::close);
        desvanecer->start();
    }

public:
    VentanaPrincipal(QWidget* padre = nullptr) : QMainWindow(padre){
        setWindowTitle("Puzzle-8");
        setWindowFlags(Qt::FramelessWindowHint | Qt::Window); // sin marco
        setAttribute(Qt::WA_TranslucentBackground); // fondo transparente (esquinas redondas)
        setFixedSize(Estilo_Cutie::ANCHO, Estilo_Cutie::ALTO);

        centro = new QWidget(this);
        setCentralWidget(centro);
        pila = new QStackedWidget(centro);
        pila->setGeometry(0, 0, Estilo_Cutie::ANCHO, Estilo_Cutie::ALTO);

        // creamos las pantallas EN EL MISMO ORDEN que el enum Pantallas (INICIO, MENU, MANUAL...)
        Pantalla_Inicio* pantalla_inicio = new Pantalla_Inicio(&sonidos);
        Pantalla_Menu* pantalla_menu = new Pantalla_Menu(&sonidos);
        Pantalla_Manual* pantalla_manual = new Pantalla_Manual(&sonidos);
        pantalla_ganar = new Pantalla_Ganar(&sonidos);
        pantallas.push_back(pantalla_inicio);
        pantallas.push_back(pantalla_menu);
        pantallas.push_back(pantalla_manual);
        pantallas.push_back(new Pantalla_Inteligente(&sonidos));
        pantallas.push_back(new Pantalla_Score(&sonidos));
        pantallas.push_back(new Pantalla_Ayuda(&sonidos));
        pantallas.push_back(pantalla_ganar);

        for (int i = 0; i < pantallas.size(); i++)
        {
            pila->addWidget(pantallas[i]); // la pila se vuelve dueña (las borra al final)
            // cualquier pantalla puede pedir ir a otra
            connect(pantallas[i], &Pantalla_Base::ir_A, this, &VentanaPrincipal::ir_A_Pantalla);
        }

        // cuando alguien se registra al principio: el menu lo saluda y al ganar se guarda a su nombre
        connect(pantalla_inicio, &Pantalla_Inicio::registrado, this, [pantalla_menu, this](QString alias){
            pantalla_menu->set_Jugador(alias);
            pantalla_ganar->set_Jugador(alias);
        });

        // cuando se gana en modo manual: pasamos los datos a la pantalla de felicidades y vamos alla
        connect(pantalla_manual, &Pantalla_Manual::gano, this,
                [this](int puntos, int movimientos, int segundos, int nivel, int pistas){
                    pantalla_ganar->preparar(puntos, movimientos, segundos, nivel, pistas);
                    ir_A_Pantalla(Pantalla_Base::GANAR);
                });

        // botoncitos de arriba a la derecha
        botones_ventana[0] = crear_Boton_Ventana("♪", Estilo_Cutie::ANCHO - 136);
        botones_ventana[1] = crear_Boton_Ventana("–", Estilo_Cutie::ANCHO - 94);
        botones_ventana[2] = crear_Boton_Ventana("✕", Estilo_Cutie::ANCHO - 52);
        connect(botones_ventana[0], &QPushButton::clicked, this, [this](){
            bool prendidos = sonidos.prender_Apagar();
            botones_ventana[0]->setText(prendidos ? "♪" : "×");
            Estilo_Cutie::mostrar_Aviso(pila->currentWidget(), prendidos ? "Sonidos prendidos" : "Sonidos apagados");
        });
        connect(botones_ventana[1], &QPushButton::clicked, this, &QMainWindow::showMinimized);
        connect(botones_ventana[2], &QPushButton::clicked, this, &VentanaPrincipal::cerrar_Bonito);

        pila->setCurrentIndex(Pantalla_Base::INICIO);
        pantallas[Pantalla_Base::INICIO]->al_Entrar(); // arranca los 2 segundos de la portada
    }

    // cambia de pantalla con un desvanecido: tomamos "foto" de la pantalla vieja,
    // la ponemos encima de la nueva y la vamos haciendo transparente
    void ir_A_Pantalla(int numero){
        if (numero < 0) // -1 = SALIR
        {
            cerrar_Bonito();
            return;
        }
        if (numero == pila->currentIndex())
        {
            return;
        }
        Pantalla_Base* vieja = pantallas[pila->currentIndex()];
        QPixmap foto = vieja->grab(); // la "foto" de como se veia
        vieja->al_Salir();

        pila->setCurrentIndex(numero);
        pantallas[numero]->al_Entrar(); // polimorfismo: cada pantalla hace lo suyo

        QLabel* cortina = new QLabel(centro);
        cortina->setPixmap(foto);
        cortina->setGeometry(pila->geometry());
        cortina->setAttribute(Qt::WA_TransparentForMouseEvents);
        cortina->show();
        for (int i = 0; i < 3; i++) // los botoncitos siempre arriba de todo
        {
            botones_ventana[i]->raise();
        }

        QGraphicsOpacityEffect* opacidad = new QGraphicsOpacityEffect(cortina);
        cortina->setGraphicsEffect(opacidad);
        QPropertyAnimation* desvanecer = new QPropertyAnimation(opacidad, "opacity", cortina);
        desvanecer->setDuration(320);
        desvanecer->setStartValue(1.0);
        desvanecer->setEndValue(0.0);
        desvanecer->setEasingCurve(QEasingCurve::InOutQuad);
        connect(desvanecer, &QPropertyAnimation::finished, cortina, &QLabel::deleteLater); // se borra al terminar
        desvanecer->start();
    }

protected:
    // arrastrar la ventana desde el fondo (como no tiene marco, esto lo hacemos nosotros)
    void mousePressEvent(QMouseEvent* evento) override {
        if (evento->button() == Qt::LeftButton && windowHandle() != nullptr)
        {
            windowHandle()->startSystemMove(); // Windows se encarga de moverla
        }
    }

    // Esc regresa al menu desde cualquier pantalla de juego
    void keyPressEvent(QKeyEvent* evento) override {
        int actual = pila->currentIndex();
        if (evento->key() == Qt::Key_Escape && actual != Pantalla_Base::INICIO && actual != Pantalla_Base::MENU)
        {
            ir_A_Pantalla(Pantalla_Base::MENU);
        }
    }
};

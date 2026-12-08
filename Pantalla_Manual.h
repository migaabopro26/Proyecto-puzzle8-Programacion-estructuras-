#pragma once
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QButtonGroup>
#include <QTimer>
#include <QKeyEvent>
#include <QApplication>
#include "Pantalla_Base.h"
#include "Tablero_Grafico.h"
#include "Modo_manual.h"

using namespace std;

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// Pantalla_Manual: aqui juega la persona
// - a la izquierda el tablero (Tablero_Grafico) y a la derecha el panel con nivel, contadores y botones
// - TODA la logica la hace el objeto Modo_manual (de Nancy): mover, pista con A*, ganar, puntos
//   esta pantalla solo le pregunta y dibuja lo que pasa
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class Pantalla_Manual : public Pantalla_Base
{
    Q_OBJECT

private:
    Modo_manual* juego = nullptr; // la partida actual (se crea con new en cada juego nuevo)
    Tablero_Grafico* tablero; // el dibujo del tablero
    int nivel = 1; // 1 = facil, 2 = dificil
    int segundos = 0; // tiempo de la partida
    int revueltas_faltantes = 0; // cuantos movimientos faltan para terminar de revolver
    bool jugando = false; // true cuando ya se puede mover (no revolviendo ni ya ganado)

    QTimer* reloj; // cuenta los segundos
    QTimer* revolvedor; // hace la animacion de revolver un movimiento cada 70 ms

    // textos del panel
    QLabel* texto_movimientos;
    QLabel* texto_tiempo;
    QLabel* texto_pistas;
    QLabel* mensaje;
    QPushButton* boton_pista;
    QPushButton* boton_nivel_1;
    QPushButton* boton_nivel_2;

    // cuantos movimientos de revuelta y cuantas pistas tiene cada nivel (reglas de niveles)
    int revueltas_Del_Nivel() const { return nivel == 1 ? 15 : 25; }
    int pistas_Maximas() const { return nivel == 1 ? -1 : 3; } // -1 = sin limite

    // pasa segundos a texto mm:ss
    static QString tiempo_En_Texto(int total){
        return QString("%1:%2").arg(total / 60, 2, 10, QChar('0')).arg(total % 60, 2, 10, QChar('0'));
    }

    // crea una fila del panel tipo "Movimientos ...... 12"
    QLabel* agregar_Contador(QGridLayout* rejilla, int fila, const QString& nombre){
        QLabel* izquierda = Estilo_Cutie::crear_Texto(nombre, this, 19, false);
        QLabel* derecha = Estilo_Cutie::crear_Texto("0", this, 22, false);
        derecha->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        rejilla->addWidget(izquierda, fila, 0);
        rejilla->addWidget(derecha, fila, 1);
        return derecha;
    }

    // vuelve a escribir los numeros del panel
    void actualizar_Panel(){
        int movimientos = juego ? juego->get_Movimientos() : 0;
        int pistas = juego ? juego->get_Pistas_Usadas() : 0;
        texto_movimientos->setText(QString::number(movimientos));
        texto_tiempo->setText(tiempo_En_Texto(segundos));
        if (pistas_Maximas() < 0)
        {
            texto_pistas->setText(QString("%1  (sin límite)").arg(pistas));
        } else {
            texto_pistas->setText(QString("%1 de %2").arg(pistas).arg(pistas_Maximas()));
        }
        // en nivel 2 se apaga el boton cuando ya no quedan pistas
        bool quedan = pistas_Maximas() < 0 || pistas < pistas_Maximas();
        boton_pista->setEnabled(jugando && quedan);
    }

    // empieza una partida: tablero ordenado y luego se revuelve con animacion
    void nuevo_Juego(){
        delete juego; // borramos la partida anterior (si no habia, delete nullptr no hace nada)
        int ordenado[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 0}}; // la meta clasica
        juego = new Modo_manual(ordenado, ordenado); // empieza igual a la meta y la revolvemos
        tablero->dibujar(juego->get_Tablero(), false);
        tablero->quitar_Resaltado();

        jugando = false;
        tablero->set_Se_Puede_Tocar(false);
        reloj->stop();
        segundos = 0;
        revueltas_faltantes = revueltas_Del_Nivel();
        mensaje->setText("Revolviendo...");
        actualizar_Panel();
        revolvedor->start(70); // cada 70 ms un movimiento al azar
    }

    // un "tic" de la animacion de revolver
    void revolver_Un_Poquito(){
        juego->revolver_Tablero(1); // un solo movimiento valido al azar (funcion revolver de Tablero)
        tablero->dibujar(juego->get_Tablero(), true);
        revueltas_faltantes--;

        if (revueltas_faltantes <= 0)
        {
            // al azar a veces se deshacen movimientos y queda casi armado;
            // con la distancia Manhattan (de Modo_de_Juego) revisamos que quede un minimo de revuelto
            int ordenado[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 0}};
            int distancia = juego->distancia_Manhattab(juego->get_Tablero(), Tablero(ordenado));
            int minimo = (nivel == 1) ? 4 : 7; // (medido: con 25 revueltas la mitad de las veces queda en 7 o menos)
            if (juego->ya_Gano() || distancia < minimo) // muy facil -> revolvemos 3 mas
            {
                revueltas_faltantes = 3;
                return;
            }
            revolvedor->stop();
            jugando = true;
            tablero->set_Se_Puede_Tocar(true);
            reloj->start(1000);
            mensaje->setText("¡A jugar! Pica un cuadrito junto al hueco");
            actualizar_Panel();
        }
    }

    // cambia de nivel y empieza otra partida
    void cambiar_Nivel(int nuevo_nivel){
        if (nuevo_nivel == nivel && juego != nullptr)
        {
            return;
        }
        nivel = nuevo_nivel;
        sonidos->tocar_Boton();
        if (nivel == 1)
        {
            Estilo_Cutie::mostrar_Aviso(this, "Nivel 1: 15 revueltas y pistas sin límite");
        } else {
            Estilo_Cutie::mostrar_Aviso(this, "Nivel 2: 25 revueltas, solo 3 pistas y cuenta el tiempo");
        }
        nuevo_Juego();
    }

    // el jugador pico la casilla (fila, columna)
    void intentar_Mover(int fila, int columna){
        if (!jugando)
        {
            return;
        }
        int numero = juego->get_Tablero().get_Valor(fila, columna); // que cuadrito pico
        if (juego->mover_Con_Clic(fila, columna)) // la logica decide si se puede
        {
            despues_De_Mover();
        } else if (numero != 0) {
            tablero->sacudir(numero); // "no se puede" con una sacudidita
            sonidos->tocar_Error();
        }
    }

    // lo que pasa despues de cualquier movimiento valido (clic o tecla)
    void despues_De_Mover(){
        sonidos->tocar_Clic();
        tablero->dibujar(juego->get_Tablero(), true);
        tablero->quitar_Resaltado();
        actualizar_Panel();
        revisar_Si_Gano();
    }

    // le pide la pista al A* y señala el cuadrito que hay que mover
    void dar_Pista(){
        if (!jugando)
        {
            return;
        }
        QApplication::setOverrideCursor(Qt::WaitCursor); // relojito mientras piensa el A*
        char letra = juego->pedir_Pista();
        QApplication::restoreOverrideCursor();

        if (letra == ' ')
        {
            Estilo_Cutie::mostrar_Aviso(this, "No encontré solución :(");
            return;
        }

        // la letra dice para donde se mueve el HUECO, el cuadrito a mover es el vecino en esa direccion
        int fila = juego->get_Tablero().get_Fila_con_cero();
        int columna = juego->get_Tablero().get_columna_con_cero();
        if (letra == 'w') { fila--; } // el de arriba
        if (letra == 's') { fila++; } // el de abajo
        if (letra == 'a') { columna--; } // el de la izquierda
        if (letra == 'd') { columna++; } // el de la derecha
        int numero = juego->get_Tablero().get_Valor(fila, columna);

        tablero->resaltar(numero);
        sonidos->tocar_Pista();
        mensaje->setText(QString("Pista del A*: mueve el %1").arg(numero));
        actualizar_Panel();
    }

    // si el tablero ya es igual a la meta: festejo, puntos y a la pantalla de ganar
    void revisar_Si_Gano(){
        if (!juego->ya_Gano())
        {
            return;
        }
        jugando = false;
        reloj->stop();
        tablero->set_Se_Puede_Tocar(false);
        actualizar_Panel();
        mensaje->setText("¡Lo lograste!");
        tablero->festejar();
        sonidos->tocar_Ganar();

        int puntos = juego->calcular_Puntaje(nivel, segundos);
        int movimientos = juego->get_Movimientos();
        int pistas = juego->get_Pistas_Usadas();
        // esperamos a que termine el festejo y avisamos a la ventana
        QTimer::singleShot(1300, this, [this, puntos, movimientos, pistas](){
            emit gano(puntos, movimientos, segundos, nivel, pistas);
        });
    }

public:
    Pantalla_Manual(Sonidos* los_sonidos, QWidget* padre = nullptr) : Pantalla_Base(":/FONDO.png", los_sonidos, padre){
        setFocusPolicy(Qt::StrongFocus); // para recibir las teclas
        crear_Boton_Regresar();

        QLabel* titulo = Estilo_Cutie::crear_Texto("Modo manual", this, 36);
        titulo->adjustSize();
        titulo->move((width() - titulo->width()) / 2, 22);

        // ---- tablero a la izquierda ----
        tablero = new Tablero_Grafico(140, this);
        tablero->move(130, 125);
        connect(tablero, &Tablero_Grafico::clic_En_Casilla, this, &Pantalla_Manual::intentar_Mover);

        // ---- panel de cristal a la derecha ----
        QFrame* panel = new QFrame(this);
        panel->setObjectName("panel");
        panel->setStyleSheet("#panel {" + Estilo_Cutie::estilo_Panel() + "}");
        panel->setGeometry(670, 125, 420, tablero->height());

        QVBoxLayout* columna = new QVBoxLayout(panel);
        columna->setContentsMargins(30, 22, 30, 22);
        columna->setSpacing(12);

        columna->addWidget(Estilo_Cutie::crear_Texto("Nivel", this, 20, false));
        QHBoxLayout* fila_niveles = new QHBoxLayout();
        boton_nivel_1 = Estilo_Cutie::crear_Boton("1 · fácil", this, 17);
        boton_nivel_2 = Estilo_Cutie::crear_Boton("2 · difícil", this, 17);
        boton_nivel_1->setCheckable(true);
        boton_nivel_2->setCheckable(true);
        boton_nivel_1->setChecked(true);
        QButtonGroup* grupo = new QButtonGroup(this); // solo uno puede estar marcado
        grupo->addButton(boton_nivel_1);
        grupo->addButton(boton_nivel_2);
        fila_niveles->addWidget(boton_nivel_1);
        fila_niveles->addWidget(boton_nivel_2);
        columna->addLayout(fila_niveles);
        connect(boton_nivel_1, &QPushButton::clicked, this, [this](){ cambiar_Nivel(1); });
        connect(boton_nivel_2, &QPushButton::clicked, this, [this](){ cambiar_Nivel(2); });

        QGridLayout* contadores = new QGridLayout();
        contadores->setVerticalSpacing(4);
        texto_movimientos = agregar_Contador(contadores, 0, "Movimientos");
        texto_tiempo = agregar_Contador(contadores, 1, "Tiempo");
        texto_pistas = agregar_Contador(contadores, 2, "Pistas");
        columna->addSpacing(6);
        columna->addLayout(contadores);
        columna->addSpacing(6);

        QHBoxLayout* fila_botones = new QHBoxLayout();
        QPushButton* boton_nuevo = Estilo_Cutie::crear_Boton("Juego nuevo", this);
        boton_pista = Estilo_Cutie::crear_Boton("Pista", this);
        fila_botones->addWidget(boton_nuevo);
        fila_botones->addWidget(boton_pista);
        columna->addLayout(fila_botones);
        connect(boton_nuevo, &QPushButton::clicked, this, [this](){
            sonidos->tocar_Boton();
            nuevo_Juego();
        });
        connect(boton_pista, &QPushButton::clicked, this, &Pantalla_Manual::dar_Pista);

        mensaje = Estilo_Cutie::crear_Texto("", this, 18, false);
        mensaje->setWordWrap(true);
        mensaje->setAlignment(Qt::AlignCenter);
        mensaje->setStyleSheet("color: #fff3b0; background: transparent; border: none;");
        columna->addWidget(mensaje);
        columna->addStretch();

        QLabel* ayuda = Estilo_Cutie::crear_Texto("También puedes usar W A S D o las flechas (mueven el hueco)", this, 14, false);
        ayuda->setWordWrap(true);
        ayuda->setAlignment(Qt::AlignCenter);
        ayuda->setStyleSheet("color: rgba(255,255,255,190); background: transparent; border: none;");
        columna->addWidget(ayuda);

        // ---- relojes ----
        reloj = new QTimer(this);
        connect(reloj, &QTimer::timeout, this, [this](){
            segundos++;
            actualizar_Panel();
        });
        revolvedor = new QTimer(this);
        connect(revolvedor, &QTimer::timeout, this, &Pantalla_Manual::revolver_Un_Poquito);
    }

    ~Pantalla_Manual(){
        delete juego; // liberamos la memoria del new
    }

    // al entrar: si no hay partida en curso empezamos una; si si, seguimos el reloj
    void al_Entrar() override {
        setFocus();
        if (juego == nullptr || (!jugando && !revolvedor->isActive()))
        {
            nuevo_Juego();
        } else if (jugando) {
            reloj->start(1000);
        }
    }

    // al salir pausamos el reloj (para no contar tiempo mientras esta en el menu)
    void al_Salir() override {
        reloj->stop();
    }

signals:
    // avisa que gano con sus datos para la pantalla de felicidades
    void gano(int puntos, int movimientos, int segundos, int nivel, int pistas);

protected:
    // teclas: w a s d o flechas, igual que en la consola (mueven el hueco)
    void keyPressEvent(QKeyEvent* evento) override {
        char letra = ' ';
        switch (evento->key())
        {
        case Qt::Key_W: case Qt::Key_Up: letra = 'w'; break;
        case Qt::Key_S: case Qt::Key_Down: letra = 's'; break;
        case Qt::Key_A: case Qt::Key_Left: letra = 'a'; break;
        case Qt::Key_D: case Qt::Key_Right: letra = 'd'; break;
        case Qt::Key_P: dar_Pista(); return;
        default:
            Pantalla_Base::keyPressEvent(evento); // otras teclas (Esc) se las pasamos a la ventana
            return;
        }
        if (!jugando)
        {
            return;
        }
        if (juego->mover_Con_Tecla(letra))
        {
            despues_De_Mover();
        } else {
            sonidos->tocar_Error(); // se topo con la pared
        }
    }
};

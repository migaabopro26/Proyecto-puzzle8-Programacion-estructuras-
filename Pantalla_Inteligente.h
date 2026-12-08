#pragma once
#include <QFrame>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QRegularExpressionValidator>
#include <QTimer>
#include <QApplication>
#include <vector>
#include <string>
#include "Pantalla_Base.h"
#include "Tablero_Grafico.h"
#include "Modo_Inteligente.h"

using namespace std;

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// Pantalla_Inteligente: el jugador escribe el tablero de INICIO y la META,
// el programa (Modo_Inteligente de Nancy) revisa si tiene solucion, la calcula con A*
// y aqui la mostramos paso a paso con animacion (reproducir, pausa, adelante y atras)
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class Pantalla_Inteligente : public Pantalla_Base
{
    Q_OBJECT

private:
    QLineEdit* celdas_inicio[9]; // las 9 casillas para escribir el inicio
    QLineEdit* celdas_meta[9]; // las 9 casillas para escribir la meta
    Tablero_Grafico* tablero; // el dibujo grande donde se ve la solucion
    QLabel* mensaje; // textos de ayuda / errores
    QLabel* texto_paso; // "Paso 3 de 12"
    QLabel* texto_secuencia; // las flechitas de toda la solucion
    QPushButton* boton_atras;
    QPushButton* boton_reproducir;
    QPushButton* boton_adelante;
    QPushButton* boton_reiniciar;
    QTimer* reproductor; // avanza un paso cada cierto tiempo

    string solucion = ""; // las letras que regreso el A* (w a s d)
    vector<Tablero> estados; // como se ve el tablero en cada paso (estados[0] es el inicio)
    int paso_actual = 0; // en que paso vamos

    // estilo de las casillas: cuadrito blanco con borde rosa (rojo si esta mal)
    static QString estilo_Celda(bool error){
        QString borde = error ? "#ff4d6d" : "#f06c9b";
        return "QLineEdit { background: #fdf2f3; color: #1f1d77; border: 3px solid " + borde + ";"
               " border-radius: 14px; }"
               "QLineEdit:focus { border: 3px solid #a35fb5; background: white; }";
    }

    // crea la rejilla de 3x3 casillas para escribir numeros
    QGridLayout* crear_Rejilla(QLineEdit* celdas[9], int valores[3][3]){
        QGridLayout* rejilla = new QGridLayout();
        rejilla->setSpacing(7);
        // solo se deja escribir UN numero del 0 al 8 (validamos desde que escribe)
        QRegularExpressionValidator* validador = new QRegularExpressionValidator(QRegularExpression("[0-8]"), this);
        for (int i = 0; i < 9; i++)
        {
            celdas[i] = new QLineEdit(this);
            celdas[i]->setFixedSize(52, 52);
            celdas[i]->setAlignment(Qt::AlignCenter);
            celdas[i]->setFont(Estilo_Cutie::fuente(24));
            celdas[i]->setMaxLength(1);
            celdas[i]->setValidator(validador);
            celdas[i]->setStyleSheet(estilo_Celda(false));
            celdas[i]->setText(QString::number(valores[i / 3][i % 3]));
            rejilla->addWidget(celdas[i], i / 3, i % 3); // i/3 = fila, i%3 = columna
            // cada que cambia algo revisamos repetidos y mostramos el inicio en el tablero grande
            connect(celdas[i], &QLineEdit::textChanged, this, &Pantalla_Inteligente::al_Editar);
        }
        return rejilla;
    }

    // lee las 9 casillas a una matriz; regresa false y explica el error si algo esta mal
    bool leer_Matriz(QLineEdit* celdas[9], int matriz[3][3], QString& error){
        bool usados[9] = {false}; // que numeros ya aparecieron
        bool todo_bien = true;
        for (int i = 0; i < 9; i++)
        {
            celdas[i]->setStyleSheet(estilo_Celda(false));
        }
        for (int i = 0; i < 9; i++)
        {
            QString texto = celdas[i]->text();
            if (texto.isEmpty()) // casilla vacia
            {
                celdas[i]->setStyleSheet(estilo_Celda(true));
                error = "Llena las 9 casillas (el 0 es el hueco)";
                todo_bien = false;
                continue;
            }
            int numero = texto.toInt();
            if (usados[numero]) // numero repetido
            {
                celdas[i]->setStyleSheet(estilo_Celda(true));
                error = QString("El %1 está repetido").arg(numero);
                todo_bien = false;
            }
            usados[numero] = true;
            matriz[i / 3][i % 3] = numero;
        }
        return todo_bien;
    }

    // se llama cada vez que el jugador cambia una casilla
    void al_Editar(){
        detener_Solucion(); // si ya habia solucion, ya no sirve
        int inicio[3][3];
        int meta[3][3];
        QString error = "";
        bool inicio_bien = leer_Matriz(celdas_inicio, inicio, error);
        bool meta_bien = leer_Matriz(celdas_meta, meta, error);
        if (inicio_bien)
        {
            tablero->dibujar(Tablero(inicio), true); // vista previa del inicio
        }
        if (inicio_bien && meta_bien)
        {
            mensaje->setText("Todo listo, pícale a Resolver");
        } else {
            mensaje->setText(error);
        }
    }

    // llena el inicio con un tablero revuelto al azar que SI llega a la meta
    void inicio_Al_Azar(){
        int meta[3][3];
        QString error = "";
        if (!leer_Matriz(celdas_meta, meta, error))
        {
            Estilo_Cutie::mostrar_Aviso(this, "Primero arregla la meta: " + error);
            return;
        }
        Tablero revuelto(meta); // partimos de la meta...
        revuelto.revolver(30); // ...y la revolvemos con movimientos validos (asi siempre tiene solucion)
        for (int i = 0; i < 9; i++)
        {
            celdas_inicio[i]->blockSignals(true); // para no recalcular 9 veces
            celdas_inicio[i]->setText(QString::number(revuelto.get_Valor(i / 3, i % 3)));
            celdas_inicio[i]->blockSignals(false);
        }
        sonidos->tocar_Boton();
        al_Editar();
    }

    // regresa la meta a la clasica 1 2 3 / 4 5 6 / 7 8 0
    void meta_Clasica(){
        for (int i = 0; i < 9; i++)
        {
            celdas_meta[i]->blockSignals(true);
            celdas_meta[i]->setText(QString::number((i + 1) % 9)); // 1..8 y al final 0
            celdas_meta[i]->blockSignals(false);
        }
        sonidos->tocar_Boton();
        al_Editar();
    }

    // valida, revisa que tenga solucion y le pide al A* el camino
    void resolver(){
        int inicio[3][3];
        int meta[3][3];
        QString error = "";
        if (!leer_Matriz(celdas_inicio, inicio, error) || !leer_Matriz(celdas_meta, meta, error))
        {
            sonidos->tocar_Error();
            Estilo_Cutie::mostrar_Aviso(this, error);
            return;
        }

        Modo_Inteligente juego(inicio, meta); // el objeto de la logica

        if (juego.ya_Esta_Resuelto())
        {
            Estilo_Cutie::mostrar_Aviso(this, "Ese tablero ya es igual a la meta");
            return;
        }
        if (!juego.tiene_Solucion()) // regla de paridad de inversiones
        {
            sonidos->tocar_Error();
            mensaje->setText(QString("Sin solución: el inicio tiene %1 inversiones y la meta %2 "
                                     "(uno par y otro impar)")
                                 .arg(Tablero(inicio).contar_Inversiones())
                                 .arg(Tablero(meta).contar_Inversiones()));
            Estilo_Cutie::mostrar_Aviso(this, "Ese tablero no tiene solución :(");
            return;
        }

        QApplication::setOverrideCursor(Qt::WaitCursor);
        solucion = juego.calcular_Solucion(); // aqui trabaja el A*
        QApplication::restoreOverrideCursor();

        // guardamos como se ve el tablero en cada paso (para poder ir adelante y atras)
        estados.clear();
        estados.push_back(juego.get_Tablero());
        for (int i = 0; i < solucion.length(); i++)
        {
            juego.hacer_Paso(solucion[i]);
            estados.push_back(juego.get_Tablero());
        }

        paso_actual = 0;
        tablero->dibujar(estados[0], true);
        mensaje->setText(QString("¡El A* encontró la solución en %1 movimientos!").arg(solucion.length()));
        sonidos->tocar_Pista();
        actualizar_Controles();
        reproductor->start(650); // empieza a reproducirse solito
        boton_reproducir->setText("Pausa");
    }

    // convierte una letra de la solucion en flechita (hacia donde se mueve el hueco)
    static QString flecha(char letra){
        if (letra == 'w') return "↑";
        if (letra == 's') return "↓";
        if (letra == 'a') return "←";
        return "→";
    }

    // escribe "Paso x de n", las flechitas (la actual resaltada) y prende/apaga botones
    void actualizar_Controles(){
        bool hay = !solucion.empty();
        int total = solucion.length();
        boton_atras->setEnabled(hay && paso_actual > 0);
        boton_adelante->setEnabled(hay && paso_actual < total);
        boton_reiniciar->setEnabled(hay && paso_actual > 0);
        boton_reproducir->setEnabled(hay && paso_actual < total);
        if (!hay)
        {
            texto_paso->setText("Paso 0 de 0");
            texto_secuencia->setText("");
            return;
        }
        texto_paso->setText(QString("Paso %1 de %2").arg(paso_actual).arg(total));
        // flechitas: las que ya pasaron en blanco, la actual en amarillo y grande, las que faltan transparentes
        QString html = "";
        for (int i = 0; i < total; i++)
        {
            if (i == paso_actual - 1)
            {
                html += "<span style='color:#fff3b0; font-size:24px;'>" + flecha(solucion[i]) + "</span> ";
            } else if (i < paso_actual - 1) {
                html += "<span style='color:white;'>" + flecha(solucion[i]) + "</span> ";
            } else {
                html += "<span style='color:rgba(255,255,255,110);'>" + flecha(solucion[i]) + "</span> ";
            }
        }
        texto_secuencia->setText(html);
    }

    // ir a un paso (adelante o atras) y dibujarlo con animacion
    void ir_Al_Paso(int paso){
        if (paso < 0 || paso >= (int)estados.size())
        {
            return;
        }
        paso_actual = paso;
        tablero->dibujar(estados[paso_actual], true);
        sonidos->tocar_Clic();
        actualizar_Controles();
        if (paso_actual == (int)solucion.length()) // llegamos a la meta
        {
            reproductor->stop();
            boton_reproducir->setText("Reproducir");
            tablero->festejar();
            sonidos->tocar_Ganar();
            mensaje->setText("¡Meta alcanzada!");
        }
    }

    // apaga la reproduccion y borra la solucion vieja
    void detener_Solucion(){
        reproductor->stop();
        boton_reproducir->setText("Reproducir");
        solucion = "";
        estados.clear();
        paso_actual = 0;
        actualizar_Controles();
    }

public:
    Pantalla_Inteligente(Sonidos* los_sonidos, QWidget* padre = nullptr) : Pantalla_Base(":/FONDO.png", los_sonidos, padre){
        crear_Boton_Regresar();

        QLabel* titulo = Estilo_Cutie::crear_Texto("Modo inteligente", this, 36);
        titulo->adjustSize();
        titulo->move((width() - titulo->width()) / 2, 22);

        // ---- panel izquierdo para escribir los tableros ----
        QFrame* panel = new QFrame(this);
        panel->setObjectName("panel");
        panel->setStyleSheet("#panel {" + Estilo_Cutie::estilo_Panel() + "}");
        panel->setGeometry(60, 112, 480, 500);

        QVBoxLayout* columna = new QVBoxLayout(panel);
        columna->setContentsMargins(28, 20, 28, 20);
        columna->setSpacing(10);

        int inicio_por_defecto[3][3] = {{1, 2, 3}, {4, 0, 6}, {7, 5, 8}}; // el mismo del main de consola
        int meta_por_defecto[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 0}};

        QHBoxLayout* fila_tableros = new QHBoxLayout();
        fila_tableros->setSpacing(30);
        QVBoxLayout* lado_inicio = new QVBoxLayout();
        QVBoxLayout* lado_meta = new QVBoxLayout();
        QLabel* titulo_inicio = Estilo_Cutie::crear_Texto("Inicio", this, 21, false);
        QLabel* titulo_meta = Estilo_Cutie::crear_Texto("Meta", this, 21, false);
        titulo_inicio->setAlignment(Qt::AlignCenter);
        titulo_meta->setAlignment(Qt::AlignCenter);
        lado_inicio->addWidget(titulo_inicio);
        lado_meta->addWidget(titulo_meta);

        // el tablero grande se crea antes porque al_Editar lo usa
        tablero = new Tablero_Grafico(118, this);
        tablero->move(640, 112);
        tablero->set_Se_Puede_Tocar(false); // aqui no se juega, solo se mira

        // creamos los timers y controles antes de las casillas (al_Editar los usa)
        reproductor = new QTimer(this);
        connect(reproductor, &QTimer::timeout, this, [this](){ ir_Al_Paso(paso_actual + 1); });

        boton_reiniciar = Estilo_Cutie::crear_Boton("|◀", this, 17);
        boton_atras = Estilo_Cutie::crear_Boton("◀", this, 17);
        boton_reproducir = Estilo_Cutie::crear_Boton("Reproducir", this, 17);
        boton_adelante = Estilo_Cutie::crear_Boton("▶", this, 17);
        texto_paso = Estilo_Cutie::crear_Texto("Paso 0 de 0", this, 19);
        texto_secuencia = Estilo_Cutie::crear_Texto("", this, 18, false);
        mensaje = Estilo_Cutie::crear_Texto("", this, 17, false);

        lado_inicio->addLayout(crear_Rejilla(celdas_inicio, inicio_por_defecto));
        lado_meta->addLayout(crear_Rejilla(celdas_meta, meta_por_defecto));
        fila_tableros->addStretch();
        fila_tableros->addLayout(lado_inicio);
        fila_tableros->addLayout(lado_meta);
        fila_tableros->addStretch();
        columna->addLayout(fila_tableros);

        QHBoxLayout* fila_ayudas = new QHBoxLayout();
        QPushButton* boton_azar = Estilo_Cutie::crear_Boton("Inicio al azar", this, 17);
        QPushButton* boton_clasica = Estilo_Cutie::crear_Boton("Meta clásica", this, 17);
        fila_ayudas->addWidget(boton_azar);
        fila_ayudas->addWidget(boton_clasica);
        columna->addSpacing(6);
        columna->addLayout(fila_ayudas);
        connect(boton_azar, &QPushButton::clicked, this, &Pantalla_Inteligente::inicio_Al_Azar);
        connect(boton_clasica, &QPushButton::clicked, this, &Pantalla_Inteligente::meta_Clasica);

        QPushButton* boton_resolver = Estilo_Cutie::crear_Boton("Resolver con A*", this, 21);
        boton_resolver->setMinimumHeight(50);
        columna->addWidget(boton_resolver);
        connect(boton_resolver, &QPushButton::clicked, this, &Pantalla_Inteligente::resolver);

        mensaje->setWordWrap(true);
        mensaje->setAlignment(Qt::AlignCenter);
        mensaje->setStyleSheet("color: #fff3b0; background: transparent; border: none;");
        columna->addWidget(mensaje);
        columna->addStretch();
        QLabel* nota = Estilo_Cutie::crear_Texto("Escribe números del 0 al 8 sin repetir. El 0 es el hueco.", this, 14, false);
        nota->setWordWrap(true);
        nota->setAlignment(Qt::AlignCenter);
        nota->setStyleSheet("color: rgba(255,255,255,190); background: transparent; border: none;");
        columna->addWidget(nota);

        // ---- controles debajo del tablero grande ----
        int x = tablero->x();
        int ancho = tablero->width();
        // fila de botones: |◀  ◀  [ Reproducir ]  ▶   (del mismo ancho que el tablero)
        boton_reiniciar->setGeometry(x, 525, 62, 44);
        boton_atras->setGeometry(x + 72, 525, 62, 44);
        boton_reproducir->setGeometry(x + 144, 525, ancho - 216, 44);
        boton_adelante->setGeometry(x + ancho - 62, 525, 62, 44);
        texto_paso->setGeometry(x, 575, ancho, 30);
        texto_paso->setAlignment(Qt::AlignCenter);
        texto_secuencia->setGeometry(x - 40, 605, ancho + 80, 62);
        texto_secuencia->setWordWrap(true);
        texto_secuencia->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
        texto_secuencia->setTextFormat(Qt::RichText);

        connect(boton_reiniciar, &QPushButton::clicked, this, [this](){
            reproductor->stop();
            boton_reproducir->setText("Reproducir");
            ir_Al_Paso(0);
        });
        connect(boton_atras, &QPushButton::clicked, this, [this](){
            reproductor->stop();
            boton_reproducir->setText("Reproducir");
            ir_Al_Paso(paso_actual - 1);
        });
        connect(boton_adelante, &QPushButton::clicked, this, [this](){
            reproductor->stop();
            boton_reproducir->setText("Reproducir");
            ir_Al_Paso(paso_actual + 1);
        });
        connect(boton_reproducir, &QPushButton::clicked, this, [this](){
            if (reproductor->isActive()) // si se esta reproduciendo -> pausa
            {
                reproductor->stop();
                boton_reproducir->setText("Reproducir");
            } else {
                reproductor->start(650);
                boton_reproducir->setText("Pausa");
            }
        });

        al_Editar(); // dibuja el inicio por defecto y prende/apaga botones
    }

    // al salir pausamos la reproduccion
    void al_Salir() override {
        reproductor->stop();
        boton_reproducir->setText("Reproducir");
    }
};

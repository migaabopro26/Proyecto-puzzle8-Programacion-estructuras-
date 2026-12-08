#pragma once
#include <QFont>
#include <QFontDatabase>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QSequentialAnimationGroup>
#include <QPauseAnimation>
#include <QString>
#include <QColor>

using namespace std;

// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
// Estilo_Cutie: aqui juntamos TODO lo que tiene que ver con el look "cutie" del diseño
// (tamaños, letra, colores, botones con degradado, sombritas y avisos)
// asi todas las pantallas se ven iguales y si queremos cambiar un color se cambia en un solo lugar
// todo es static porque no necesitamos crear un objeto, solo usar las funciones
// ::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
class Estilo_Cutie
{
public:
    // tamaño de la ventana (las imagenes del diseño son de 1920x1080 y las escalamos a 16:9)
    static constexpr int ANCHO = 1200;
    static constexpr int ALTO = 675;

    // convierte una medida del diseño original (1920) a la medida de nuestra ventana (1200)
    static int escalar(int medida_del_diseno){
        return medida_del_diseno * ANCHO / 1920;
    }

    // nombre de la letra que vamos a usar
    // si algun dia ponen la letra del diseño como recurso ":/fuente.ttf" la carga sola,
    // si no, usamos "Segoe Print" que viene en Windows y es redondita tipo escrita a mano
    static QString familia_De_Letra(){
        static QString familia = ""; // static local: se calcula una sola vez y se recuerda
        if (familia.isEmpty())
        {
            int id = QFontDatabase::addApplicationFont(":/fuente.ttf"); // -1 si no existe
            if (id >= 0 && !QFontDatabase::applicationFontFamilies(id).isEmpty())
            {
                familia = QFontDatabase::applicationFontFamilies(id).at(0);
            } else {
                familia = "Segoe Print";
            }
        }
        return familia;
    }

    // regresa la letra cutie del tamaño que pidamos (en pixeles)
    static QFont fuente(int tamano, bool negrita = true){
        QFont letra(familia_De_Letra());
        letra.setPixelSize(tamano);
        letra.setBold(negrita);
        letra.setStyleStrategy(QFont::PreferAntialias); // bordes suavecitos
        return letra;
    }

    // colores sacados del diseño (morado, rosa, durazno y el azul marino de los numeros)
    static QColor morado_Oscuro() { return QColor(58, 22, 98); }
    static QColor rosa() { return QColor(240, 108, 155); }
    static QColor durazno() { return QColor(249, 207, 125); }
    static QColor azul_Numeros() { return QColor(31, 29, 119); }

    // recorta un pedazo de una imagen (por ejemplo un solo cuadrito de cuadritos.png)
    static QPixmap recortar(const QString& ruta, const QRect& pedazo){
        QPixmap imagen(ruta);
        return imagen.copy(pedazo);
    }

    // le pone una sombrita suave a cualquier widget para que se "despegue" del fondo
    static void poner_Sombra(QWidget* widget, int difuminado = 18, QColor color = QColor(50, 10, 80, 150)){
        QGraphicsDropShadowEffect* sombra = new QGraphicsDropShadowEffect(widget);
        sombra->setBlurRadius(difuminado);
        sombra->setOffset(0, 3);
        sombra->setColor(color);
        widget->setGraphicsEffect(sombra); // el widget se vuelve dueño de la sombra
    }

    // estilo QSS (parecido a CSS) para los botones de texto: pildora con el degradado de los cuadritos
    static QString estilo_Boton(){
        return
            "QPushButton {"
            "  color: white; border: 2px solid rgba(255,255,255,150); border-radius: 21px;"
            "  padding: 6px 22px;"
            "  background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
            "     stop:0 #a35fb5, stop:0.55 #f06c9b, stop:1 #f9cf7d);"
            "}"
            "QPushButton:hover {"
            "  border: 2px solid white;"
            "  background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
            "     stop:0 #b673c8, stop:0.55 #ff86b0, stop:1 #ffe09a);"
            "}"
            "QPushButton:pressed { padding-top: 9px; padding-bottom: 3px; }"
            "QPushButton:checked {"
            "  border: 3px solid #fff3b0;"
            "  background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
            "     stop:0 #7d3c98, stop:1 #e0568a);"
            "}"
            "QPushButton:disabled {"
            "  color: rgba(255,255,255,130); border: 2px solid rgba(255,255,255,70);"
            "  background: rgba(255,255,255,45);"
            "}";
    }

    // crea un boton de texto ya con letra, estilo y manita al pasar el mouse
    static QPushButton* crear_Boton(const QString& texto, QWidget* padre, int tamano_letra = 19){
        QPushButton* boton = new QPushButton(texto, padre);
        boton->setFont(fuente(tamano_letra));
        boton->setStyleSheet(estilo_Boton());
        boton->setCursor(Qt::PointingHandCursor);
        boton->setFocusPolicy(Qt::NoFocus); // para que las flechas del teclado no se las robe el boton
        return boton;
    }

    // estilo del "panel de cristal": blanco transparente con borde y esquinas redondas
    static QString estilo_Panel(){
        return "background: rgba(255,255,255,38); border: 2px solid rgba(255,255,255,120); border-radius: 26px;";
    }

    // crea una etiqueta de texto blanco con la letra cutie y una sombrita
    static QLabel* crear_Texto(const QString& texto, QWidget* padre, int tamano = 20, bool con_sombra = true){
        QLabel* etiqueta = new QLabel(texto, padre);
        etiqueta->setFont(fuente(tamano));
        etiqueta->setStyleSheet("color: white; background: transparent; border: none;");
        if (con_sombra)
        {
            poner_Sombra(etiqueta, 12, QColor(60, 15, 90, 170));
        }
        return etiqueta;
    }

    // avisito tipo "toast": aparece abajo, se queda un ratito y se desvanece solo
    static void mostrar_Aviso(QWidget* padre, const QString& texto){
        QLabel* aviso = new QLabel(texto, padre);
        aviso->setFont(fuente(18));
        aviso->setAlignment(Qt::AlignCenter);
        aviso->setStyleSheet(
            "color: white; padding: 10px 26px; border-radius: 22px;"
            "border: 2px solid rgba(255,255,255,170);"
            "background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 rgba(125,60,152,235), stop:1 rgba(240,108,155,235));");
        aviso->adjustSize(); // que mida lo que mide el texto
        aviso->move((padre->width() - aviso->width()) / 2, padre->height() - aviso->height() - 28);
        aviso->setAttribute(Qt::WA_TransparentForMouseEvents); // que no estorbe los clics
        aviso->show();
        aviso->raise(); // hasta arriba de todo

        // animacion: aparece (0 -> 1), espera, y se desvanece (1 -> 0)
        QGraphicsOpacityEffect* opacidad = new QGraphicsOpacityEffect(aviso);
        aviso->setGraphicsEffect(opacidad);
        QSequentialAnimationGroup* secuencia = new QSequentialAnimationGroup(aviso);
        QPropertyAnimation* aparecer = new QPropertyAnimation(opacidad, "opacity");
        aparecer->setDuration(220);
        aparecer->setStartValue(0.0);
        aparecer->setEndValue(1.0);
        QPropertyAnimation* desaparecer = new QPropertyAnimation(opacidad, "opacity");
        desaparecer->setDuration(450);
        desaparecer->setStartValue(1.0);
        desaparecer->setEndValue(0.0);
        secuencia->addAnimation(aparecer);
        secuencia->addPause(2200);
        secuencia->addAnimation(desaparecer);
        QObject::connect(secuencia, &QSequentialAnimationGroup::finished, aviso, &QLabel::deleteLater); // al final se borra solo
        secuencia->start();
    }
};

#include <QApplication>
#include <QPropertyAnimation>
#include <cstdlib>
#include <ctime>
#include "ventanaprincipal.h"

using namespace std;

// punto de entrada de la version GRAFICA (la de consola de Nancy quedo en main_consola.cpp)
int main(int argc, char *argv[])
{
    QApplication aplicacion(argc, argv); // arranca Qt (eventos, ventanas, etc.)
    srand(time(0)); // semilla del azar para que revolver() no salga igual cada vez

    VentanaPrincipal ventana;
    ventana.setWindowOpacity(0.0); // empieza invisible...
    ventana.show();

    // ...y aparece suavecito en medio segundo
    QPropertyAnimation aparecer(&ventana, "windowOpacity");
    aparecer.setDuration(500);
    aparecer.setStartValue(0.0);
    aparecer.setEndValue(1.0);
    aparecer.start();

    return aplicacion.exec(); // ciclo de eventos: aqui se queda hasta que se cierra la ventana
}

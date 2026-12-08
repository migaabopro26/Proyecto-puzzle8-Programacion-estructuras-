cmake_minimum_required(VERSION 3.19)
project(puzzle8 LANGUAGES CXX)

# Qt: Widgets para las ventanas y Multimedia para los soniditos
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Multimedia)

qt_standard_project_setup()

qt_add_executable(puzzle8
    WIN32 MACOSX_BUNDLE
    main.cpp
    # logica (Nancy)
    Tablero.h
    Jugador.h
    Modo_de_Juego.h
    Modo_manual.h
    Modo_Inteligente.h
    # parte grafica
    ventanaprincipal.h
    Estilo_Cutie.h
    Sonidos.h
    Boton_Imagen.h
    Tablero_Grafico.h
    Pantalla_Base.h
    Pantalla_Inicio.h
    Pantalla_Menu.h
    Pantalla_Manual.h
    Pantalla_Inteligente.h
    Pantalla_Score.h
    Pantalla_Ayuda.h
    Pantalla_Ganar.h
)

# recursos: las imagenes del diseño y los sonidos van "dentro" del .exe (se usan como ":/FONDO.png")
qt_add_resources(puzzle8 "recursos"
    PREFIX "/"
    FILES
        FONDO.png
        principal.png
        ganar.png
        registrar.png
        cuadritos.png
        5.png
        6.png
        7.png
        8.png
        9.png
        10.png
        11.png
        sonidos/clic.wav
        sonidos/error.wav
        sonidos/pista.wav
        sonidos/ganar.wav
        sonidos/boton.wav
)

target_link_libraries(puzzle8
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Multimedia
)

install(TARGETS puzzle8
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET puzzle8
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

cmake_minimum_required(VERSION 3.19)
project(puzzle8 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(puzzle8
    WIN32 MACOSX_BUNDLE
    main.cpp
    ventanaprincipal.cpp
    ventanaprincipal.h
    ventanaprincipal.ui
)

target_link_libraries(puzzle8
    PRIVATE
        Qt::Core
        Qt::Widgets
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

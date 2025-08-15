QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    JSON/JsonAndInfoManager.cpp \
    interfaccia_grafica/CardWidget.cpp \
    interfaccia_grafica/DetailWidget.cpp \
    interfaccia_grafica/EditWidget.cpp \
    interfaccia_grafica/LibroEditWidget.cpp \
    interfaccia_grafica/LibroListView.cpp \
    interfaccia_grafica/ListWidget.cpp \
    interfaccia_grafica/MediaEditInjector.cpp \
    interfaccia_grafica/MediaEditWidget.cpp \
    interfaccia_grafica/MediaTypeSelector.cpp \
    interfaccia_grafica/MediaWidget.cpp \
    interfaccia_grafica/MusicaEditWidget.cpp \
    interfaccia_grafica/MusicaListView.cpp \
    interfaccia_grafica/SearchWidget.cpp \
    interfaccia_grafica/VideoLezioneEditWidget.cpp \
    interfaccia_grafica/VideoLezioneListView.cpp \
    main.cpp \
    interfaccia_grafica/mainwindow.cpp \
    modello_logico/Libro.cpp \
    modello_logico/Media.cpp \
    modello_logico/Musica.cpp \
    modello_logico/VideoLezione.cpp

HEADERS += \
    JSON/JsonAndInfoManager.h \
    interfaccia_grafica/CardWidget.h \
    interfaccia_grafica/DetailWidget.h \
    interfaccia_grafica/EditWidget.h \
    interfaccia_grafica/LibroEditWidget.h \
    interfaccia_grafica/LibroListView.h \
    interfaccia_grafica/ListWidget.h \
    interfaccia_grafica/MediaEditInjector.h \
    interfaccia_grafica/MediaEditWidget.h \
    interfaccia_grafica/MediaTypeSelector.h \
    interfaccia_grafica/MediaVisitor.h \
    interfaccia_grafica/MediaWidget.h \
    interfaccia_grafica/MusicaEditWidget.h \
    interfaccia_grafica/MusicaListView.h \
    interfaccia_grafica/SearchWidget.h \
    interfaccia_grafica/VideoLezioneEditWidget.h \
    interfaccia_grafica/VideoLezioneListView.h \
    interfaccia_grafica/mainwindow.h \
    modello_logico/Libro.h \
    modello_logico/Media.h \
    modello_logico/Musica.h \
    modello_logico/VideoLezione.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path){ INSTALLS += target}

RESOURCES += \
    Resources.qrc

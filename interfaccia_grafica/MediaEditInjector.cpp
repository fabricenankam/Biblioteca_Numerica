#include "interfaccia_grafica/MediaEditInjector.h"

MediaEditInjector::MediaEditInjector(LibroEditWidget& libroEditWidget, VideoLezioneEditWidget& videoLezioneEditWidget,
                                     MusicaEditWidget& musicaEditWidget)
    : libroEditWidget(libroEditWidget), videoLezioneEditWidget(videoLezioneEditWidget), musicaEditWidget(musicaEditWidget) {}

void MediaEditInjector::visit(Libro* libro) {
    libroEditWidget.setValues(*libro);
}

void MediaEditInjector::visit(VideoLezione* videoLezione) {
    videoLezioneEditWidget.setValues(*videoLezione);
}

void MediaEditInjector::visit(Musica* musica) {
    musicaEditWidget.setValues(*musica);
}

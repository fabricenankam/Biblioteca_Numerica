#ifndef MEDIAEDITINJECTOR_H
#define MEDIAEDITINJECTOR_H

#include "interfaccia_grafica/MediaVisitor.h"
#include "interfaccia_grafica/LibroEditWidget.h"
#include "interfaccia_grafica/VideoLezioneEditWidget.h"
#include "interfaccia_grafica/MusicaEditWidget.h"

class MediaEditInjector : public MediaVisitor {

private:
    LibroEditWidget& libroEditWidget;
    VideoLezioneEditWidget& videoLezioneEditWidget;
    MusicaEditWidget& musicaEditWidget;

public:
    MediaEditInjector(LibroEditWidget& libroEditWidget, VideoLezioneEditWidget& videoLezioneEditWidget, MusicaEditWidget& musicaEditWidget);

    void visit(Libro* libro) override;
    void visit(VideoLezione* videoLezione) override;
    void visit(Musica* musica) override;

};



#endif // MEDIAEDITINJECTOR_H

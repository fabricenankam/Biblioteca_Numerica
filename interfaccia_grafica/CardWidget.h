#ifndef CARDWIDGET_H
#define CARDWIDGET_H

#include <QWidget>
#include <QLabel>
#include "interfaccia_grafica/MediaVisitor.h"
#include "modello_logico/Media.h"

class CardWidget : public QWidget, public MediaVisitor {
Q_OBJECT

private:
    QLabel* icon;
    QLabel* titoloLabel;
    QLabel* codiceLabel;
    Media& media;

public:
    CardWidget(Media& media, QWidget* parent = nullptr);

    void visit(Libro* libro);
    void visit(VideoLezione* videolezione);
    void visit(Musica* musica);

    unsigned int getMediaCodice() const;
    QString getTitolo() const;
    const Media& getMedia() const;

};

#endif // CARDWIDGET_H

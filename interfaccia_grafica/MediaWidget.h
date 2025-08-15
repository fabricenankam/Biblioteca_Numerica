#ifndef MEDIAWIDGET_H
#define MEDIAWIDGET_H

#include "modello_logico/Media.h"
#include <QWidget>

class MediaWidget : public QWidget{
    Q_OBJECT

public:
    explicit MediaWidget(QWidget* parent = nullptr);
    virtual ~MediaWidget() = default;

    virtual Media* createAMedia(unsigned int codice, QString titolo, QString autore, QString immagine) = 0;

};

#endif // MEDIAWIDGET_H

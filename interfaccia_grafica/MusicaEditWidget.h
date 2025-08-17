#ifndef MUSICAEDITWIDGET_H
#define MUSICAEDITWIDGET_H

#include "interfaccia_grafica/MediaWidget.h"
#include <QLineEdit>
#include <QSpinBox>

class MusicaEditWidget : public MediaWidget{
    Q_OBJECT

private:
    QLineEdit* produttoreInput;
    QSpinBox* annoInput;
    QDoubleSpinBox* dimensInput;


public:
    explicit MusicaEditWidget(QWidget* parent = nullptr);

    Media* createAMedia(unsigned int codice, QString titolo, QString autore, QString immagine);
    void setValues(Musica& musica);
    bool inputsValidation() const;

};

#endif // MUSICAEDITWIDGET_H

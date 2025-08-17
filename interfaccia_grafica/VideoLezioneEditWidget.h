#ifndef VIDEOLEZIONEEDITWIDGET_H
#define VIDEOLEZIONEEDITWIDGET_H

#include "interfaccia_grafica/MediaWidget.h"
#include <QLineEdit>

class VideoLezioneEditWidget : public MediaWidget{
    Q_OBJECT

private:
    QLineEdit* universitaInput;
    QLineEdit* annoAcademInput;
    QLineEdit* corsoInput;


public:
    explicit VideoLezioneEditWidget(QWidget* parent = nullptr);

    Media* createAMedia(unsigned int codice, QString titolo, QString autore, QString immagine);
    void setValues(VideoLezione& vidooLezione);
    bool inputsValidation() const;

};


#endif // VIDEOLEZIONEEDITWIDGET_H

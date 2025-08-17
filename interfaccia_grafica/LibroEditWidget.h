#ifndef LIBROEDITWIDGET_H
#define LIBROEDITWIDGET_H

#include "interfaccia_grafica/MediaWidget.h"
#include <QSpinBox>
#include <QLineEdit>

class LibroEditWidget : public MediaWidget{
    Q_OBJECT

private:
    QSpinBox* pagineInput;
    QLineEdit* editoreInput;


public:
    explicit LibroEditWidget(QWidget* parent = nullptr);

    Media* createAMedia(unsigned int codice, QString titolo, QString autore, QString immagine);
    void setValues(Libro& libro);
    bool inputsValidation() const;

};

#endif // LIBROEDITWIDGET_H

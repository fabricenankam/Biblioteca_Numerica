#include "interfaccia_grafica/LibroEditWidget.h"
#include "modello_logico/Libro.h"
#include <QVBoxLayout>
#include <QFormLayout>

LibroEditWidget::LibroEditWidget(QWidget* parent) : MediaWidget(parent){
    QVBoxLayout* layout = new QVBoxLayout(this);

    QFormLayout* inputsLayout = new QFormLayout();
    inputsLayout->setLabelAlignment(Qt::AlignLeft);
    layout->addLayout(inputsLayout);

    pagineInput = new QSpinBox();
    pagineInput->setRange(50, 500);
    inputsLayout->addRow("Pagine", pagineInput);

    editoreInput = new QLineEdit();
    editoreInput->setPlaceholderText("Editore del media");
    inputsLayout->addRow("Editore", editoreInput);

    setLayout(layout);
}

Media* LibroEditWidget::createAMedia(unsigned int codice, QString titolo, QString autore, QString immagine){
    return new Libro(codice, titolo, autore, immagine,editoreInput->text(),pagineInput->value());
}

void LibroEditWidget::setValues(Libro& libro) {
    pagineInput->setValue(libro.getPagine());
    editoreInput->setText(libro.getEditore());
}

bool LibroEditWidget::inputsValidation() const{
    if(editoreInput->text().isEmpty()){
        return false;
    }else return true;
}


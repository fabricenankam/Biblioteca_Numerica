#include "interfaccia_grafica/MusicaEditWidget.h"
#include "modello_logico/Musica.h"
#include <QVBoxLayout>
#include <QFormLayout>

MusicaEditWidget::MusicaEditWidget(QWidget* parent) : MediaWidget(parent){
    QVBoxLayout* layout = new QVBoxLayout(this);

    QFormLayout* inputsLayout = new QFormLayout();
    inputsLayout->setLabelAlignment(Qt::AlignLeft);
    layout->addLayout(inputsLayout);

    produttoreInput = new QLineEdit();
    produttoreInput->setPlaceholderText("Produttore del media");
    inputsLayout->addRow("Produttore", produttoreInput);

    annoInput = new QSpinBox();
    annoInput->setRange(1900, 2050);
    inputsLayout->addRow("Anno", annoInput);

    dimensInput = new QDoubleSpinBox();
    dimensInput->setRange(0.1, 30.0);
    dimensInput->setDecimals(1);
    inputsLayout->addRow("Dimensione_MB", dimensInput);

    setLayout(layout);
}

Media* MusicaEditWidget::createAMedia(unsigned int codice, QString titolo, QString autore, QString immagine){
    return new Musica(codice,titolo,autore,immagine,produttoreInput->text(),annoInput->value(),dimensInput->value());
}

void MusicaEditWidget::setValues(Musica& musica) {
    produttoreInput->setText(musica.getProduttore());
    annoInput->setValue(musica.getAnno());
    dimensInput->setValue(musica.getDimensione_MB());
}

bool MusicaEditWidget::inputsValidation() const{
    return true;
}






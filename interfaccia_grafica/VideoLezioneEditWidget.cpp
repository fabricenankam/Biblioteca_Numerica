#include "interfaccia_grafica/VideoLezioneEditWidget.h"
#include "modello_logico/VideoLezione.h"
#include <QVBoxLayout>
#include <QFormLayout>

VideoLezioneEditWidget::VideoLezioneEditWidget(QWidget* parent) : MediaWidget(parent){
    QVBoxLayout* layout = new QVBoxLayout(this);

    QFormLayout* inputsLayout = new QFormLayout();
    inputsLayout->setLabelAlignment(Qt::AlignLeft);
    layout->addLayout(inputsLayout);

    universitaInput = new QLineEdit();
    universitaInput->setPlaceholderText("Universita");
    inputsLayout->addRow("Universita", universitaInput);

    annoAcademInput = new QLineEdit();
    annoAcademInput->setPlaceholderText("Anno Accademico");
    inputsLayout->addRow("Anno Accademico", annoAcademInput);

    corsoInput = new QLineEdit();
    corsoInput->setPlaceholderText("Nome del Corso");
    inputsLayout->addRow("Corso", corsoInput);

    setLayout(layout);
}

Media* VideoLezioneEditWidget::createAMedia(unsigned int codice, QString titolo, QString autore, QString immagine){
    return new VideoLezione(codice,titolo,autore,immagine,universitaInput->text(),corsoInput->text(),annoAcademInput->text());
}

void VideoLezioneEditWidget::setValues(VideoLezione& videoLezione) {
    universitaInput->setText(videoLezione.getUniversita());
    annoAcademInput->setText(videoLezione.getAnnoAccademico());
    corsoInput->setText(videoLezione.getCorso());
}

bool VideoLezioneEditWidget::inputsValidation() const{
    return true;
}



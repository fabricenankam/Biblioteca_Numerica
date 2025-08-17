#include "interfaccia_grafica/MediaEditWidget.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QObject>
#include <QFileDialog>
#include <QMessageBox>
#include <QCoreApplication>

MediaEditWidget::MediaEditWidget(QWidget* parent) : QWidget(parent){
    QVBoxLayout* layout = new QVBoxLayout(this);

    QFormLayout* inputsLayout = new QFormLayout();
    inputsLayout->setLabelAlignment(Qt::AlignLeft);
    layout->addLayout(inputsLayout);

    codiceInput = new QSpinBox();
    codiceInput->setRange(100, 2000);
    inputsLayout->addRow("Codice", codiceInput);

    titoloInput = new QLineEdit();
    titoloInput->setPlaceholderText("Titolo del media");
    inputsLayout->addRow("Titolo", titoloInput);

    autoreInput = new QLineEdit();
    autoreInput->setPlaceholderText("Autore del media");
    inputsLayout->addRow("Autore", autoreInput);

    imageSelection = new QPushButton("Sfoglia");
    inputsLayout->addRow("Immagine", imageSelection);


    connect(imageSelection, &QPushButton::pressed, this, &MediaEditWidget::imageLoading);

    setLayout(layout);

}

unsigned int MediaEditWidget::getCodiceInput() const{
    return codiceInput->value();
}

QString MediaEditWidget::getTitoloInput() const{
    return titoloInput->text();
}

QString MediaEditWidget::getAutoreInput() const{
    return autoreInput->text();
}

QString MediaEditWidget::getSelectedImage() const{
    return selectedImage;
}

QSpinBox* MediaEditWidget::getCodiceSpin() const{
    return codiceInput;
}

QLineEdit* MediaEditWidget::getTitoloLine() const{
    return titoloInput;
}
QLineEdit* MediaEditWidget::getAutoreLine() const{
    return autoreInput;
}

void MediaEditWidget::imageLoading(){
    // Apertura File dialog per selezionare immagine
    QString filePath = QFileDialog::getOpenFileName(this,"Seleziona immagine","","Immagini (*.png *.jpg *.jpeg)");
    if (filePath.isEmpty()) {
        QMessageBox::information(nullptr, "Apertura File", "Nessun immagine Selezionato!");
        return;
    }
    // Percorso per salvare immagini
    QDir dir(QCoreApplication::applicationDirPath());
    dir.cdUp(); dir.cdUp(); dir.cdUp();
    QString destPath = dir.absolutePath() + "/Immagini";

    // salvare immagine in questa destinazione (si puo' cambiare nome)
    QString destFilePath = destPath + "/" + QFileInfo(filePath).fileName();
    if (QFile::exists(destFilePath)) {
        QMessageBox::information(this, "Informazione", "Immagine gia' esistente!");
        selectedImage = destFilePath;
    } else {
        if (!QFile::copy(filePath, destFilePath)) {
            QMessageBox::warning(this, "Errore", "Immagine non salvato");
            return;
        }
        selectedImage = destFilePath;
    }
}
















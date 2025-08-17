#include "interfaccia_grafica/DetailWidget.h"
#include "modello_logico/Libro.h"
#include "modello_logico/VideoLezione.h"
#include "modello_logico/Musica.h"
#include <QLabel>
#include <QMessageBox>

DetailWidget::DetailWidget(QWidget* parent) : QWidget(parent) {
    detailLayout = new QVBoxLayout(this);
    mediaLayout = new QHBoxLayout();
    bottomLayout = new QHBoxLayout();

    editButton = new QPushButton("Modifica");
    deleteButton = new QPushButton("Cancella");
    editButton->setStyleSheet("QPushButton { font-size: 14px; }");
    deleteButton->setStyleSheet("QPushButton { font-size: 14px; }");
    editButton->setFixedSize(80, 30);
    deleteButton->setFixedSize(80,30);

    bottomLayout->addWidget(editButton);
    bottomLayout->addWidget(deleteButton);

    detailLayout->addLayout(mediaLayout);
    detailLayout->addLayout(bottomLayout);
    setLayout(detailLayout);

    connect(editButton, &QPushButton::clicked, this, &DetailWidget::onEditButtonClick);
    connect(deleteButton, &QPushButton::clicked, this, &DetailWidget::onDeleteButtonClick);

}

void DetailWidget::clearLayout(QLayout* layout) {
    if (!layout) {
        return;
    }
    while (QLayoutItem* item = layout->takeAt(0)) {
        if (QWidget* widget = item->widget()) {
            delete widget;
        } else if (QLayout* childLayout = item->layout()) {
            clearLayout(childLayout);
        }
        delete item;
    }
}

void DetailWidget::displayInfo(Media& media){
    clearLayout(mediaLayout);
    media.accept(this);
    codice = media.getCodice();
}

void DetailWidget::visit(Libro* libro){
    QHBoxLayout* layout = new QHBoxLayout();
    layout->setAlignment(Qt::AlignCenter);

    QLabel* imageLibro = new QLabel;
    if (!(libro->getImmagine().isEmpty())) {
        QPixmap image(libro->getImmagine());
        if (!image.isNull()) {
            imageLibro->setPixmap(image.scaled(250, 400, Qt::KeepAspectRatio));
            imageLibro->setAlignment(Qt::AlignLeft);
        } else {
            imageLibro->setText("Immagine non trovato!");
            imageLibro->setAlignment(Qt::AlignCenter);
        }
    }
    layout->addWidget(imageLibro);
    layout->addStretch(2);

    QVBoxLayout* infosLayout = new QVBoxLayout();
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Codice :</b> " + QString::number(libro->getCodice())));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Titolo :</b> " + libro->getTitolo()));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Autore :</b> " + libro->getAutore()));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Pagine :</b> " + QString::number(libro->getPagine())));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Editore:</b> " + libro->getEditore()));
    layout->addLayout(infosLayout);
   layout->addStretch(2);

    mediaLayout->addLayout(layout);
    mediaLayout->addSpacing(15);
}


void DetailWidget::visit(VideoLezione* videoLezione){
    QHBoxLayout* layout = new QHBoxLayout();
    layout->setAlignment(Qt::AlignCenter);

    QLabel* imageVideoLezione = new QLabel;
    if (!(videoLezione->getImmagine().isEmpty())) {
        QPixmap image(videoLezione->getImmagine());
        if (!image.isNull()) {
            imageVideoLezione->setPixmap(image.scaled(250, 400, Qt::KeepAspectRatio));
            imageVideoLezione->setAlignment(Qt::AlignLeft);
        } else {
            imageVideoLezione->setText("Immagine non trovato!");
            imageVideoLezione->setAlignment(Qt::AlignCenter);
        }
    }
    layout->addWidget(imageVideoLezione);
    layout->addStretch(2);

    QVBoxLayout* infosLayout = new QVBoxLayout();
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Codice :</b> " + QString::number(videoLezione->getCodice())));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Titolo :</b> " + videoLezione->getTitolo()));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Autore :</b> " + videoLezione->getAutore()));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Universita' :</b> " + videoLezione->getUniversita()));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Anno Academico :</b> " + videoLezione->getAnnoAccademico()));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Corso :</b> " + videoLezione->getCorso()));
    layout->addLayout(infosLayout);
    layout->addStretch(1);

    mediaLayout->addLayout(layout);
    mediaLayout->addSpacing(15);

}

void DetailWidget::visit(Musica* musica){
    QHBoxLayout* layout = new QHBoxLayout();
    layout->setAlignment(Qt::AlignCenter);

    QLabel* imageMusica = new QLabel;
    if (!(musica->getImmagine().isEmpty())) {
        QPixmap image(musica->getImmagine());
        if (!(image.isNull())) {
            imageMusica->setPixmap(image.scaled(250, 400, Qt::KeepAspectRatio));
            imageMusica->setAlignment(Qt::AlignLeft);
        } else {
            imageMusica->setText("Immagine non trovato!");
            imageMusica->setAlignment(Qt::AlignCenter);
        }
    }
    layout->addWidget(imageMusica);
    layout->addStretch(2);

    QVBoxLayout* infosLayout = new QVBoxLayout();
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Codice :</b> " + QString::number(musica->getCodice())));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Titolo :</b> " + musica->getTitolo()));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Autore :</b> " + musica->getAutore()));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Produttore :</b> " + musica->getProduttore()));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Anno :</b> " + QString::number(musica->getAnno())));
    infosLayout->addWidget(new QLabel("<span style='font-size:16px'><b>Dimensione_MB :</b> " + QString::number(musica->getDimensione_MB())));
    layout->addLayout(infosLayout);
    layout->addStretch(1);

    mediaLayout->addLayout(layout);
    mediaLayout->addSpacing(15);
}

void DetailWidget::onEditButtonClick(){
    if(mediaLayout->isEmpty()){
        QMessageBox::warning(this, "Attenzione", "Nessun Media selezionato.");
        return;
    }
    emit showEditWindow(codice);
}

void DetailWidget::onDeleteButtonClick(){
    if(mediaLayout->isEmpty()){
        QMessageBox::warning(this, "Attenzione", "Nessun Media selezionato.");
        return;
    }
    emit deleteMedia(codice);
    clearLayout(mediaLayout);
}



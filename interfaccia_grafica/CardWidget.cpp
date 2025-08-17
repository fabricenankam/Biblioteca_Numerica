#include "interfaccia_grafica/CardWidget.h"
#include "modello_logico/Libro.h"
#include "modello_logico/VideoLezione.h"
#include "modello_logico/Musica.h"
#include <QIcon>
#include <QVBoxLayout>

CardWidget::CardWidget(Media& media, QWidget* parent) : QWidget(parent), media(media){
    media.accept(this);
}

void CardWidget::visit(Libro* libro){
    setFixedSize(300,70);
    icon = new QLabel();

    icon->setPixmap(QIcon(":/Resources/Immagini/libro.png").pixmap(40, 40));
    titoloLabel = new QLabel(libro->getTitolo());
    titoloLabel->setStyleSheet("font-weight: bold; font-size: 14px");
    titoloLabel->setWordWrap(false);
    titoloLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    QFontMetrics fontMetrics(titoloLabel->font());
    QString elidedText = fontMetrics.elidedText(libro->getTitolo(), Qt::ElideRight, titoloLabel->width());
    titoloLabel->setText(elidedText);

    codiceLabel = new QLabel(QString::number(libro->getCodice()));
    codiceLabel->setStyleSheet("font-style: italic; font-size: 11px");

    QVBoxLayout* textLayout = new QVBoxLayout();
    textLayout->addWidget(titoloLabel);
    textLayout->addWidget(codiceLabel);

    QHBoxLayout* cardLayout = new QHBoxLayout();
    cardLayout->addWidget(icon);
    cardLayout->addLayout(textLayout);
    setLayout(cardLayout);
}

void CardWidget::visit(VideoLezione* videoLezione){
    setFixedSize(300,70);
    icon = new QLabel();
    icon->setPixmap(QIcon(":/Resources/Immagini/videoLezione.png").pixmap(40, 40));
    titoloLabel = new QLabel(videoLezione->getTitolo());
    titoloLabel->setStyleSheet("font-weight: bold; font-size: 14px");
    titoloLabel->setWordWrap(false);
    titoloLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    QFontMetrics fontMetrics(titoloLabel->font());
    QString elidedText = fontMetrics.elidedText(videoLezione->getTitolo(), Qt::ElideRight, titoloLabel->width());
    titoloLabel->setText(elidedText);

    codiceLabel = new QLabel(QString::number(videoLezione->getCodice()));
    codiceLabel->setStyleSheet("font-style: italic; font-size: 11px");

    QVBoxLayout* textLayout = new QVBoxLayout();
    textLayout->addWidget(titoloLabel);
    textLayout->addWidget(codiceLabel);

    QHBoxLayout* cardLayout = new QHBoxLayout();
    cardLayout->addWidget(icon);
    cardLayout->addLayout(textLayout);

    setLayout(cardLayout);
}

void CardWidget::visit(Musica* musica){
    setFixedSize(300,70);
    icon = new QLabel();
    icon->setPixmap(QIcon(":/Resources/Immagini/musica.png").pixmap(40, 40));
    titoloLabel = new QLabel(musica->getTitolo());
    titoloLabel->setStyleSheet("font-weight: bold; font-size: 14px");
    titoloLabel->setWordWrap(false);
    titoloLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    QFontMetrics fontMetrics(titoloLabel->font());
    QString elidedText = fontMetrics.elidedText(musica->getTitolo(), Qt::ElideRight, titoloLabel->width());
    titoloLabel->setText(elidedText);

    codiceLabel = new QLabel(QString::number(musica->getCodice()));
    codiceLabel->setStyleSheet("font-style: italic; font-size: 11px");

    QVBoxLayout* textLayout = new QVBoxLayout();
    textLayout->addWidget(titoloLabel);
    textLayout->addWidget(codiceLabel);

    QHBoxLayout* cardLayout = new QHBoxLayout();
    cardLayout->addWidget(icon);
    cardLayout->addLayout(textLayout);

    setLayout(cardLayout);
}

unsigned int CardWidget::getMediaCodice() const{
    return media.getCodice();
}

QString CardWidget::getTitolo() const{
    return media.getTitolo();
}

Media* CardWidget::getMedia() const{
    return &media;
}




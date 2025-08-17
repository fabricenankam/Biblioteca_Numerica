#include "interfaccia_grafica/EditWidget.h"
#include "interfaccia_grafica/MediaEditWidget.h"
#include "interfaccia_grafica/MediaTypeSelector.h"
#include "interfaccia_grafica/MediaEditInjector.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QMessageBox>

EditWidget::EditWidget(Media* media, JsonAndInfoManager* jsonManager, QWidget* parent)
    : QWidget(parent), currentMedia(media), jsonManager(jsonManager){
    setupEditWidget();
}

void EditWidget::setupEditWidget(){
    QVBoxLayout* editLayout = new QVBoxLayout(this);

    QFormLayout* inputsLayout = new QFormLayout();
    inputsLayout->setLabelAlignment(Qt::AlignLeft);

    topLabel = new QLabel("<span style='font-size:22px'><b>Creazione / Modifica Media</b>");
    topLabel->setAlignment(Qt::AlignCenter);
    mediaInput = new QComboBox();

    editLayout->addWidget(topLabel);
    editLayout->addLayout(inputsLayout);

    mediaInput->addItems(QStringList() << "Libro" << "VideoLezione" << "Musica");
    inputsLayout->addRow("Media", mediaInput);

    // Widget per la parte comune
    commonInfos = new MediaEditWidget();

    // StackedLayout per le parti specifici
    specificInfos = new QStackedLayout();

    editLayout->addWidget(commonInfos);
    editLayout->addLayout(specificInfos);

    // Widget per Libro
    LibroEditWidget* libroWidget = new LibroEditWidget();
    specificInfos->addWidget(libroWidget);
    editWidgets.push_back(libroWidget);

    // Widget per VideoLezione
    VideoLezioneEditWidget* videoLezioneWidget = new VideoLezioneEditWidget();
    specificInfos->addWidget(videoLezioneWidget);
    editWidgets.push_back(videoLezioneWidget);

    // Widget per Musica
    MusicaEditWidget* musicaWidget = new MusicaEditWidget();
    specificInfos->addWidget(musicaWidget);
    editWidgets.push_back(musicaWidget);

    //Per fare apparire i valori correnti del Media che voglio modificare
    if (currentMedia != nullptr) {
        MediaTypeSelector* mediaTypeSelector = new MediaTypeSelector(mediaInput);
        currentMedia->accept(mediaTypeSelector);

        commonInfos->getCodiceSpin()->setValue(currentMedia->getCodice());
        commonInfos->getTitoloLine()->setText(currentMedia->getTitolo());
        commonInfos->getAutoreLine()->setText(currentMedia->getAutore());

        MediaEditInjector* injector = new MediaEditInjector(*libroWidget, *videoLezioneWidget, *musicaWidget);
        currentMedia->accept(injector);
    }

    QHBoxLayout* buttonsLayout = new QHBoxLayout();
    editLayout->addLayout(buttonsLayout);

    // Pulsanti di conferma e chiusura della finestra
    confirmButton = new QPushButton("Ok");
    buttonsLayout->addWidget(confirmButton);
    closeButton = new QPushButton("Chiudi");
    buttonsLayout->addWidget(closeButton);
    confirmButton->setStyleSheet("QPushButton { font-size: 14px; }");
    closeButton->setStyleSheet("QPushButton { font-size: 14px; }");
    confirmButton->setFixedSize(80, 30);
    closeButton->setFixedSize(80,30);

    onComboBoxIndexChanged(mediaInput->currentIndex());

    connect(mediaInput, &QComboBox::currentIndexChanged,this, &EditWidget::onComboBoxIndexChanged);
    connect(confirmButton, &QPushButton::pressed, this, &EditWidget::confirmButtonPressed);
    connect(closeButton, &QPushButton::pressed, this, &EditWidget::closeButtonPressed);

    setLayout(editLayout);
}

void EditWidget::onComboBoxIndexChanged(int index) {
    specificInfos->setCurrentIndex(index);
}

void EditWidget::confirmButtonPressed(){
    MediaWidget* myMedia = editWidgets[specificInfos->currentIndex()];
    MediaEditWidget* mediaEdit = commonInfos;

    // caso di modifica
    if (currentMedia != nullptr) {
         emit deleteMediaWidget(currentMedia->getCodice());
        jsonManager->remove(currentMedia->getCodice());

        currentMedia = nullptr;
    }

    // controllo che tutti i campi dati siano compilati
    if(mediaEdit->getTitoloInput().isEmpty() || mediaEdit->getAutoreInput().isEmpty() ||
        mediaEdit->getSelectedImage().isEmpty() || !myMedia->inputsValidation()){
        QMessageBox::information(this, "Attenzione", "Devi compilare tutti i campi!");
        return;
    }

    // Creazione nuovo Media
    currentMedia = myMedia->createAMedia(mediaEdit->getCodiceInput(),mediaEdit->getTitoloInput(),
                                         mediaEdit->getAutoreInput(), mediaEdit->getSelectedImage());

    if(jsonManager->find(mediaEdit->getCodiceInput())){
        QMessageBox::critical(this, "Attenzione", "Codice gia' esistente!");
        delete currentMedia;
        currentMedia = nullptr;
        return;
    }

    jsonManager->add(currentMedia);

    emit itemCreated(*currentMedia);
    emit updateDetailInfos(*currentMedia);
    emit closeEditWidget();
}

void EditWidget::closeButtonPressed(){
    emit closeEditWidget();
}




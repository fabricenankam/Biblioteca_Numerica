#include "interfaccia_grafica/mainwindow.h"
#include <QVBoxLayout>
#include <QToolBar>
#include <QAction>
#include <QToolButton>
#include <QMenu>
#include <QSplitter>
#include <QFileDialog>
#include <QMessageBox>
#include <QList>
#include <QCloseEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), jsonManager(nullptr)
{
    setupToolBar();
    setupMainWidget();
}

MainWindow::~MainWindow() {}

void MainWindow::setupToolBar(){
    fileToolButton = new QToolButton(this);
    fileToolButton->setText("File");
    fileToolButton->setPopupMode(QToolButton::InstantPopup);
    newFile = new QAction("Nuovo");
    openFile = new QAction("Apri");
    createMedia = new QAction("Nuovo Media");

    fileMenu = new QMenu();
    fileMenu->addAction(newFile);
    fileMenu->addAction(openFile);
    fileToolButton->setMenu(fileMenu);

    toolBar = new QToolBar("ToolBar", this);
    addToolBar(Qt::LeftToolBarArea, toolBar);
    toolBar->addWidget(fileToolButton);
    toolBar->addAction(createMedia);
    toolBar->setMovable(false);

    connect(newFile, &QAction::triggered, this, &MainWindow::createFile);
    connect(openFile, &QAction::triggered, this, &MainWindow::openAFile);
    connect(createMedia, &QAction::triggered, this, &MainWindow::createAMedia);
}

void MainWindow::setupMainWidget(){
    setWindowTitle("Biblioteca Numerica");
    setWindowIcon(QIcon(":/Resources/Immagini/icona_BN.png"));
    QSplitter* splitter = new QSplitter(Qt::Horizontal,this);
    splitter->setStyleSheet(R"(
    QSplitter::handle {
     background-color: #777;
    }
)");
    setCentralWidget(splitter);

    // Questo widget gestisce card dei media disponibili
    listWidget = new ListWidget(this);
    splitter->addWidget(listWidget);

    QWidget* stackedLayoutContainer = new QWidget();
    stackedLayout = new QStackedLayout();
    stackedLayoutContainer->setLayout(stackedLayout);
    splitter->addWidget(stackedLayoutContainer);

    // Questo widget gestisce informazioni dettagliate dei media
    detailWidget = new DetailWidget(this);
    stackedLayout->addWidget(detailWidget);

    // connessioni
    connect(listWidget, &ListWidget::itemSelected, this, &MainWindow::getMediaDetails);
    connect(this, &MainWindow::displayMediaDetails, detailWidget, &DetailWidget::displayInfo);
    connect(detailWidget, &DetailWidget::showEditWindow, this, &MainWindow::editMedia);
    connect(this, &MainWindow::deleteMediaWidget, listWidget, &ListWidget::deleteMediaWidget);
    connect(detailWidget, &DetailWidget::deleteMedia, this, &MainWindow::deleteMedia);

    resize(1100, 600);
    splitter->setSizes({300, 600});
}

void MainWindow::openAFile(){
    if(jsonManager != nullptr){
        QMessageBox::information(this, "Attenzione", "File gia' aperto!");
        return;
    }
     QString filePath = QFileDialog::getOpenFileName(nullptr, "Scegli Json", "../../", "Json (*.json)");
    if (filePath.isEmpty())
    {
        QMessageBox::information(this, "Apertura File", "File non selezionato!");
        return;
    }
    jsonManager = new JsonAndInfoManager(filePath);
   QList<Media *> oggetti = jsonManager->loadMediaListFromJson(filePath);
    for (Media *obj : oggetti)

    {
        QListWidgetItem *item = new QListWidgetItem(obj->getTitolo());
        item->setData(Qt::UserRole, QVariant::fromValue(obj));
        listWidget->addMediaCard(*obj);
    }
}

void MainWindow::createFile(){
    if(jsonManager == nullptr){
        QMessageBox::information(this, "Attenzione", "File non aperto!");
        return;
    }
    QString fileName = QFileDialog::getOpenFileName(nullptr, "Crea Json", "../../", "Json (*.json)");
    if (fileName.isEmpty())
    {
        QMessageBox::information(this, "Apertura File", "File non creato!");
        return;
    }
    jsonManager->saveListMediaToFile(jsonManager->getMediaList(),fileName);
    QMessageBox::information(this, "Creazione File", "File Json creato con successo!");
}

void MainWindow::getMediaDetails(unsigned int id)
{
    QList<Media*> myList = jsonManager->getMediaList();
    QList<Media*>::iterator it;
     Media* item = nullptr;
    for(it=myList.begin(); it != myList.end(); ++it){

        if((**it).getCodice()==id){
            item = *it;
            break;
        }
    }
        emit displayMediaDetails(*item);
}

void MainWindow::createAMedia()
{
    if (jsonManager == nullptr)
    {
        QMessageBox::critical(this, "Attenzione", "Apri un file json!");
        return;
    }

    editWidget = new EditWidget(nullptr, jsonManager, this);
    stackedLayout->addWidget(editWidget);
    stackedLayout->setCurrentWidget(editWidget);

    connect(editWidget, &EditWidget::itemCreated, this, &MainWindow::addMediaToList);
    connect(editWidget, &EditWidget::closeEditWidget, this, &MainWindow::closeEditWindow);
}

void MainWindow::addMediaToList(Media& item){
    listWidget->addMediaCard(item);
}

void MainWindow::closeEditWindow(){
    delete editWidget;
    stackedLayout->setCurrentWidget(detailWidget);
}

void MainWindow::editMedia(unsigned int codice){
    if(jsonManager == nullptr){
        QMessageBox::warning(this, "Attenzione", "Nessun file aperto.+");
        return;
    }

    editWidget = new EditWidget(&(jsonManager->getMedia(codice)),jsonManager,this);
    stackedLayout->addWidget(editWidget);

    connect(editWidget, &EditWidget::itemCreated, this, &MainWindow::addMediaToList);
    connect(editWidget, &EditWidget::closeEditWidget, this, &MainWindow::closeEditWindow);
    connect(editWidget, &EditWidget::deleteMediaWidget, listWidget, &ListWidget::deleteMediaWidget);
    connect(editWidget, &EditWidget::updateDetailInfos, detailWidget, &DetailWidget::displayInfo);

    stackedLayout->setCurrentWidget(editWidget);
}

void MainWindow::deleteMedia(unsigned int codice){
    emit deleteMediaWidget(codice);
    if(jsonManager != nullptr){
        jsonManager->remove(codice);
    }
}

// ridefinizione di closeEvent() per gestire la chiusura dell'applicazione
void MainWindow::closeEvent(QCloseEvent *event) {
    if(jsonManager != nullptr){
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(
            this,
            "Conferma uscita",
            "Devi Salvare le tue modifiche in un File Json prima di chiudere.\n"
            "Vuoi davvero chiudere l'applicazione?",
            QMessageBox::Yes | QMessageBox::No
            );

        if (reply == QMessageBox::Yes) {
            event->accept();
        } else {
            event->ignore();
        }
    }
}

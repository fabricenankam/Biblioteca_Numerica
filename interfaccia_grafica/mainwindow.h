#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "interfaccia_grafica/EditWidget.h"
#include "interfaccia_grafica/DetailWidget.h"
#include "interfaccia_grafica/ListWidget.h"
#include "JSON/JsonAndInfoManager.h"
#include <QMainWindow>
#include <QWidget>
#include <QToolBar>
#include <QToolButton>
#include <QStackedLayout>

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    QToolBar* toolBar;
    QToolButton* fileToolButton;
    QMenu* fileMenu;
    QAction* openFile;
    QAction* newFile;
    QAction* createMedia;
    ListWidget* listWidget;
    DetailWidget* detailWidget;
    EditWidget* editWidget;
    QStackedLayout* stackedLayout;
    JsonAndInfoManager* jsonManager;

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void setupToolBar();
    void setupMainWidget();
    void closeEvent(QCloseEvent *event);

private slots:
    void openAFile();
    void createFile();
    void createAMedia();
    void getMediaDetails(unsigned int id);
    void editMedia(unsigned int codice);
    void deleteMedia(unsigned int codice);
    void closeEditWindow();
    void addMediaToList(Media& item);

signals:
    void displayMediaDetails(Media& media);
    void deleteMediaWidget(unsigned int codice);

};

#endif // MAINWINDOW_H

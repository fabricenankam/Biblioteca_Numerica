#ifndef DETAILWIDGET_H
#define DETAILWIDGET_H

#include "interfaccia_grafica/MediaVisitor.h"
#include <modello_logico/Media.h>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>

class DetailWidget : public QWidget, public MediaVisitor{
    Q_OBJECT

private:
    QVBoxLayout* detailLayout;
    QHBoxLayout* mediaLayout;
    QHBoxLayout* bottomLayout;
    QPushButton* editButton;
    QPushButton* deleteButton;
    unsigned int codice;

    void clearLayout(QLayout* layout);

public:
    explicit DetailWidget(QWidget* parent = nullptr);

    void visit(Libro* libro);
    void visit(VideoLezione* videoLezione);
    void visit(Musica* musica);

public slots:
    void displayInfo(Media& media);
    void onEditButtonClick();
    void onDeleteButtonClick();

signals:
    void showEditWindow(unsigned int id);
    void deleteMedia(unsigned int id);

};

#endif // DETAILWIDGET_H

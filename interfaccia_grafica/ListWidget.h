#ifndef LISTWIDGET_H
#define LISTWIDGET_H

#include "interfaccia_grafica/CardWidget.h"
#include "interfaccia_grafica/SearchWidget.h"
#include "modello_logico/Media.h"
#include <QWidget>
#include <QScrollArea>
#include <QListWidget>
#include <QComboBox>

class ListWidget : public QWidget{
    Q_OBJECT

private:
    SearchWidget* searchWidget;
    QComboBox* optionCombo;
    QListWidget* listWidget;
    QList<CardWidget*> widgets;

public:
    explicit ListWidget(QWidget* parent = nullptr);
    void addMediaCard(Media& media);
    QListWidget* getListWidget() const;

    void filterMediaClear();
    void filterMediaList();

public slots:
    void deleteMediaWidget(unsigned int id);
    void onItemClicked(QListWidgetItem* item);
    void onQueryTextChanged(const QString& query);

signals:
    void itemSelected(unsigned int id);

};

#endif // LISTWIDGET_H

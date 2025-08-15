#ifndef EDITWIDGET_H
#define EDITWIDGET_H

#include "modello_logico/Media.h"
#include "interfaccia_grafica/MediaWidget.h"
#include "JSON/JsonAndInfoManager.h"
#include "interfaccia_grafica/MediaEditWidget.h"
#include <QWidget>
#include <QLabel>
#include <QComboBox>
#include <QStackedLayout>
#include <QPushButton>


class EditWidget : public QWidget {
    Q_OBJECT
private:
    QLabel* topLabel;
    QComboBox* mediaInput;
    QStackedLayout* specificInfos;
    Media* currentMedia;
    QVector<MediaWidget*> editWidgets;
    JsonAndInfoManager* jsonManager;
    QPushButton* confirmButton;
    QPushButton* closeButton;
    MediaEditWidget* commonInfos;


    void setupEditWidget();

public:
    EditWidget(Media* media, JsonAndInfoManager* jsonManager = nullptr,
               QWidget* parent = nullptr);


private slots:
    void onComboBoxIndexChanged(int index);
    void confirmButtonPressed();
    void closeButtonPressed();


signals:
    void itemCreated(Media& media);
    void closeEditWidget();
    void deleteMediaWidget(unsigned int id);
    void updateDetailInfos(Media& media);

};

#endif // EDITWIDGET_H

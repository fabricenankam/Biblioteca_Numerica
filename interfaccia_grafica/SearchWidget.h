#ifndef SEARCHWIDGET_H
#define SEARCHWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QTimer>

class SearchWidget : public QWidget{
    Q_OBJECT
private:
    QLineEdit* searchLine;
    QTimer* searchTimer;

public:
    explicit SearchWidget(QWidget* parent = nullptr);

signals:
    void searchQueryChanged(const QString& string);
};

#endif // SEARCHWIDGET_H

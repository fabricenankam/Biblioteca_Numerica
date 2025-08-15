#include "interfaccia_grafica/SearchWidget.h"
#include <QVBoxLayout>

SearchWidget::SearchWidget(QWidget *parent) : QWidget(parent)
{
    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    searchLine = new QLineEdit();
    searchLine->setPlaceholderText("Ricerca per titolo del media...");
    mainLayout->addWidget(searchLine);

    searchTimer = new QTimer(this);
    searchTimer->setSingleShot(true);

    connect(searchLine, &QLineEdit::textChanged, this, [this]() {
        searchTimer->start(200);
    });

    connect(searchTimer, &QTimer::timeout, this, [this]() {
        emit searchQueryChanged(searchLine->text());
    });
}

#include "interfaccia_grafica/ListWidget.h"
#include <QVBoxLayout>

ListWidget::ListWidget(QWidget* parent) : QWidget{parent}{
    QVBoxLayout* listLayout = new QVBoxLayout(this);
    searchWidget = new SearchWidget();
    optionCombo = new QComboBox();
    optionCombo->addItems({"Media", "Libro", "VideoLezione", "Musica"});
    listWidget = new QListWidget();

    listLayout->addWidget(searchWidget);
    listLayout->addWidget(optionCombo);
    listLayout->addWidget(listWidget);

    setLayout(listLayout);

    connect(searchWidget, &SearchWidget::searchQueryChanged, this, &ListWidget::onQueryTextChanged);
    connect(listWidget, &QListWidget::itemClicked, this, &ListWidget::onItemClicked);

}

QListWidget* ListWidget::getListWidget() const{
    return listWidget;
}

void ListWidget::addMediaCard(Media& media){
    CardWidget* mediaCard = new CardWidget(media);
    widgets.append(mediaCard);
    QListWidgetItem* listWidgetMedia = new QListWidgetItem();
    listWidgetMedia->setSizeHint(mediaCard->sizeHint());
    listWidget->addItem(listWidgetMedia);
    listWidget->setItemWidget(listWidgetMedia, mediaCard);

}

void ListWidget::deleteMediaWidget(unsigned int id) {
    for (int i = 0; i < listWidget->count(); ++i) {
        QListWidgetItem* item = listWidget->item(i);
        CardWidget* cardMedia = qobject_cast<CardWidget*>(listWidget->itemWidget(item));

        if (cardMedia->getMediaCodice() == id) {
            delete cardMedia;
            delete listWidget->takeItem(listWidget->row(item));
        }
    }
}

    void ListWidget::onItemClicked(QListWidgetItem* item) {
        CardWidget* card = qobject_cast<CardWidget*>(listWidget->itemWidget(item));
        if (card) {
            emit itemSelected(card->getMediaCodice());
        }
}

    // Ricerca per titolo del media
void ListWidget::onQueryTextChanged(const QString& query) {
    for (int i = 0; i < listWidget->count(); ++i) {
        QListWidgetItem* item = listWidget->item(i);
        CardWidget* cardItem = qobject_cast<CardWidget*>(listWidget->itemWidget(item));

        if (cardItem) {
            bool queryMatch = cardItem->getTitolo().contains(query, Qt::CaseInsensitive);
            item->setHidden(!queryMatch);
        }
    }
}















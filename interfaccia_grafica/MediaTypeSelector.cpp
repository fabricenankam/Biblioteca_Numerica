#include "interfaccia_grafica/MediaTypeSelector.h"

MediaTypeSelector::MediaTypeSelector(QComboBox* mediaComboBox)
    : mediaComboBox(mediaComboBox) {}

void MediaTypeSelector::visit(Libro* libro) {
    (void) libro;
    mediaComboBox->setCurrentIndex(0);
}

void MediaTypeSelector::visit(VideoLezione* videoLezione) {
    (void) videoLezione;
    mediaComboBox->setCurrentIndex(1);
}

void MediaTypeSelector::visit(Musica* musica) {
    (void) musica;
    mediaComboBox->setCurrentIndex(2);
}

QComboBox* MediaTypeSelector::getMediaComboBox() {
    return mediaComboBox;
}

MediaTypeSelector& MediaTypeSelector::setMediaComboBox(QComboBox* mediaComboBox) {
    this->mediaComboBox = mediaComboBox;
    return *this;
}

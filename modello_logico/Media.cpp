#include "modello_logico/Media.h"


Media::Media(unsigned int codice, QString titolo, QString autore, QString immagine) : codice(codice), titolo(titolo), autore(autore), immagine(immagine) {}
Media::~Media() {}

unsigned int Media::getCodice() const {
    return codice;
}
QString Media::getTitolo() const {
    return titolo;
}

QString Media::getImmagine() const {
    return immagine;
}

QString Media::getAutore() const{
    return autore;
}

void Media::setCodice(unsigned int codice){
    this->codice = codice;
}
void Media::setTitolo(QString titolo){
    this->titolo = titolo;
}

void Media::setImmagine(QString immagine){
    this->immagine = immagine;
}

void Media::setAutore(QString autore){
    this->autore = autore;
}

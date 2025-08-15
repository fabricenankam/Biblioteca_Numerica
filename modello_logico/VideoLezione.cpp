#include "modello_logico/VideoLezione.h"

VideoLezione::VideoLezione(unsigned int codice, QString titolo, QString autore, QString immagine, QString universita, QString corso, QString annoAcademico) : Media(codice, titolo, autore, immagine), universita(universita), corso(corso), annoAcademico(annoAcademico) {}

QString VideoLezione::getUniversita() const{
    return universita;
}
QString VideoLezione::getCorso() const{
    return corso;
}
QString VideoLezione::getAnnoAcademico() const{
    return annoAcademico;
}

void VideoLezione::setUniversita(QString universita){
    this->universita = universita;
}
void VideoLezione::setCorso(QString corso){
    this->corso = corso;
}
void VideoLezione::setAnnoAcademico(QString annoAcademico){
    this->annoAcademico = annoAcademico;
}

void VideoLezione::accept(MediaVisitor *visitor){
    visitor->visit(this);
}


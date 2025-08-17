#include "modello_logico/VideoLezione.h"

VideoLezione::VideoLezione(unsigned int codice, QString titolo, QString autore,
                           QString immagine, QString universita, QString corso, QString annoAccademico)
    : Media(codice, titolo, autore, immagine), universita(universita), corso(corso), annoAccademico(annoAccademico) {}

QString VideoLezione::getUniversita() const{
    return universita;
}

QString VideoLezione::getAnnoAccademico() const{
    return annoAccademico;
}

QString VideoLezione::getCorso() const{
    return corso;
}

void VideoLezione::setUniversita(QString universita){
    this->universita = universita;
}
void VideoLezione::setCorso(QString corso){
    this->corso = corso;
}
void VideoLezione::setAnnoAccademico(QString annoAcademico){
    this->annoAccademico = annoAcademico;
}

void VideoLezione::accept(MediaVisitor *visitor){
    visitor->visit(this);
}

QJsonObject VideoLezione::toJson() const{
    QJsonObject obj;
    obj["Codice"] = static_cast<int>(this->getCodice());
    obj["Titolo"] = this->getTitolo();
    obj["Autore"] = this->getAutore();
    obj["Universita"] = this->getUniversita();
    obj["Anno Accademico"] = this->getAnnoAccademico();
    obj["Corso"] = this->getCorso();
    obj["Immagine"] = this->getImmagine();
    obj["Tipo"] = "VideoLezione";
    return obj;
}



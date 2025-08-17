#include "modello_logico/Musica.h"

Musica::Musica(unsigned int codice, QString titolo, QString autore, QString immagine, QString produttore, unsigned int anno, float dimensione_MB) : Media(codice, titolo, autore, immagine), produttore(produttore), anno(anno), dimensione_MB(dimensione_MB) {}
QString Musica::getProduttore() const{
    return produttore;
}
unsigned int Musica::getAnno() const{
    return anno;
}
float Musica::getDimensione_MB() const{
    return dimensione_MB;
}

void Musica::setProduttore(QString produttore){
    this->produttore = produttore;
}
void Musica::setAnno(unsigned int anno){
    this->anno = anno;
}
void Musica::setDimensione_MB(float dimensione_MB){
    this->dimensione_MB = dimensione_MB;
}

void Musica::accept(MediaVisitor *visitor){
    visitor->visit(this);
}

QJsonObject Musica::toJson() const{
    QJsonObject obj;
    obj["Codice"] = static_cast<int>(this->getCodice());
    obj["Titolo"] = this->getTitolo();
    obj["Autore"] = this->getAutore();
    obj["Produttore"] = this->getProduttore();
    obj["Anno"] = static_cast<int>(this->getAnno());
    obj["Dimensione"] = static_cast<double>(this->getDimensione_MB());
    obj["Immagine"] = this->getImmagine();
    obj["Tipo"] = "Musica";
    return obj;
}

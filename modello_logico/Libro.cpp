#include "modello_logico/Libro.h"

Libro::Libro(unsigned int codice, QString titolo, QString autore, QString immagine, QString editore, unsigned int pagine) : Media(codice, titolo, autore, immagine), editore(editore), pagine(pagine) {}

QString Libro::getEditore() const{
    return editore;
}
unsigned int Libro::getPagine() const{
    return pagine;
}

void Libro::setEditore(QString editore){
    this->editore = editore;
}
void Libro::setPagine(unsigned int pagine){
    this->pagine = pagine;
}

void Libro::accept(MediaVisitor* visitor){
    visitor->visit(this);
}

QJsonObject Libro::toJson() const{
    QJsonObject obj;
    obj["Codice"] = static_cast<int>(this->getCodice());
    obj["Titolo"] = this->getTitolo();
    obj["Autore"] = this->getAutore();
    obj["Editore"] = this->getEditore();
    obj["Pagine"] = static_cast<int>(this->getPagine());
    obj["Immagine"] = this->getImmagine();
    obj["Tipo"] = "Libro";
    return obj;
}

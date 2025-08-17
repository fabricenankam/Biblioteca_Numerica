#ifndef LIBRO_H
#define LIBRO_H

#include "modello_logico/Media.h"

class Libro : public Media{
private:
    QString editore;
    unsigned int pagine;

public:
    Libro(unsigned int codice, QString titolo, QString autore, QString immagine, QString editore, unsigned int pagine);
    QString getEditore() const;
    unsigned int getPagine() const;

    void setEditore(QString editore);
    void setPagine(unsigned int editore);

    virtual void accept(MediaVisitor *visitor);
    QJsonObject toJson() const;
};

#endif // LIBRO_H

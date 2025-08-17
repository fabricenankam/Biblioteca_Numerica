#ifndef MUSICA_H
#define MUSICA_H

#include "modello_logico/Media.h"

class Musica : public Media{
private:
    QString produttore;
    unsigned int anno;
    float dimensione_MB;

public:
    Musica(unsigned int codice, QString titolo, QString autore, QString immagine, QString produttore, unsigned int anno, float dimensione_MB);
    QString getProduttore() const;
    unsigned int getAnno() const;
    float getDimensione_MB() const;

    void setProduttore(QString produttore);
    void setAnno(unsigned int anno);
    void setDimensione_MB(float dimensione_MB);

    virtual void accept(MediaVisitor *visitor);
    QJsonObject toJson() const;
};

#endif // MUSICA_H

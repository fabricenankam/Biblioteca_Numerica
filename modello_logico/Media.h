#ifndef MEDIA_H
#define MEDIA_H

#include "interfaccia_grafica/MediaVisitor.h"
#include <QString>
#include <QJsonObject>


class Media

{
private:
    unsigned int codice;
    QString titolo;
    QString autore;
    QString immagine;

public:
    explicit Media(unsigned int codice, QString titolo, QString autore, QString immagine);
    virtual ~Media();

    unsigned int getCodice() const;
    QString getTitolo() const;
    QString getAutore() const;
    QString getImmagine() const;

    void setCodice(unsigned int codice);
    void setTitolo(QString titolo);
    void setAutore(QString autore);
    void setImmagine(QString autore);

    virtual void accept(MediaVisitor *visitor) = 0;
    virtual QJsonObject toJson() const = 0;
};

//Q_DECLARE_METATYPE(Media*)

#endif // MEDIA_H

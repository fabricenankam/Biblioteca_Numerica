#ifndef VIDEOLEZIONE_H
#define VIDEOLEZIONE_H

#include "modello_logico/Media.h"

class VideoLezione : public Media{
private:
    QString universita;
    QString corso;
    QString annoAccademico;

public:
    VideoLezione(unsigned int codice, QString titolo, QString autore, QString immagine, QString universita, QString corso, QString annoAccademico);
    QString getUniversita() const;
    QString getCorso() const;
    QString getAnnoAccademico() const;

    void setUniversita(QString universita);
    void setCorso(QString corso);
    void setAnnoAccademico(QString annoAcademico);

    virtual void accept(MediaVisitor *visitor);
    QJsonObject toJson() const;

};

#endif // VIDEOLEZIONE_H

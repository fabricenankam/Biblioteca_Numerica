#ifndef VIDEOLEZIONE_H
#define VIDEOLEZIONE_H

#include "modello_logico/Media.h"

class VideoLezione : public Media{
private:
    QString universita;
    QString corso;
    QString annoAcademico;

public:
    VideoLezione(unsigned int codice, QString titolo, QString autore, QString immagine, QString universita, QString corso, QString annoAcademico);
    QString getUniversita() const;
    QString getCorso() const;
    QString getAnnoAcademico() const;

    void setUniversita(QString universita);
    void setCorso(QString corso);
    void setAnnoAcademico(QString annoAcademico);

    virtual void accept(MediaVisitor *visitor);

};

#endif // VIDEOLEZIONE_H

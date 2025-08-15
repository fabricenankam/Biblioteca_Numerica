#ifndef MEDIATYPESELECTOR_H
#define MEDIATYPESELECTOR_H

#include "interfaccia_grafica/MediaVisitor.h"
#include "modello_logico/Libro.h"
#include <QComboBox>

class MediaTypeSelector : public MediaVisitor {

private:
    QComboBox* mediaComboBox;

public:
    MediaTypeSelector(QComboBox* mediaComboBox);

    void visit(Libro* libro) override;
    void visit(VideoLezione* videoLezione) override;
    void visit(Musica* musica) override;

    QComboBox* getMediaComboBox();
    MediaTypeSelector& setMediaComboBox(QComboBox* mediaComboBox);

};


#endif // MEDIATYPESELECTOR_H

#ifndef MEDIAVISITOR_H
#define MEDIAVISITOR_H

class Libro;
class VideoLezione;
class Musica;

class MediaVisitor{
public:
    virtual void visit(Libro *libro) = 0;
    virtual void visit(VideoLezione *videolezione) = 0;
    virtual void visit(Musica *musica) = 0;

    virtual ~MediaVisitor() {}
};

#endif // MEDIAVISITOR_H

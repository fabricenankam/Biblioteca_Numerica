#ifndef JSONMANAGER_H
#define JSONMANAGER_H

#include <QObject>
#include <QString>
#include <QJsonObject>

class Media;
class Libro;
class VideoLezione;
class Musica;


class JsonAndInfoManager : public QObject {
    Q_OBJECT
private:
    QList<Media*> mediaList;
    QString filePath;
public slots:

public:
    JsonAndInfoManager(const QString& fileName);
    QList<Media*> getMediaList();

    struct BaseMedia {
        int codice;
        QString titolo;
        QString autore;
        QString immagine;
    };

    QList<Media*> loadMediaListFromJson(const QString& filename);
    void saveListMediaToFile(const QList<Media*>& mediaList, const QString& filename);
    void setOggetti(const QList<Media*>& newMedia);
    BaseMedia loadMedia(const QJsonObject& obj);
    Media* loadLibro(const QJsonObject& obj);
    Media* loadVideoLezione(const QJsonObject& obj);
    Media* loadMusica(const QJsonObject& obj);

    // Metodi per gestire la lista dei Media
    bool find(unsigned int id);
    JsonAndInfoManager& add(Media* item);
    JsonAndInfoManager& remove(unsigned int id);
    Media& getMedia(unsigned int id) const;

};

#endif // JSONMANAGER_H

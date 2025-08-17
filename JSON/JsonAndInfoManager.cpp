#include "JSON/JsonAndInfoManager.h"
#include "modello_logico/Libro.h"
#include "modello_logico/VideoLezione.h"
#include "modello_logico/Musica.h"
#include <QStringList>
#include <QMap>
#include <QFile>
#include <QJsonArray>
#include <QByteArray>
#include <QList>
#include <QJsonDocument>
#include <QFileInfo>
#include <QMessageBox>

JsonAndInfoManager::JsonAndInfoManager(const QString& fileName) : filePath(fileName) {}

QList<Media*> JsonAndInfoManager::getMediaList() {
    return mediaList;
}

void JsonAndInfoManager::setOggetti(const QList<Media*>& newMedia){
    mediaList = newMedia;
}

QList<Media*> JsonAndInfoManager::loadMediaListFromJson(const QString& filename){
    QList<Media*> listaMedia;
    // Caricamento del file JSON
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)){
        QMessageBox::information(nullptr, "Apertura File", "File non aperto!");
        return listaMedia;
    }
    // Lettura del contenuto del file
    QByteArray data = file.readAll();
    QJsonDocument document = QJsonDocument::fromJson(data);
    // Verifica se il documento è valido
    if (document.isNull() || !document.isArray()){
        QMessageBox::information(nullptr, "Apertura File", "File non valido!");
        return listaMedia;
    }

    QJsonArray array = document.array();

    // Per ogni oggetto JSON nell'array, creiamo un oggetto Media
    for (const QJsonValue& value : array) {
        if (value.isObject()) {
            QJsonObject obj = value.toObject();
            QString tipo = obj["Tipo"].toString();
            Media* oggettoMedia = nullptr;
            if(tipo == "Libro")
                oggettoMedia = loadLibro(obj);
            else if(tipo =="VideoLezione")
                oggettoMedia = loadVideoLezione(obj);
            else if(tipo =="Musica")
                oggettoMedia = loadMusica(obj);
            if(oggettoMedia)
                listaMedia.append(oggettoMedia);
            else
                QMessageBox::information(nullptr, "Apertura File", "Classe " + tipo + " sconosciuta!");
        }
    }
    setOggetti(listaMedia);
    return listaMedia;
}

JsonAndInfoManager::BaseMedia JsonAndInfoManager::loadMedia(const QJsonObject& obj){
    JsonAndInfoManager::BaseMedia baseMedia;
    baseMedia.codice = obj["Codice"].toInt();
    baseMedia.titolo = obj["Titolo"].toString();
    baseMedia.autore = obj["Autore"].toString();
    baseMedia.immagine = obj["Immagine"].toString();
    return baseMedia;
}


Media* JsonAndInfoManager::loadLibro(const QJsonObject& obj){
    JsonAndInfoManager::BaseMedia baseMedia = loadMedia(obj);
    QString editore = obj["Editore"].toString();
    int pagine = obj["Pagine"].toInt();
    return new Libro(baseMedia.codice, baseMedia.titolo, baseMedia.autore, baseMedia.immagine, editore, pagine);
}

Media* JsonAndInfoManager::loadVideoLezione(const QJsonObject& obj){
    JsonAndInfoManager::BaseMedia baseMedia = loadMedia(obj);
    QString universita = obj["Universita"].toString();
    QString annoAcademico = obj["Anno Accademico"].toString();
    QString corso = obj["Corso"].toString();
    return new VideoLezione(baseMedia.codice, baseMedia.titolo, baseMedia.autore, baseMedia.immagine, universita, annoAcademico, corso);
}

Media* JsonAndInfoManager::loadMusica(const QJsonObject& obj){
    JsonAndInfoManager::BaseMedia baseMedia = loadMedia(obj);
    QString produttore = obj["Produttore"].toString();
    int anno = obj["Anno"].toInt();
    double dimensione = obj["Dimensione"].toDouble();
    return new Musica(baseMedia.codice, baseMedia.titolo, baseMedia.autore, baseMedia.immagine, produttore, anno, dimensione);
}

void JsonAndInfoManager::saveListMediaToFile(const QList<Media*>& mediaList, const QString& fileName){
    QJsonArray jsonArray;

    for (auto media : mediaList) {
        jsonArray.append(media->toJson());
    }

    QJsonDocument doc(jsonArray);
    QFile file(fileName);

    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::information(nullptr, "Apertura File", "File non aperto!");
        return;
    }

    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
}

bool JsonAndInfoManager::find(unsigned int id) {
    for (auto it = mediaList.begin(); it != mediaList.end(); ++it) {
        if ((*it)->getCodice() == id) {
            return true;
        }
    }
    return false;
}

JsonAndInfoManager& JsonAndInfoManager::add(Media* item){
    mediaList.append(item);
    return *this;
}

JsonAndInfoManager& JsonAndInfoManager::remove(unsigned int id){
    for (auto it = mediaList.begin(); it != mediaList.end(); ++it) {
        if ((*it)->getCodice() == id) {
            delete *it;
            mediaList.erase(it);
            return *this;
        }
    }
    return *this;
}

Media& JsonAndInfoManager::getMedia(unsigned int id) const {
    for (auto it = mediaList.begin(); it != mediaList.end(); ++it) {
        if ((*it)->getCodice() == id) {
            return **it;
        }
    }
    throw std::runtime_error("codice non trovato");
}







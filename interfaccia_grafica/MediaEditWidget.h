#ifndef MEDIAEDITWIDGET_H
#define MEDIAEDITWIDGET_H

#include <QSpinBox>
#include <QLineEdit>
#include <QPushButton>
#include <QWidget>

class MediaEditWidget : public QWidget {
    Q_OBJECT
private:
    QSpinBox* codiceInput;
    QLineEdit* titoloInput;
    QLineEdit* autoreInput;
    QPushButton* imageSelection;
    QString selectedImage;

private slots:
    void imageLoading();

public:
    explicit MediaEditWidget(QWidget* parent = nullptr);
    unsigned int getCodiceInput() const;
    QString getTitoloInput() const;
    QString getAutoreInput() const;
    QString getSelectedImage() const;

    QSpinBox* getCodiceSpin() const;
    QLineEdit* getTitoloLine() const;
    QLineEdit* getAutoreLine() const;



};

#endif // MEDIAEDITWIDGET_H

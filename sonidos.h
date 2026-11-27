#ifndef SONIDOS_H
#define SONIDOS_H

#include <QSoundEffect>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QString>
#include <QUrl>
#include <map>
#include <string>
using namespace std;

class Sonidos{
private:

    map<std::string, QSoundEffect*> efectos; // Contenedo para los efectos sonoros
    QMediaPlayer *musica;
    QAudioOutput *salidaAudio;
    double volumenEfectos;
    double volumenMusica;

public:
    Sonidos();
    ~Sonidos(); // Liberar la memoria de los efectos de sonido

    void cargarEfecto(std::string nombre, QString ruta);
    void reproducirEfecto(std::string nombre);
    void reproducirMusica(QString ruta);
    void detenerMusica();
    void detenerEfectos();
    void setVolumenEfectos(double volumen);
    void setVolumenMusica(double volumen);
};
#endif // SONIDOS_H

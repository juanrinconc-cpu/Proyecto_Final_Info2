#ifndef SONIDOS_H
#define SONIDOS_H

#include <QMediaPlayer>
#include <QAudioOutput>
#include <QUrl>
#include <map>
#include <string>

using namespace std;

class Sonidos{
private:
    map<string, QMediaPlayer*> efectos;
    map<string, QAudioOutput*> salidasEfectos;
    QMediaPlayer *musica;
    QAudioOutput *salidaAudio;
    double volumenEfectos;
    double volumenMusica;

public:
    Sonidos();
    ~Sonidos();

    // Administracion de efectos sonoros
    void cargarEfecto(string nombre, QString ruta);
    void reproducirEfecto(string nombre);
    void detenerEfectos();

    // Administracion de musica
    void reproducirMusica(QString ruta);
    void detenerMusica();

    // Control de volumen
    void setVolumenEfectos(double volumen);
    void setVolumenMusica(double volumen);
};
#endif // SONIDOS_H

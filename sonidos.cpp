#include "sonidos.h"

Sonidos::Sonidos(){
    volumenEfectos = 0.8;
    volumenMusica = 0.3;
    musica = new QMediaPlayer();
    salidaAudio = new QAudioOutput();
    musica->setAudioOutput(salidaAudio);
    salidaAudio->setVolume(volumenMusica);
    musica->setLoops(QMediaPlayer::Infinite);
}

Sonidos::~Sonidos(){
    detenerMusica();
    detenerEfectos();

    for (auto it = efectos.begin(); it != efectos.end(); it++){
        delete it->second;
    }
    efectos.clear();
    delete musica;
    delete salidaAudio;
}

void Sonidos::cargarEfecto(std::string nombre, QString ruta){
    if (efectos.count(nombre) > 0){
        delete efectos[nombre];
    }

    QSoundEffect *efecto = new QSoundEffect();
    efecto->setSource(QUrl(ruta));
    efecto->setVolume(volumenEfectos);
    efectos[nombre] = efecto;
}

void Sonidos::reproducirEfecto(std::string nombre){
    if (efectos.count(nombre) > 0){
        efectos[nombre]->play();
    }
}

void Sonidos::reproducirMusica(QString ruta){
    musica->stop();
    musica->setSource(QUrl(ruta));
    musica->play();
}

void Sonidos::detenerMusica(){
    musica->stop();
}

void Sonidos::detenerEfectos(){
    for (auto it = efectos.begin(); it != efectos.end(); it++){
        it->second->stop();
    }
}

void Sonidos::setVolumenEfectos(double volumen){
    if (volumen >= 0 && volumen <= 1){
        volumenEfectos = volumen;

        for (auto it = efectos.begin(); it != efectos.end(); it++){
            it->second->setVolume(volumenEfectos);
        }
    }
}

void Sonidos::setVolumenMusica(double volumen){
    if (volumen >= 0 && volumen <= 1){
        volumenMusica = volumen;
        salidaAudio->setVolume(volumenMusica);
    }
}

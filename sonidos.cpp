#include "sonidos.h"

Sonidos::Sonidos(){
    volumenEfectos = 0.8;
    volumenMusica = 0.3;
    musica = new QMediaPlayer();
    salidaAudio = new QAudioOutput();
    musica->setAudioOutput(salidaAudio);
    musica->setLoops(QMediaPlayer::Infinite);
    salidaAudio->setVolume(volumenMusica);
}

Sonidos::~Sonidos(){
    detenerEfectos();
    detenerMusica();

    for (auto it = efectos.begin(); it != efectos.end(); it++){
        delete it->second;
    }
    efectos.clear();
    for (auto it = salidasEfectos.begin(); it != salidasEfectos.end(); it++){
        delete it->second;
    }
    salidasEfectos.clear();
    delete musica;
    delete salidaAudio;
}

void Sonidos::cargarEfecto(string nombre, QString ruta){
    if (efectos.count(nombre) > 0){
        efectos[nombre]->stop();

        delete efectos[nombre];
        delete salidasEfectos[nombre];
    }

    QMediaPlayer *efecto = new QMediaPlayer();
    QAudioOutput *salida = new QAudioOutput();

    efecto->setAudioOutput(salida);
    efecto->setSource(QUrl(ruta));
    efecto->setLoops(1);

    salida->setVolume(volumenEfectos);

    efectos[nombre] = efecto;
    salidasEfectos[nombre] = salida;
}

void Sonidos::reproducirEfecto(string nombre){
    if (efectos.count(nombre) > 0){
        efectos[nombre]->stop();
        efectos[nombre]->setPosition(0);
        efectos[nombre]->play();
    }
}

void Sonidos::detenerEfectos(){
    for (auto it = efectos.begin(); it != efectos.end(); it++){
        it->second->stop();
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

void Sonidos::setVolumenEfectos(double volumen){
    if (volumen >= 0 && volumen <= 1){
        volumenEfectos = volumen;
        for (auto it = salidasEfectos.begin(); it != salidasEfectos.end(); it++){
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

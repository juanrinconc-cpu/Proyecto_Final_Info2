#include "guerrillero.h"

Guerrillero::Guerrillero(double ancho, double alto, int salud,double velocidadMovimiento, double impulsoSalto,double intervaloDisparo, int cantidadRobo)
    : Personaje(ancho, alto, salud, velocidadMovimiento, impulsoSalto){

    this->intervaloDisparo = intervaloDisparo;
    this->cantidadRobo = cantidadRobo;
    tiempoDesdeDisparo = intervaloDisparo;
    robando = false;
    ladron = false;
}

bool Guerrillero::puedeDisparar(){
    return !ladron && estaActiva() && estaVivo() && tiempoDesdeDisparo >= intervaloDisparo;
}

void Guerrillero::actualizarTiempoDisparo(double tiempo){
    if (!ladron && estaActiva() && tiempo > 0){
        tiempoDesdeDisparo += tiempo;
    }
}

void Guerrillero::reiniciarTiempoDisparo(){
    tiempoDesdeDisparo = 0;
}

void Guerrillero::robarAlimentos(Campesino *campesino){
    if (campesino == nullptr){
        return;
    }

    if (!ladron || robando){
        return;
    }

    if (!estaActiva() || !campesino->estaActiva()){
        return;
    }
    campesino->perderAlimentos(cantidadRobo);
    robando = true;
}

void Guerrillero::finalizarRobo(){
    robando = false;
}

int Guerrillero::getCantidadRobo(){
    return cantidadRobo;
}

bool Guerrillero::esLadron(){
    return ladron;
}

void Guerrillero::setLadron(bool ladron){
    this->ladron = ladron;
    robando = false;
}

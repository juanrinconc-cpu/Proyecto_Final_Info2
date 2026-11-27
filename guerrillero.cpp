#include "guerrillero.h"

Guerrillero::Guerrillero(double ancho, double alto, int salud, double velocidadMovimiento, double impulsoSalto, double intervaloDisparo, int cantidadRobo)
    : Personaje(ancho, alto, salud, velocidadMovimiento, impulsoSalto)
{
    this->intervaloDisparo = intervaloDisparo;
    tiempoDesdeDisparo = intervaloDisparo;

    this->cantidadRobo = cantidadRobo;
    robando = false;
}

bool Guerrillero::puedeDisparar(){
    return estaVivo() &&
           estaActiva() &&
           tiempoDesdeDisparo >= intervaloDisparo;
}

void Guerrillero::actualizarTiempoDisparo(double tiempo){
    if (tiempo > 0){
        tiempoDesdeDisparo = tiempoDesdeDisparo + tiempo;
    }
}

void Guerrillero::reiniciarTiempoDisparo(){
    tiempoDesdeDisparo = 0;
}

void Guerrillero::robarAlimentos(Campesino *campesino){
    if (campesino != nullptr && estaVivo() && estaActiva() && campesino->estaVivo() && campesino->estaActiva() && !robando){
        campesino->perderAlimentos(cantidadRobo);
        robando = true;
    }
}

void Guerrillero::finalizarRobo(){
    robando = false;
}

int Guerrillero::getCantidadRobo(){
    return cantidadRobo;
}

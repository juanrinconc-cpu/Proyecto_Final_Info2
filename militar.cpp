#include "militar.h"


Militar::Militar(double ancho, double alto, int salud,double velocidadMovimiento, double impulsoSalto,double intervaloDisparo)
    : Personaje(ancho, alto, salud, velocidadMovimiento, impulsoSalto)
{
    this->intervaloDisparo = intervaloDisparo;
    tiempoDesdeDisparo = intervaloDisparo;
}

bool Militar::puedeDisparar(){
    return estaVivo() && estaActiva() && tiempoDesdeDisparo >= intervaloDisparo;
}

void Militar::actualizarTiempoDisparo(double tiempo){
    if (tiempo > 0){
        tiempoDesdeDisparo = tiempoDesdeDisparo + tiempo;
    }
}

void Militar::reiniciarTiempoDisparo(){
    tiempoDesdeDisparo = 0;
}
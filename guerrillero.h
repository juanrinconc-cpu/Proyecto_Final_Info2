#ifndef GUERRILLERO_H
#define GUERRILLERO_H

#include "Personaje.h"
#include "Campesino.h"


class Guerrillero : public Personaje // Herencia: adquiere las caracteristicas comunes de Personaje
{
private:
    double intervaloDisparo; // Control del disparo mediante el temporizador general
    double tiempoDesdeDisparo;
    int cantidadRobo;
    bool robando;

public:
    Guerrillero(double ancho, double alto, int salud,double velocidadMovimiento, double impulsoSalto, double intervaloDisparo, int cantidadRobo);
    bool puedeDisparar();
    void actualizarTiempoDisparo(double tiempo);
    void reiniciarTiempoDisparo();
    void robarAlimentos(Campesino *campesino);
    void finalizarRobo();
    int getCantidadRobo();
};


#endif // GUERRILLERO_H

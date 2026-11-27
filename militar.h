#ifndef MILITAR_H
#define MILITAR_H
#include "Personaje.h"


class Militar : public Personaje // Herencia: adquiere las caracteristicas comunes de Personaje
{
private:
    double intervaloDisparo; // Control del intervalo de disparo sin temporizadores individuales
    double tiempoDesdeDisparo;

public:
    Militar(double ancho, double alto, int salud,double velocidadMovimiento, double impulsoSalto,double intervaloDisparo);
    bool puedeDisparar();
    void actualizarTiempoDisparo(double tiempo);
    void reiniciarTiempoDisparo();
};

#endif // MILITAR_H


#ifndef PERSONAJEARMADO_H
#define PERSONAJEARMADO_H

#include "Personaje.h"

class Proyectil; // Declaracion adelantada para evitar dependencias circulares


class PersonajeArmado : public Personaje // Herencia caracteristicas comunes de militares y guerrilleros
{
protected:
    int danioProyectil;
    double velocidadProyectil; // Control de disparos mediante el temporizador general
    double intervaloDisparo;
    double tiempoDesdeDisparo;

public:
    PersonajeArmado(double ancho, double alto, int salud,double velocidadMovimiento, double impulsoSalto,int danioProyectil, double velocidadProyectil,double intervaloDisparo);
    int getDanioProyectil();
    double getVelocidadProyectil();
    bool puedeDisparar();
    void actualizarTiempoDisparo(double tiempo);
    void reiniciarTiempoDisparo();
    virtual Proyectil *disparar();// Metodo virtual que permite redefinir el disparo en las clases hijas
};

#endif // PERSONAJEARMADO_H

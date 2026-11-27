#ifndef PERSONAJE_H
#define PERSONAJE_H

#include "entidad.h"

class Personaje : public Entidad // Herencia propia: Personaje adquiere los atributos fisicos
{
protected:
    int salud;
    int saludMaxima;
    double velocidadMovimiento;
    double impulsoSalto;
    int direccion;
    bool agachado;
    double alturaNormal; // Dimensiones de colision segun la postura
    double alturaAgachado;

public:
    Personaje(double ancho, double alto, int salud,double velocidadMovimiento, double impulsoSalto);
    int getSalud();
    int getSaludMaxima();
    double getVelocidadMovimiento();
    double getImpulsoSalto();
    int getDireccion();
    void setDireccion(int direccion);
    void recibirDanio(int danio);
    bool estaAgachado();
    void agacharse();
    void levantarse();
    double getAlturaNormal();
    double getAlturaAgachado();
    bool estaVivo();
};

#endif // PERSONAJE_H

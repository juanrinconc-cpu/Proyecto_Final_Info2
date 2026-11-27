#ifndef FISICA_H
#define FISICA_H

#include "Entidad.h"
#include "personaje.h"

class Fisica
{
private:
    double gravedad;
    double limiteAncho;
    double limiteAlto;
    double suelo;

public:
    Fisica(double ancho, double alto, double suelo, double gravedad);
    void mover(Entidad *entidad, double tiempo); // Movimiento de las entidades mediante MRU
    void aplicarGravedad(Entidad *entidad, double tiempo);// Movimiento vertical acelerado por la gravedad
    void saltar(Entidad *entidad, double impulso);
    bool detectarColision(Entidad *a, Entidad *b); // Deteccion de colisiones rectangulares mediante AABB
    bool estaEnSuelo(Entidad *entidad);
    void verificarLimites(Entidad *entidad); // Corrige la posicion y velocidad en los limites
    bool fueraDelEscenario(Entidad *entidad);
    void ajustarPostura(Personaje *personaje);
};

#endif // FISICA_H

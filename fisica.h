#ifndef FISICA_H
#define FISICA_H

#include "entidad.h"
#include "personaje.h"
#include <vector>

using namespace std;

class Fisica{
private:
    double gravedad;
    double limiteAncho;
    double limiteAlto;
    double suelo;

public:
    Fisica(double ancho, double alto, double suelo, double gravedad);

    // Movimiento de entidades
    void mover(Entidad *entidad, double tiempo);
    void aplicarGravedad(Entidad *entidad, double tiempo);
    void saltar(Entidad *entidad, double impulso);

    // Colisiones y limites
    bool detectarColision(Entidad *entidad1, Entidad *entidad2);
    bool estaEnSuelo(Entidad *entidad);
    void verificarLimites(Entidad *entidad);
    bool fueraDelEscenario(Entidad *entidad);

    // Cambio de postura
    void ajustarPostura(Personaje *personaje);

    // Fisica de plataformas
    bool estaSobrePlataforma(Entidad *entidad, Entidad *plataforma);

    bool estaApoyado(Entidad *entidad, const vector<Entidad*> &plataformas);

    void resolverPlataformas(Entidad *entidad, double posicionAnteriorY, const vector<Entidad*> &plataformas);

    void saltar(Entidad *entidad, double impulso,const vector<Entidad*> &plataformas);

    bool colisionConPlataformas(Entidad *entidad, const vector<Entidad*> &plataformas);
};


#endif // FISICA_H

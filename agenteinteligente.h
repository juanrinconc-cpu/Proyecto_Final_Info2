#ifndef AGENTEINTELIGENTE_H
#define AGENTEINTELIGENTE_H


#include "personaje.h"
#include "campesino.h"
#include "militar.h"
#include "guerrillero.h"
#include <vector>
#include <random>
#include <cmath>

using namespace std;

class AgenteInteligente{
public:
    enum Estado{
        QUIETO,
        PATRULLANDO,
        HUYENDO,
        ATACANDO,
        PERSIGUIENDO
    };

    enum Comportamiento{
        NORMAL,
        FIJO,
        LADRON,
        PATRULLERO,
        DEFENSOR
    };

private:
    Personaje *personaje;
    Estado estado;
    Personaje *objetivo;
    double distanciaDeteccion;
    double tiempoDecision;
    double intervaloDecision;
    Comportamiento comportamiento;

    // Deteccion de personajes
    double calcularDistancia(Personaje *objetivo);
    Personaje* detectarPeligro(const vector<Personaje*> &personajes);
    Personaje* buscarCampesino(const vector<Personaje*> &personajes);

    // Comportamientos del agente
    void patrullar();
    void huir(Personaje *peligro);
    void detenerse();
    void perseguir(Personaje *objetivo);
    void atacarFijo();

public:
    AgenteInteligente(Personaje *personaje, double distanciaDeteccion,double intervaloDecision,Comportamiento comportamiento = NORMAL);

    // Actualizacion del agente
    void actualizar(double tiempo, const vector<Personaje*> &personajes);
    void setObjetivo(Personaje *objetivo);
    Personaje* getPersonaje();
    Estado getEstado();
    bool solicitarDisparo();
};

#endif // AGENTEINTELIGENTE_H

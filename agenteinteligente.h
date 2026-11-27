#ifndef AGENTEINTELIGENTE_H
#define AGENTEINTELIGENTE_H

#include "Personaje.h"
#include "Campesino.h"
#include "Militar.h"
#include "Guerrillero.h"
#include <vector>
using namespace std;

class AgenteInteligente{
public:
    // Estados que representan el comportamiento del agente inteligente
    enum Estado{
        QUIETO,
        PATRULLANDO,
        HUYENDO,
        ATACANDO
    };

private:
    Personaje *personaje;
    Estado estado;
    double distanciaDeteccion;
    double tiempoDecision;
    double intervaloDecision;
    double calcularDistancia(Personaje *otro);
    void patrullar();
    void huir(Personaje *peligro);
    void detenerse();
    Personaje *detectarPeligro(const std::vector<Personaje*> &personajes); // Consulta los personajes sin copiar el contenedor STL

public:
    AgenteInteligente(Personaje *personaje,double distanciaDeteccion,double intervaloDecision);
    void actualizar(double tiempo,const std::vector<Personaje*> &personajes);
    Personaje *getPersonaje();
    Estado getEstado();
    bool solicitarDisparo();
};

#endif // AGENTEINTELIGENTE_H

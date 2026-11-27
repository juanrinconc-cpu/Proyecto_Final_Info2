#include "agenteinteligente.h"

#include <random>
#include <cmath>

AgenteInteligente::AgenteInteligente(Personaje *personaje,double distanciaDeteccion,double intervaloDecision){
    this->personaje = personaje;
    this->distanciaDeteccion = distanciaDeteccion;
    this->intervaloDecision = intervaloDecision;
    tiempoDecision = intervaloDecision;
    estado = QUIETO;
}

double AgenteInteligente::calcularDistancia(Personaje *otro){
    double diferenciaX = personaje->x() - otro->x();
    double diferenciaY = personaje->y() - otro->y();

    return sqrt(diferenciaX * diferenciaX +diferenciaY * diferenciaY);
}

void AgenteInteligente::patrullar(){
    static random_device semilla;
    static mt19937 motor(semilla());

    uniform_int_distribution<int> decision(-1, 1);

    int movimiento = decision(motor);

    if (movimiento == 0){
        detenerse();
    }
    else{
        personaje->setDireccion(movimiento);
        personaje->setVelocidadX(movimiento * personaje->getVelocidadMovimiento());
        estado = PATRULLANDO;
    }
}

void AgenteInteligente::huir(Personaje *peligro){
    int direccion;
    if (peligro->x() > personaje->x()){
        direccion = -1;
    }
    else{
        direccion = 1;
    }

    personaje->setDireccion(direccion);

    personaje->setVelocidadX(direccion * personaje->getVelocidadMovimiento());

    estado = HUYENDO;
}

void AgenteInteligente::detenerse(){
    personaje->setVelocidadX(0);
    estado = QUIETO;
}

Personaje *AgenteInteligente::detectarPeligro(const std::vector<Personaje*> &personajes){
    Personaje *peligro = nullptr;
    double distanciaMenor = distanciaDeteccion;

    for (int i = 0; i < personajes.size(); i++){
        Personaje *otro = personajes[i];
        if (otro != nullptr &&otro != personaje &&otro->estaActiva()){
            if (dynamic_cast<Militar*>(otro) || dynamic_cast<Guerrillero*>(otro)){
                double distancia = calcularDistancia(otro);

                if (distancia <= distanciaMenor)
                {
                    distanciaMenor = distancia;
                    peligro = otro;
                }
            }
        }
    }

    return peligro;
}

void AgenteInteligente::actualizar(double tiempo, const vector<Personaje*> &personajes){
    if (personaje == nullptr || !personaje->estaActiva()){
        estado = QUIETO;
        return;
    }

    if (tiempo <= 0){
        return;
    }

    tiempoDecision = tiempoDecision + tiempo;

    if (dynamic_cast<Campesino*>(personaje)){
        Personaje *peligro = detectarPeligro(personajes);
        if (peligro != nullptr){
            huir(peligro);
            tiempoDecision = 0;
        }
        else if (estado == HUYENDO || tiempoDecision >= intervaloDecision){
            patrullar();
            tiempoDecision = 0;
        }
    }
    else if (dynamic_cast<Militar*>(personaje) || dynamic_cast<Guerrillero*>(personaje)){
        if (tiempoDecision >= intervaloDecision){
            static std::random_device semilla;
            static std::mt19937 motor(semilla());

            std::uniform_int_distribution<int> decision(0, 1);

            if (decision(motor) == 0){
                patrullar();
            }
            else{
                detenerse();
                estado = ATACANDO;
            }

            tiempoDecision = 0;
        }
    }
}

Personaje *AgenteInteligente::getPersonaje(){
    return personaje;
}

AgenteInteligente::Estado AgenteInteligente::getEstado(){
    return estado;
}

bool AgenteInteligente::solicitarDisparo(){
    return personaje != nullptr && personaje->estaActiva() &&   estado == ATACANDO;
}

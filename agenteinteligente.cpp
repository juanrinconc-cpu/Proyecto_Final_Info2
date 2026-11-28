#include "agenteinteligente.h"

AgenteInteligente::AgenteInteligente(Personaje *personaje,double distanciaDeteccion,double intervaloDecision, Comportamiento comportamiento){
    this->personaje = personaje;
    this->distanciaDeteccion = distanciaDeteccion;
    this->intervaloDecision = intervaloDecision;
    this->comportamiento = comportamiento;

    objetivo = nullptr;
    tiempoDecision = intervaloDecision;
    estado = QUIETO;

    if (comportamiento == LADRON){
        tiempoDecision = 0;
    }
}


double AgenteInteligente::calcularDistancia(Personaje *objetivo){
    double distanciaX = objetivo->x() - personaje->x();
    double distanciaY = objetivo->y() - personaje->y();

    return sqrt(distanciaX * distanciaX +distanciaY * distanciaY);
}

void AgenteInteligente::patrullar(){
    static random_device dispositivo;
    static mt19937 generador(dispositivo());

    uniform_int_distribution<int> distribucion(-1, 1);

    int direccion = distribucion(generador);

    if (direccion == 0){
        detenerse();
    }
    else{
        personaje->setDireccion(direccion);
        personaje->setVelocidadX(personaje->getVelocidadMovimiento() * direccion);
        estado = PATRULLANDO;
    }
}

void AgenteInteligente::setObjetivo(Personaje *objetivo){
    this->objetivo = objetivo;
}

void AgenteInteligente::huir(Personaje *peligro){
    if (peligro == nullptr){
        return;
    }

    int direccion;

    if (peligro->x() < personaje->x()){
        direccion = 1;
    }
    else{
        direccion = -1;
    }

    personaje->setDireccion(direccion);

    personaje->setVelocidadX(personaje->getVelocidadMovimiento() * direccion);

    estado = HUYENDO;
}

void AgenteInteligente::detenerse(){
    personaje->setVelocidadX(0);

    estado = QUIETO;
}

Personaje* AgenteInteligente::detectarPeligro(
    const vector<Personaje*> &personajes){

    Personaje *peligro = nullptr;

    double menorDistancia = distanciaDeteccion;

    for (unsigned long long i = 0; i < personajes.size(); i++){
        Personaje *objetivo = personajes[i];

        if (objetivo == nullptr ||objetivo == personaje ||!objetivo->estaActiva()){
            continue;
        }

        if (dynamic_cast<Militar*>(objetivo) != nullptr ||dynamic_cast<Guerrillero*>(objetivo) != nullptr){
            double distancia = calcularDistancia(objetivo);
            if (distancia <= menorDistancia){
                menorDistancia = distancia;
                peligro = objetivo;
            }
        }
    }

    return peligro;
}

Personaje* AgenteInteligente::buscarCampesino(const vector<Personaje*> &personajes){
    Personaje *campesino = nullptr;
    double menorDistancia = 0;

    for (unsigned long long i = 0; i < personajes.size(); i++){
        Personaje *objetivo = personajes[i];

        if (objetivo == nullptr ||objetivo == personaje ||!objetivo->estaActiva()){
            continue;
        }

        if (dynamic_cast<Campesino*>(objetivo) != nullptr){
            double distancia = calcularDistancia(objetivo);

            if (campesino == nullptr ||distancia < menorDistancia){
                menorDistancia = distancia;
                campesino = objetivo;
            }
        }
    }

    return campesino;
}

void AgenteInteligente::perseguir(Personaje *objetivo){
    if (objetivo == nullptr || !objetivo->estaActiva()){
        detenerse();
        return;
    }

    double centroPersonaje = personaje->x() + personaje->getAncho() / 2;

    double centroObjetivo = objetivo->x() +objetivo->getAncho() / 2;

    double diferencia = centroObjetivo - centroPersonaje;

    if (abs(diferencia) <= 5){
        detenerse();
        return;
    }

    int direccion;

    if (diferencia > 0){
        direccion = 1;
    }
    else{
        direccion = -1;
    }

    personaje->setDireccion(direccion);
    personaje->setVelocidadX(120 * direccion);
    estado = PERSIGUIENDO;
}

void AgenteInteligente::atacarFijo(){
    personaje->setVelocidadX(0);

    estado = ATACANDO;
}

void AgenteInteligente::actualizar(double tiempo, const vector<Personaje*> &personajes){
    if (personaje == nullptr || !personaje->estaActiva()){
        return;
    }

    if (tiempo <= 0){
        return;
    }

    if (comportamiento == FIJO){
        atacarFijo();
        return;
    }

    if (comportamiento == LADRON){
        tiempoDecision = tiempoDecision + tiempo;

        if (tiempoDecision >= 3 + intervaloDecision){
            tiempoDecision = tiempoDecision - (3 + intervaloDecision);
        }

        if (tiempoDecision < 3){
            perseguir(buscarCampesino(personajes));
        }
        else{
            detenerse();
        }

        return;
    }

    if (comportamiento == DEFENSOR){
        personaje->setVelocidadX(0);

        if (objetivo != nullptr && objetivo->estaActiva()){
            if (objetivo->x() < personaje->x()){
                personaje->setDireccion(-1);
            }
            else{
                personaje->setDireccion(1);
            }

            estado = ATACANDO;
        }
        else{
            detenerse();
        }

        return;
    }

    if (comportamiento == PATRULLERO){
        tiempoDecision = tiempoDecision + tiempo;

        if (tiempoDecision >= intervaloDecision){
            tiempoDecision = 0;
            patrullar();
        }

        return;
    }

    tiempoDecision = tiempoDecision + tiempo;

    if (dynamic_cast<Campesino*>(personaje) != nullptr){
        Personaje *peligro = detectarPeligro(personajes);

        if (peligro != nullptr){
            huir(peligro);
            return;
        }

        if (estado == HUYENDO || tiempoDecision >= intervaloDecision){
            tiempoDecision = 0;
            patrullar();
        }
    }
    else{
        if (tiempoDecision >= intervaloDecision){
            tiempoDecision = 0;

            static random_device dispositivo;
            static mt19937 generador(dispositivo());

            uniform_int_distribution<int> distribucion(0, 2);

            int decision = distribucion(generador);

            if (decision == 0){
                patrullar();
            }
            else if (decision == 1){
                detenerse();
            }
            else{
                personaje->setVelocidadX(0);
                estado = ATACANDO;
            }
        }
    }
}

Personaje* AgenteInteligente::getPersonaje(){
    return personaje;
}

AgenteInteligente::Estado AgenteInteligente::getEstado(){
    return estado;
}

bool AgenteInteligente::solicitarDisparo(){
    if (personaje == nullptr || !personaje->estaActiva()){
        return false;
    }

    if (comportamiento == LADRON){
        return false;
    }

    if (comportamiento == PATRULLERO ||comportamiento == DEFENSOR){
        return objetivo != nullptr && objetivo->estaActiva();
    }

    return estado == ATACANDO;
}
#include "fisica.h"

Fisica::Fisica(double ancho, double alto, double suelo, double gravedad){
    limiteAncho = ancho;
    limiteAlto = alto;
    this->suelo = suelo;
    this->gravedad = gravedad;
}

void Fisica::mover(Entidad *entidad, double tiempo){
    double nuevaX = entidad->x() + entidad->getVelocidadX() * tiempo;
    double nuevaY = entidad->y() + entidad->getVelocidadY() * tiempo;
    entidad->setPos(nuevaX, nuevaY);
}

void Fisica::aplicarGravedad(Entidad *entidad, double tiempo){
    double velocidad = entidad->getVelocidadY();
    velocidad = velocidad + gravedad * tiempo;
    entidad->setVelocidadY(velocidad);
}

void Fisica::saltar(Entidad *entidad, double impulso){
    if (estaEnSuelo(entidad)){
        entidad->setVelocidadY(-impulso);
    }
}

bool Fisica::detectarColision(Entidad *a, Entidad *b){
    if (!a->estaActiva() || !b->estaActiva() || a == b){
        return false;
    }
    return a->x() < b->x() + b->getAncho() &&a->x() + a->getAncho() > b->x() &&a->y() < b->y() + b->getAlto() && a->y() + a->getAlto() > b->y();
}

bool Fisica::estaEnSuelo(Entidad *entidad){
    return entidad->y() + entidad->getAlto() >= suelo;
}

void Fisica::verificarLimites(Entidad *entidad){
    double x = entidad->x();
    double y = entidad->y();

    if (x < 0){
        x = 0;
        entidad->setVelocidadX(0);
    }

    if (x + entidad->getAncho() > limiteAncho){
        x = limiteAncho - entidad->getAncho();
        entidad->setVelocidadX(0);
    }

    if (y < 0){
        y = 0;
        entidad->setVelocidadY(0);
    }

    if (y + entidad->getAlto() >= suelo){
        y = suelo - entidad->getAlto();

        if (entidad->getVelocidadY() > 0){
            entidad->setVelocidadY(0);
        }
    }

    entidad->setPos(x, y);
}

bool Fisica::fueraDelEscenario(Entidad *entidad){
    return entidad->x() + entidad->getAncho() <= 0 ||entidad->x() >= limiteAncho || entidad->y() + entidad->getAlto() <= 0 ||entidad->y() >= limiteAlto;
}

void Fisica::ajustarPostura(Personaje *personaje){
    double posicionInferior = personaje->y() + personaje->getAlto();

    if (personaje->estaAgachado()){
        personaje->setAlto(personaje->getAlturaAgachado());
    }
    else{
        personaje->setAlto(personaje->getAlturaNormal());
    }

    double nuevaY = posicionInferior - personaje->getAlto();

    personaje->setPos(personaje->x(), nuevaY);
}

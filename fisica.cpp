#include "fisica.h"

Fisica::Fisica(double ancho, double alto, double suelo, double gravedad){
    limiteAncho = ancho;
    limiteAlto = alto;
    this->suelo = suelo;
    this->gravedad = gravedad;
}

void Fisica::mover(Entidad *entidad, double tiempo){
    if (entidad == nullptr || !entidad->estaActiva()){
        return;
    }

    double x = entidad->x() + entidad->getVelocidadX() * tiempo;
    double y = entidad->y() + entidad->getVelocidadY() * tiempo;

    entidad->setPos(x, y);
}

void Fisica::aplicarGravedad(Entidad *entidad, double tiempo){
    if (entidad == nullptr || !entidad->estaActiva()){
        return;
    }

    double velocidad = entidad->getVelocidadY() + gravedad * tiempo;

    entidad->setVelocidadY(velocidad);
}

void Fisica::saltar(Entidad *entidad, double impulso){
    if (entidad == nullptr || !entidad->estaActiva()){
        return;
    }

    if (impulso > 0 && estaEnSuelo(entidad)){
        entidad->setVelocidadY(-impulso);
    }
}

bool Fisica::detectarColision(Entidad *entidad1, Entidad *entidad2){
    if (entidad1 == nullptr || entidad2 == nullptr){
        return false;
    }

    if (entidad1 == entidad2){
        return false;
    }

    if (!entidad1->estaActiva() || !entidad2->estaActiva()){
        return false;
    }

    return entidad1->x() < entidad2->x() + entidad2->getAncho() && entidad1->x() + entidad1->getAncho() > entidad2->x() &&
           entidad1->y() < entidad2->y() + entidad2->getAlto() && entidad1->y() + entidad1->getAlto() > entidad2->y();
}

bool Fisica::estaEnSuelo(Entidad *entidad){
    if (entidad == nullptr){
        return false;
    }

    return entidad->y() + entidad->getAlto() >= suelo;
}

void Fisica::verificarLimites(Entidad *entidad){
    if (entidad == nullptr || !entidad->estaActiva()){
        return;
    }

    double x = entidad->x();
    double y = entidad->y();

    if (x < 0){
        x = 0;
    }

    if (x + entidad->getAncho() > limiteAncho){
        x = limiteAncho - entidad->getAncho();
    }

    if (y < 0){
        y = 0;

        if (entidad->getVelocidadY() < 0){
            entidad->setVelocidadY(0);
        }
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
    if (entidad == nullptr){
        return true;
    }

    return entidad->x() + entidad->getAncho() < 0 ||entidad->x() > limiteAncho ||entidad->y() + entidad->getAlto() < 0 || entidad->y() > limiteAlto;
}

void Fisica::ajustarPostura(Personaje *personaje){
    if (personaje == nullptr || !personaje->estaActiva()){
        return;
    }

    double posicionInferior = personaje->y() + personaje->getAlto();

    if (personaje->estaAgachado()){
        personaje->setAlto(personaje->getAlturaAgachado());
    }
    else{
        personaje->setAlto(personaje->getAlturaNormal());
    }

    personaje->setPos(
        personaje->x(),
        posicionInferior - personaje->getAlto()
        );
}

bool Fisica::estaSobrePlataforma(Entidad *entidad, Entidad *plataforma){
    if (entidad == nullptr || plataforma == nullptr){
        return false;
    }

    if (!entidad->estaActiva() || !plataforma->estaActiva()){
        return false;
    }

    if (entidad->getVelocidadY() < 0){
        return false;
    }

    double posicionInferior = entidad->y() + entidad->getAlto();

    bool coincideHorizontalmente =
        entidad->x() + entidad->getAncho() > plataforma->x() &&
        entidad->x() < plataforma->x() + plataforma->getAncho();

    bool coincideVerticalmente =
        posicionInferior >= plataforma->y() - 0.5 &&
        posicionInferior <= plataforma->y() + 0.5;

    return coincideHorizontalmente && coincideVerticalmente;
}

bool Fisica::estaApoyado(Entidad *entidad, const vector<Entidad*> &plataformas){
    if (entidad == nullptr || !entidad->estaActiva()){
        return false;
    }

    if (entidad->getVelocidadY() < 0){
        return false;
    }

    if (estaEnSuelo(entidad)){
        return true;
    }

    for (unsigned long long i = 0; i < plataformas.size(); i++){
        if (estaSobrePlataforma(entidad, plataformas[i])){
            return true;
        }
    }

    return false;
}

void Fisica::resolverPlataformas(Entidad *entidad, double posicionAnteriorY, const vector<Entidad*> &plataformas){
    if (entidad == nullptr || !entidad->estaActiva()){
        return;
    }

    if (entidad->getVelocidadY() < 0){
        return;
    }

    double inferiorAnterior = posicionAnteriorY + entidad->getAlto();
    double inferiorActual = entidad->y() + entidad->getAlto();

    Entidad *plataformaElegida = nullptr;

    for (unsigned long long i = 0; i < plataformas.size(); i++){
        Entidad *plataforma = plataformas[i];

        if (plataforma == nullptr || !plataforma->estaActiva()){
            continue;
        }

        bool coincideHorizontalmente =
            entidad->x() + entidad->getAncho() > plataforma->x() &&
            entidad->x() < plataforma->x() + plataforma->getAncho();

        bool atraviesaSuperficie =
            inferiorAnterior <= plataforma->y() + 0.5 &&
            inferiorActual >= plataforma->y();

        if (coincideHorizontalmente && atraviesaSuperficie){
            if (plataformaElegida == nullptr ||
                plataforma->y() < plataformaElegida->y()){
                plataformaElegida = plataforma;
            }
        }
    }

    if (plataformaElegida != nullptr){
        entidad->setPos(
            entidad->x(),
            plataformaElegida->y() - entidad->getAlto()
            );

        entidad->setVelocidadY(0);
    }
}

void Fisica::saltar(Entidad *entidad, double impulso,const vector<Entidad*> &plataformas){
    if (entidad == nullptr || !entidad->estaActiva()){
        return;
    }

    if (impulso > 0 && estaApoyado(entidad, plataformas)){
        entidad->setVelocidadY(-impulso);
    }
}

bool Fisica::colisionConPlataformas(Entidad *entidad,  const vector<Entidad*> &plataformas){
    if (entidad == nullptr || !entidad->estaActiva()){
        return false;
    }

    for (unsigned long long i = 0; i < plataformas.size(); i++){
        if (detectarColision(entidad, plataformas[i])){
            return true;
        }
    }

    return false;
}
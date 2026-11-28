#include "personaje.h"

Personaje::Personaje(double ancho, double alto, int salud, double velocidadMovimiento, double impulsoSalto)
    : Entidad(ancho, alto){
    this->salud = salud;
    saludMaxima = salud;
    this->velocidadMovimiento = velocidadMovimiento;
    this->impulsoSalto = impulsoSalto;
    direccion = 1; // 1 derecha -1 izquierda
    agachado = false;
    alturaNormal = alto;
    alturaAgachado = alto * 0.45;
}

int Personaje::getSalud(){
    return salud;
}

int Personaje::getSaludMaxima(){
    return saludMaxima;
}

double Personaje::getVelocidadMovimiento(){
    if (agachado){
        return velocidadMovimiento * 0.5;
    }

    return velocidadMovimiento;
}

double Personaje::getImpulsoSalto(){
    if (agachado){
        return 0;
    }

    return impulsoSalto;
}

int Personaje::getDireccion(){
    return direccion;
}

void Personaje::setDireccion(int direccion){
    if (direccion == -1 || direccion == 1){
        this->direccion = direccion;
    }
}

void Personaje::recibirDanio(int danio){
    if (danio > 0 && estaVivo()){
        salud = salud - danio;

        if (salud <= 0){
            salud = 0;
            desactivar();
        }
    }
}

bool Personaje::estaAgachado(){
    return agachado;
}

void Personaje::agacharse(){
    agachado = true;
}

void Personaje::levantarse(){
    agachado = false;
}
double Personaje::getAlturaNormal(){
    return alturaNormal;
}

double Personaje::getAlturaAgachado(){
    return alturaAgachado;
}

bool Personaje::estaVivo(){
    return salud > 0;
}



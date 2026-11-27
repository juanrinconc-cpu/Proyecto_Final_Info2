#include "entidad.h"

Entidad::Entidad(double ancho, double alto)
    : QGraphicsPixmapItem(){
    this->ancho = ancho;
    this->alto = alto;
    velocidadX = 0;
    velocidadY = 0;
    activa = true;
}

Entidad::~Entidad(){
}

double Entidad::getVelocidadX(){
    return velocidadX;
}

double Entidad::getVelocidadY(){
    return velocidadY;
}

void Entidad::setVelocidadX(double vx){
    velocidadX = vx;
}

void Entidad::setVelocidadY(double vy){
    velocidadY = vy;
}

double Entidad::getAncho(){
    return ancho;
}

double Entidad::getAlto()
{
    return alto;
}

void Entidad::setAncho(double ancho){
    this->ancho = ancho;
}

void Entidad::setAlto(double alto){
    this->alto = alto;
}

bool Entidad::estaActiva(){
    return activa;
}

void Entidad::desactivar(){
    activa = false;
}
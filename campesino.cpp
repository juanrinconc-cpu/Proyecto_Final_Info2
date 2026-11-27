#include "campesino.h"

Campesino::Campesino(double ancho, double alto, int salud, double velocidadMovimiento, double impulsoSalto)
    : Personaje(ancho, alto, salud, velocidadMovimiento, impulsoSalto){
    alimentos = 0;
    nombre = "";
    cantidadHijos = 0;
    historiaPersonal = "";
}

int Campesino::getAlimentos(){
    return alimentos;
}

void Campesino::recolectarAlimentos(int cantidad){
    if (cantidad > 0 && estaVivo()){
        alimentos = alimentos + cantidad;
    }
}

void Campesino::perderAlimentos(int cantidad){
    if (cantidad > 0 && estaVivo()){
        alimentos = alimentos - cantidad;

        if (alimentos < 0){
            alimentos = 0;
        }
    }
}

string Campesino::getNombre(){
    return nombre;
}

void Campesino::setNombre(string nombre){
    this->nombre = nombre;
}

int Campesino::getCantidadHijos(){
    return cantidadHijos;
}

void Campesino::setCantidadHijos(int cantidad){
    if (cantidad >= 0){
        cantidadHijos = cantidad;
    }
}

string Campesino::getHistoriaPersonal(){
    return historiaPersonal;
}

void Campesino::setHistoriaPersonal(std::string historia){
    historiaPersonal = historia;
}

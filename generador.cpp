#include "generador.h"
#include <random>
using namespace std;

Generador::Generador(double anchoEscenario, double suelo, int valorAlimento)
{
    this->anchoEscenario = anchoEscenario;
    this->suelo = suelo;
    this->valorAlimento = valorAlimento;
}

// Clase anidada Alimento

Generador::Alimento::Alimento(double ancho, double alto,  int cantidad)
    : Entidad(ancho, alto){
    this->cantidad = cantidad;
}

int Generador::Alimento::getCantidad(){
    return cantidad;
}

// Clase anidada Proyectil

Generador::Proyectil::Proyectil(double ancho, double alto, int danio, int origen)
    : Entidad(ancho, alto){
    this->danio = danio;
    this->origen = origen;
}

int Generador::Proyectil::getDanio(){
    return danio;
}

int Generador::Proyectil::getOrigen(){
    return origen;
}

// Generacion de personajes

Campesino *Generador::generarCampesino(double x){
    Campesino *campesino = new Campesino(40, 60, 100, 200, 400);
    campesino->setPos(x, suelo - campesino->getAlto());
    return campesino;
}

Militar *Generador::generarMilitar(double x){
    Militar *militar = new Militar(40, 60, 100, 200, 400, 0.8);
    militar->setPos(x, suelo - militar->getAlto());
    return militar;
}

Guerrillero *Generador::generarGuerrillero(double x){
    Guerrillero *guerrillero = new Guerrillero(40, 60, 100, 180, 400, 1.2, 3);
    guerrillero->setPos(x, suelo - guerrillero->getAlto());
    return guerrillero;
}

// Generacion de alimentos

Generador::Alimento *Generador::generarAlimento(){
    Alimento *alimento = new Alimento(25, 25, valorAlimento);
    static random_device semilla;
    static mt19937 motor(semilla());

    uniform_real_distribution<double> posicion(0, anchoEscenario - alimento->getAncho());
    alimento->setPos(posicion(motor), 0);
    alimento->setVelocidadX(0);
    alimento->setVelocidadY(120);
    return alimento;
}

// Proyectiles militar

Generador::Proyectil *Generador::generarProyectil(Militar *militar){
    if (militar == nullptr || !militar->puedeDisparar()){
        return nullptr;
    }
    Proyectil *proyectil = new Proyectil(12, 6, 20, 1);
    proyectil->setVelocidadX(300 * militar->getDireccion());
    proyectil->setVelocidadY(0);
    double x;
    if (militar->getDireccion() == 1){
        x = militar->x() + militar->getAncho();
    }
    else{
        x = militar->x() - proyectil->getAncho();
    }

    double y = militar->y() + militar->getAlto() / 2   - proyectil->getAlto() / 2;

    proyectil->setPos(x, y);
    militar->reiniciarTiempoDisparo();
    return proyectil;
}

// proyectiles del guerrillero

Generador::Proyectil *Generador::generarProyectil(Guerrillero *guerrillero){
    if (guerrillero == nullptr || !guerrillero->puedeDisparar()){
        return nullptr;
    }
    Proyectil *proyectil = new Proyectil(12, 6, 20, 2);
    proyectil->setVelocidadX(300 * guerrillero->getDireccion());
    proyectil->setVelocidadY(0);
    double x;

    if (guerrillero->getDireccion() == 1){
        x = guerrillero->x() + guerrillero->getAncho();
    }
    else{
        x = guerrillero->x() - proyectil->getAncho();
    }

    double y = guerrillero->y() + guerrillero->getAlto() / 2   - proyectil->getAlto() / 2;
    proyectil->setPos(x, y);
    guerrillero->reiniciarTiempoDisparo();
    return proyectil;
}
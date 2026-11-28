#include "generador.h"
#include <random>
using namespace std;

Generador::Generador(double anchoEscenario, double suelo, int valorAlimento){
    this->anchoEscenario = anchoEscenario;
    this->suelo = suelo;
    this->valorAlimento = valorAlimento;
}

Generador::Alimento::Alimento(double ancho, double alto, int cantidad)
    : Entidad(ancho, alto){
    this->cantidad = cantidad;
}

int Generador::Alimento::getCantidad(){
    return cantidad;
}

Generador::Proyectil::Proyectil(double ancho, double alto, int danio, int origen, bool parabolico)
    : Entidad(ancho, alto){
    this->danio = danio;
    this->origen = origen;
    this->parabolico = parabolico;
}

Generador::Proyectil* Generador::generarProyectil(Guerrillero *guerrillero,Personaje *objetivo){
    if (guerrillero == nullptr || objetivo == nullptr){
        return nullptr;
    }

    if (!objetivo->estaActiva()){
        return nullptr;
    }

    Proyectil *proyectil = generarProyectil(guerrillero);

    if (proyectil == nullptr){
        return nullptr;
    }

    double x = objetivo->x() + objetivo->getAncho() / 2;
    double y = objetivo->y() + objetivo->getAlto() / 2;

    double diferenciaX = x - (proyectil->x() + proyectil->getAncho() / 2);
    double diferenciaY = y - (proyectil->y() + proyectil->getAlto() / 2);

    double distancia = sqrt(diferenciaX * diferenciaX + diferenciaY * diferenciaY);

    if (distancia > 0){
        proyectil->setVelocidadX(300 * diferenciaX / distancia);
        proyectil->setVelocidadY(300 * diferenciaY / distancia);
    }

    return proyectil;
}




int Generador::Proyectil::getDanio(){
    return danio;
}

int Generador::Proyectil::getOrigen(){
    return origen;
}

bool Generador::Proyectil::esParabolico(){
    return parabolico;
}

Campesino* Generador::generarCampesino(double x, int salud){
    Campesino *campesino = new Campesino(55, 120, salud, 200, 400);

    campesino->setPos(x, suelo - campesino->getAlto());

    return campesino;
}

Militar* Generador::generarMilitar(double x, double intervaloDisparo){
    Militar *militar = new Militar(65, 120, 100, 200, 550, intervaloDisparo);

    militar->setPos(x, suelo - militar->getAlto());

    return militar;
}

Guerrillero* Generador::generarGuerrillero(double x, double intervaloDisparo){
    Guerrillero *guerrillero = new Guerrillero(65, 120, 100, 180, 400, intervaloDisparo, 3);

    guerrillero->setPos(x, suelo - guerrillero->getAlto());

    return guerrillero;
}

Generador::Alimento* Generador::generarAlimento(){
    Alimento *alimento = new Alimento(35, 35, valorAlimento);

    static random_device dispositivo;
    static mt19937 generador(dispositivo());

    uniform_real_distribution<double> distribucion(0, anchoEscenario - alimento->getAncho());

    double x = distribucion(generador);

    alimento->setPos(x, 0);
    alimento->setVelocidadX(0);
    alimento->setVelocidadY(120);

    return alimento;
}

Generador::Proyectil* Generador::generarProyectil(Militar *militar){
    if (militar == nullptr || !militar->puedeDisparar()){
        return nullptr;
    }

    Proyectil *proyectil = new Proyectil(18, 6, 20, 1);

    proyectil->setVelocidadX(300 * militar->getDireccion());
    proyectil->setVelocidadY(0);

    double x;
    double y;

    if (militar->getDireccion() == 1){
        x = militar->x() + militar->getAncho();
    }
    else{
        x = militar->x() - proyectil->getAncho();
    }

    y = militar->y() + (militar->getAlto() - proyectil->getAlto()) / 2;

    proyectil->setPos(x, y);

    militar->reiniciarTiempoDisparo();

    return proyectil;
}

Generador::Proyectil* Generador::generarProyectil(Guerrillero *guerrillero){
    if (guerrillero == nullptr || !guerrillero->puedeDisparar()){
        return nullptr;
    }

    Proyectil *proyectil = new Proyectil(18, 6, 20, 2);

    proyectil->setVelocidadX(300 * guerrillero->getDireccion());
    proyectil->setVelocidadY(0);

    double x;
    double y;

    if (guerrillero->getDireccion() == 1){
        x = guerrillero->x() + guerrillero->getAncho();
    }
    else{
        x = guerrillero->x() - proyectil->getAncho();
    }

    y = guerrillero->y() + (guerrillero->getAlto() - proyectil->getAlto()) / 2;

    proyectil->setPos(x, y);

    guerrillero->reiniciarTiempoDisparo();

    return proyectil;
}

Generador::Proyectil* Generador::generarMortero(double x, double y, int direccion){
    if (direccion != 1 && direccion != -1){
        return nullptr;
    }

    Proyectil *mortero = new Proyectil(40, 16, 30, 0, true);

    mortero->setPos(x, y);
    mortero->setVelocidadX(220 * direccion);
    mortero->setVelocidadY(-650);

    return mortero;
}

Entidad* Generador::generarPlataforma(double x, double y, double ancho, double alto){
    Entidad *plataforma = new Entidad(ancho, alto);

    plataforma->setPos(x, y);
    plataforma->setVelocidadX(0);
    plataforma->setVelocidadY(0);

    return plataforma;
}
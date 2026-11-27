#ifndef GENERADOR_H
#define GENERADOR_H

#include "Entidad.h"
#include "Campesino.h"
#include "Militar.h"
#include "Guerrillero.h"

class Generador{
private:
    double anchoEscenario;
    double suelo;
    int valorAlimento;

public:
    class Alimento : public Entidad{
    private:
        int cantidad;

    public:
        Alimento(double ancho, double alto, int cantidad);

        int getCantidad();
    };

    class Proyectil : public Entidad
    {
    private:
        int danio;
        int origen; // 1 militar, 2 guerrillero

    public:
        Proyectil(double ancho, double alto, int danio, int origen);
        int getDanio();
        int getOrigen();
    };

    Generador(double anchoEscenario, double suelo, int valorAlimento);
    Campesino *generarCampesino(double x);
    Militar *generarMilitar(double x);
    Guerrillero *generarGuerrillero(double x);
    Alimento *generarAlimento();
    Proyectil *generarProyectil(Militar *militar); // Sobrecarga de acuerdo a el personaje que genera el proyectil
    Proyectil *generarProyectil(Guerrillero *guerrillero);
};

#endif // GENERADOR_H

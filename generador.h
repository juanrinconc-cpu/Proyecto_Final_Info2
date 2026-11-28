#ifndef GENERADOR_H
#define GENERADOR_H

#include "entidad.h"
#include "campesino.h"
#include "militar.h"
#include "guerrillero.h"
#include <cmath>
#include <random>

using namespace std;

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

    class Proyectil : public Entidad{
    private:
        int danio;
        int origen;
        bool parabolico;

    public:
        Proyectil(double ancho, double alto, int danio, int origen, bool parabolico = false);

        int getDanio();
        int getOrigen();
        bool esParabolico();
    };

    Generador(double anchoEscenario, double suelo, int valorAlimento);

    // Generacion de personajes
    Campesino* generarCampesino(double x, int salud=100);
    Militar* generarMilitar(double x, double intervaloDisparo = 0.8);
    Guerrillero* generarGuerrillero(double x, double intervaloDisparo = 1.2);

    // Generacion de alimentos
    Alimento* generarAlimento();

    // Generacion de proyectiles
    Proyectil* generarProyectil(Guerrillero *guerrillero, Personaje *objetivo);
    Proyectil* generarProyectil(Militar *militar);
    Proyectil* generarProyectil(Guerrillero *guerrillero);
    Proyectil* generarMortero(double x, double y, int direccion);

    // Generacion de plataformas
    Entidad* generarPlataforma(double x, double y, double ancho, double alto);
};



#endif // GENERADOR_H

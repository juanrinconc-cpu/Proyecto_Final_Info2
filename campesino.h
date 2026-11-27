#ifndef CAMPESINO_H
#define CAMPESINO_H

#include "personaje.h"
#include <string>
using namespace std;

class Campesino : public Personaje // Herencia: adquiere la salud, el movimiento y las propiedades fisicas y graficas de Personaje
{
private:
    int alimentos;
    string nombre;
    int cantidadHijos;
    string historiaPersonal;

public:
    Campesino(double ancho, double alto, int salud,double velocidadMovimiento, double impulsoSalto);
    int getAlimentos();
    void recolectarAlimentos(int cantidad); // items recolectados y robados
    void perderAlimentos(int cantidad);
    string getNombre();
    void setNombre(string nombre);
    int getCantidadHijos();
    void setCantidadHijos(int cantidad);
    string getHistoriaPersonal();
    void setHistoriaPersonal(string historia);
};

#endif // CAMPESINO_H

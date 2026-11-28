#ifndef GUERRILLERO_H
#define GUERRILLERO_H

#include "personaje.h"
#include "campesino.h"

using namespace std;

class Guerrillero : public Personaje{
private:
    double intervaloDisparo;
    double tiempoDesdeDisparo;
    int cantidadRobo;
    bool robando;
    bool ladron;

public:
    Guerrillero(double ancho, double alto, int salud, double velocidadMovimiento, double impulsoSalto,double intervaloDisparo, int cantidadRobo);

    // Control de disparos
    bool puedeDisparar();
    void actualizarTiempoDisparo(double tiempo);
    void reiniciarTiempoDisparo();

    // Robo de alimentos
    void robarAlimentos(Campesino *campesino);
    void finalizarRobo();
    int getCantidadRobo();

    // guerrillero ladron
    bool esLadron();
    void setLadron(bool ladron);
};



#endif // GUERRILLERO_H

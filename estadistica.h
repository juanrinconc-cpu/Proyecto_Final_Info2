#ifndef ESTADISTICA_H
#define ESTADISTICA_H

#include <string>
using namespace std;

class Estadistica{
private:
    int alimentosRecolectados;
    int guerrillerosDerrotados;
    int victimasCiviles;
    double tiempoCampesino;
    double tiempoMilitar;
    bool victoriaCampesino;
    bool victoriaMilitar;
    bool registroCampesino;  // Permiten diferenciar una derrota de un nivel sin jugar
    bool registroMilitar;

public:
    Estadistica();
    void registrarCampesino(bool victoria, int alimentos, double tiempo);
    void registrarMilitar(bool victoria, int derrotados, int victimas, double tiempo);
    int getAlimentosRecolectados();
    int getGuerrillerosDerrotados();
    int getVictimasCiviles();
    double getTiempoCampesino();
    double getTiempoMilitar();
    double getTiempoTotal();
    bool getVictoriaCampesino();
    bool getVictoriaMilitar();
    string resumenCampesino();
    string resumenMilitar();
    void reiniciar();
};

#endif // ESTADISTICA_H

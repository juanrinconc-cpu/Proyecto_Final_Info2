#ifndef NIVELMILITAR_H
#define NIVELMILITAR_H

#include "nivel.h"
#include <vector>
#include <string>

using namespace std;

class NivelMilitar : public Nivel{
private:
    int cantidadGuerrilleros;
    int cantidadCampesinos;
    int victimasCiviles;

    // Contenedor STL que conserva la informacion de las victimas
    vector<string> historiasVictimas;

    void procesarDisparoJugador();
    void procesarDanio();
    void registrarVictima(Campesino *campesino);

protected:
    // Redefinicion de los metodos virtuales puros de Nivel
    void procesarEventos(double tiempo) override;
    void procesarColisiones() override;
    void verificarResultado() override;
    void actualizarObjetivo() override;

public:
    NivelMilitar(Grafica *grafica, Sonidos *sonidos, double ancho, double alto, double suelo);

    void iniciar() override;

    int getGuerrillerosRestantes();
    int getVictimasCiviles();

    const vector<string> &getHistoriasVictimas();
};

#endif // NIVELMILITAR_H

#ifndef NIVELCAMPESINO_H
#define NIVELCAMPESINO_H

#include "nivel.h"

using namespace std;

class NivelCampesino : public Nivel{
private:
    int metaAlimentos;
    double intervaloAlimentos; // Control de la generacion mediante el temporizador general
    double tiempoAlimentos;
    void generarAlimento();
    void procesarRecoleccion();
    void procesarRobos();
    void procesarDanio();

protected:
    void procesarEventos(double tiempo) override; // Redefinicion de los metodos virtuales puros de Nivel
    void procesarColisiones() override;
    void verificarResultado() override;
    void actualizarObjetivo() override;

public:
    NivelCampesino(Grafica *grafica, Sonidos *sonidos, double ancho, double alto, double suelo);
    void iniciar() override;
    int getAlimentosRecolectados();
};

#endif // NIVELCAMPESINO_H

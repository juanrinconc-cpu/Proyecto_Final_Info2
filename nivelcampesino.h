#ifndef NIVELCAMPESINO_H
#define NIVELCAMPESINO_H

#include "nivel.h"

using namespace std;

class NivelCampesino : public Nivel{
private:
    int metaAlimentos;
    double intervaloAlimentos;
    double tiempoAlimentos;
    double intervaloMorteros;
    double tiempoMorteros;

    // Generacion de elementos del escenario
    void generarAlimento();
    void generarMortero();
    void crearPlataformas();

    // Procesamiento de colisiones
    void procesarRecoleccion();
    void procesarRobos();
    void procesarDanio();

protected:
    // Comportamiento especifico del nivel campesino
    void procesarEventos(double tiempo) override;
    void procesarColisiones() override;
    void verificarResultado() override;
    void actualizarObjetivo() override;

public:
    NivelCampesino(Grafica *grafica, Sonidos *sonidos,double ancho, double alto, double suelo);
    void iniciar() override;
    int getAlimentosRecolectados();
};

#endif // NIVELCAMPESINO_H

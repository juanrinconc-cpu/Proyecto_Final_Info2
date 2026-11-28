#ifndef NIVEL_H
#define NIVEL_H

#include "graficas.h"
#include "sonidos.h"
#include "Fisica.h"
#include "Generador.h"
#include "AgenteInteligente.h"
#include <vector>
#include <QDebug>
using namespace std;


class Nivel{ // Clase base abstracta para los niveles del videojuego
protected:
    Grafica *grafica;
    Sonidos *sonidos;

    // Composicion de los sistemas propios del nivel
    Fisica fisica;
    Generador generador;

    Personaje *jugador;

    // Contenedores STL para administrar las entidades
    vector<Personaje*> personajes;
    vector<Generador::Alimento*> alimentos;
    vector<Generador::Proyectil*> proyectiles;
    vector<AgenteInteligente*> agentes;

    double tiempoTranscurrido;
    bool terminado;
    bool victoria;

    void agregarPersonaje(Personaje *personaje);

    void agregarAgente(Personaje *personaje,double distancia,double intervalo);

    void agregarProyectil(Generador::Proyectil *proyectil);

    void actualizarJugador();
    void actualizarAgentes(double tiempo);
    void actualizarDisparos(double tiempo);
    void actualizarFisica(double tiempo);
    void actualizarGrafica();

    void eliminarInactivos();

    // Metodos virtuales puros propios de cada nivel
    virtual void procesarEventos(double tiempo) = 0;
    virtual void procesarColisiones() = 0;
    virtual void verificarResultado() = 0;
    virtual void actualizarObjetivo() = 0;

public:
    Nivel(Grafica *grafica, Sonidos *sonidos,double ancho, double alto, double suelo);

    virtual ~Nivel(); // Destructor virtual para eliminar correctamente los niveles derivados
    virtual void iniciar() = 0;
    void actualizar(double tiempo);
    bool estaTerminado();
    bool getVictoria();
    double getTiempoTranscurrido();
    void limpiar();
};
#endif // NIVEL_H

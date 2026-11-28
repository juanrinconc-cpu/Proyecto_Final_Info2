#ifndef NIVEL_H
#define NIVEL_H

#include "graficas.h"
#include "sonidos.h"
#include "fisica.h"
#include "generador.h"
#include "agenteinteligente.h"
#include <vector>
#include <map>

using namespace std;

class Nivel{
protected:
    Grafica *grafica;
    Sonidos *sonidos;
    Fisica fisica;
    Generador generador;
    Personaje *jugador;
    vector<Personaje*> personajes;
    vector<Generador::Alimento*> alimentos;
    vector<Generador::Proyectil*> proyectiles;
    vector<AgenteInteligente*> agentes;
    vector<Entidad*> plataformas;
    map<Personaje*, double> tiemposDisparo;
    double sueloEscenario;
    double tiempoTranscurrido;
    bool terminado;
    bool victoria;

    void agregarPersonaje(Personaje *personaje);
    void agregarAgente(Personaje *personaje, double distancia, double intervalo,AgenteInteligente::Comportamiento comportamiento = AgenteInteligente::NORMAL);
    void agregarProyectil(Generador::Proyectil *proyectil,Personaje *personaje = nullptr);
    void agregarPlataforma(Entidad *plataforma);
    void actualizarJugador();
    void actualizarAgentes(double tiempo);
    void actualizarDisparos(double tiempo);
    void actualizarFisica(double tiempo);
    void actualizarGrafica();
    void eliminarInactivos();
    virtual void procesarEventos(double tiempo) = 0;
    virtual void procesarColisiones() = 0;
    virtual void verificarResultado() = 0;
    virtual void actualizarObjetivo() = 0;

public:
    Nivel(Grafica *grafica, Sonidos *sonidos,double ancho, double alto, double suelo);
    virtual ~Nivel();
    virtual void iniciar() = 0;
    void actualizar(double tiempo);
    void limpiar();
    bool estaTerminado();
    bool getVictoria();
    double getTiempoTranscurrido();
};

#endif // NIVEL_H

#ifndef GRAFICAS_H
#define GRAFICAS_H

#include "controles.h"
#include "entidad.h"
#include "personaje.h"
#include "campesino.h"
#include "militar.h"
#include "guerrillero.h"
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QPixmap>
#include <QTransform>
#include <map>
#include <string>
#include <QBrush>
#include <QFont>
#include <QDebug>
#include <QImage>
#include <QPainter>
#include <cmath>

using namespace std;

class Grafica : public Control{
private:
    QGraphicsScene *escena;
    int anchoEscenario;
    int altoEscenario;
    map<string, QPixmap> imagenes;
    QGraphicsTextItem *textoSalud;
    QGraphicsTextItem *textoObjetivo;

public:
    Grafica(int ancho, int alto);

    // Administracion de la escena
    QGraphicsScene* getEscena();
    void establecerFondo(QString ruta);
    void agregarEntidad(Entidad *entidad);
    void retirarEntidad(Entidad *entidad);
    void limpiarEscena();

    // Administracion de imagenes
    void cargarImagen(string nombre, QString ruta);
    void asignarImagen(Entidad *entidad, string nombre);
    void actualizarPersonaje(Personaje *personaje, bool disparando = false);

    // Representacion de plataformas y morteros
    void dibujarPlataforma(Entidad *plataforma);
    void actualizarMortero(Entidad *mortero);

    // Informacion de la partida
    void actualizarSalud(int salud, int saludMaxima);
    void actualizarObjetivo(QString texto);
};

#endif // GRAFICAS_H

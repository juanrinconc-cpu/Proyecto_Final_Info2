#ifndef GRAFICAS_H
#define GRAFICAS_H

#include "controles.h"
#include "Campesino.h"
#include "Militar.h"
#include "Guerrillero.h"
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QPixmap>
#include <QString>
#include <map>
#include <string>
#include <QTransform>
#include <QBrush>
#include <QFont>
#include <QDebug>
#include <QImage>


#include <QDebug>

using namespace std;

class Grafica : public Control
{
private:
    QGraphicsScene *escena;

    int anchoEscenario;
    int altoEscenario;

    // Contenedor STL para relacionar el nombre
    map<string, QPixmap> imagenes;

    // Elementos graficos para mostrar informacion de la partida
    QGraphicsTextItem *textoSalud;
    QGraphicsTextItem *textoObjetivo;

public:
    Grafica(int ancho, int alto);
    QGraphicsScene *getEscena();
    void cargarImagen(std::string nombre, QString ruta);
    void establecerFondo(QString ruta);
    void agregarEntidad(Entidad *entidad);
    void retirarEntidad(Entidad *entidad);
    void asignarImagen(Entidad *entidad, std::string nombre);
    void actualizarPersonaje(Personaje *personaje);
    void actualizarSalud(int salud, int saludMaxima);
    void actualizarObjetivo(QString texto);
    void limpiarEscena();
};

#endif // GRAFICAS_H

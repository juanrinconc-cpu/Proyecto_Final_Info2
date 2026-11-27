#ifndef ENTIDAD_H
#define ENTIDAD_H
#include <QGraphicsPixmapItem>

class Entidad: public QGraphicsPixmapItem
{
protected:
    double velocidadX;
    double velocidadY;
    double ancho;
    double alto;
    bool activa;

public:
    Entidad(double ancho, double alto);
    virtual ~Entidad(); // eliminar objetos de clases derivadas(funciona con punteros)
    double getVelocidadX();
    double getVelocidadY();
    void setVelocidadX(double vx);
    void setVelocidadY(double vy);
    double getAncho();
    double getAlto();
    void setAncho(double ancho);
    void setAlto(double alto);
    bool estaActiva();
    void desactivar();
};

#endif // ENTIDAD_H

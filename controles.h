#ifndef CONTROLES_H
#define CONTROLES_H

#include <QGraphicsView>
#include <QKeyEvent>
#include <set>
#include "Personaje.h"
#include "Fisica.h"
using namespace std;

class Control : public QGraphicsView // Herencia de Qt para uso del teclado
{
private:
    set<int> teclasPresionadas; // Contenedor STL que almacena las teclas sin repetirlas

protected:
    void keyPressEvent(QKeyEvent *evento);
    void keyReleaseEvent(QKeyEvent *evento);

public:
    Control();
    bool teclaPresionada(int tecla);
    void procesarMovimiento(Personaje *personaje, Fisica *fisica);
    bool solicitarDisparo();
    void limpiarTeclas();
};


#endif // CONTROLES_H

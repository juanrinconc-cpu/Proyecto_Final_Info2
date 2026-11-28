#ifndef CONTROLES_H
#define CONTROLES_H

#include <QGraphicsView>
#include <QKeyEvent>
#include <set>
#include <vector>
#include "personaje.h"
#include "fisica.h"

using namespace std;

class Control : public QGraphicsView{
private:
    set<int> teclasPresionadas;

protected:
    // Captura de eventos del teclado
    void keyPressEvent(QKeyEvent *evento) override;
    void keyReleaseEvent(QKeyEvent *evento) override;

public:
    Control();

    // Consulta y procesamiento de controles
    bool teclaPresionada(int tecla);

    void procesarMovimiento(Personaje *personaje, Fisica *fisica,
                            const vector<Entidad*> &plataformas = {});

    bool solicitarDisparo();
    void limpiarTeclas();
};


#endif // CONTROLES_H

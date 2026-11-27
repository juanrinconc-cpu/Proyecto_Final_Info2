#include "controles.h"

Control::Control() : QGraphicsView(){
    setFocusPolicy(Qt::StrongFocus);
}

void Control::keyPressEvent(QKeyEvent *evento){
    if (!evento->isAutoRepeat()){
        teclasPresionadas.insert(evento->key());
    }
}

void Control::keyReleaseEvent(QKeyEvent *evento){
    if (!evento->isAutoRepeat()){
        teclasPresionadas.erase(evento->key());
    }
}

bool Control::teclaPresionada(int tecla){
    return teclasPresionadas.count(tecla) > 0;
}

void Control::procesarMovimiento(Personaje *personaje, Fisica *fisica){
    if (personaje == nullptr || fisica == nullptr){
        return;
    }

    if (!personaje->estaActiva()){
        return;
    }


    if (teclaPresionada(Qt::Key_S)){ // Control de la postura agachado
        if (!personaje->estaAgachado())
        {
            personaje->agacharse();
            fisica->ajustarPostura(personaje);
        }
    }
    else{
        if (personaje->estaAgachado()){
            personaje->levantarse();
            fisica->ajustarPostura(personaje);
        }
    }

    if (teclaPresionada(Qt::Key_A) && !teclaPresionada(Qt::Key_D)){ // Movimiento horizontal
        personaje->setDireccion(-1);
        personaje->setVelocidadX(-personaje->getVelocidadMovimiento());
    }
    else if (teclaPresionada(Qt::Key_D) && !teclaPresionada(Qt::Key_A)){
        personaje->setDireccion(1);
        personaje->setVelocidadX(personaje->getVelocidadMovimiento());
    }
    else{
        personaje->setVelocidadX(0);
    }

    // Salto del personaje
    if (teclaPresionada(Qt::Key_W) && !personaje->estaAgachado()){
        fisica->saltar(personaje, personaje->getImpulsoSalto());
    }
}

bool Control::solicitarDisparo(){
    return teclaPresionada(Qt::Key_Space);
}

void Control::limpiarTeclas(){
    teclasPresionadas.clear();
}

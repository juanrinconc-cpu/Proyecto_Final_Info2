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

void Control::procesarMovimiento(Personaje *personaje, Fisica *fisica,const vector<Entidad*> &plataformas){
    if (personaje == nullptr || fisica == nullptr){
        return;
    }

    if (!personaje->estaActiva()){
        return;
    }

    if (teclaPresionada(Qt::Key_S)){
        if (!personaje->estaAgachado()){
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

    double velocidad = personaje->getVelocidadMovimiento();

    if (teclaPresionada(Qt::Key_A) && !teclaPresionada(Qt::Key_D)){
        personaje->setVelocidadX(-velocidad);
        personaje->setDireccion(-1);
    }
    else if (teclaPresionada(Qt::Key_D) && !teclaPresionada(Qt::Key_A)){
        personaje->setVelocidadX(velocidad);
        personaje->setDireccion(1);
    }
    else{
        personaje->setVelocidadX(0);
    }

    if (teclaPresionada(Qt::Key_W) && !personaje->estaAgachado()){
        fisica->saltar(personaje, personaje->getImpulsoSalto(), plataformas);
    }
}

bool Control::solicitarDisparo(){
    return teclaPresionada(Qt::Key_Space);
}

void Control::limpiarTeclas(){
    teclasPresionadas.clear();
}
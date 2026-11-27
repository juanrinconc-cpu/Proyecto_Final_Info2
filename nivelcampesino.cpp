#include "nivelcampesino.h"

NivelCampesino::NivelCampesino(Grafica *grafica, Sonidos *sonidos, double ancho, double alto, double suelo)
    : Nivel(grafica, sonidos, ancho, alto, suelo){
    metaAlimentos = 20;
    intervaloAlimentos = 1.5;
    tiempoAlimentos = 0;
}

void NivelCampesino::iniciar(){
    double ancho = grafica->getEscena()->width();

    grafica->establecerFondo(":/imagenes/fondo_campesino.png");

    jugador = generador.generarCampesino(ancho * 0.5 - 20);
    agregarPersonaje(jugador);

    Guerrillero *guerrillero1 = generador.generarGuerrillero(ancho * 0.10);
    Guerrillero *guerrillero2 = generador.generarGuerrillero(ancho * 0.70);

    Militar *militar1 = generador.generarMilitar(ancho * 0.25);
    Militar *militar2 = generador.generarMilitar(ancho * 0.85);

    agregarPersonaje(guerrillero1);
    agregarPersonaje(guerrillero2);
    agregarPersonaje(militar1);
    agregarPersonaje(militar2);

    agregarAgente(guerrillero1, 150, 2.0);
    agregarAgente(guerrillero2, 150, 2.5);
    agregarAgente(militar1, 150, 3.0);
    agregarAgente(militar2, 150, 3.5);

    generarAlimento();

    actualizarGrafica();

    sonidos->reproducirMusica("qrc:/sonidos/ambiente_campesino.mp3");
}

void NivelCampesino::generarAlimento(){
    Generador::Alimento *alimento = generador.generarAlimento();

    alimentos.push_back(alimento);

    grafica->asignarImagen(alimento, "alimento");
    grafica->agregarEntidad(alimento);
}

void NivelCampesino::procesarEventos(double tiempo){
    tiempoAlimentos = tiempoAlimentos + tiempo;

    if (tiempoAlimentos >= intervaloAlimentos){
        generarAlimento();
        tiempoAlimentos = tiempoAlimentos - intervaloAlimentos;
    }
}

void NivelCampesino::procesarRecoleccion(){
    Campesino *campesino = dynamic_cast<Campesino*>(jugador);

    if (campesino == nullptr || !campesino->estaActiva()){
        return;
    }

    for (unsigned long long i = 0; i < alimentos.size(); i++){
        if (fisica.detectarColision(campesino, alimentos[i])){
            campesino->recolectarAlimentos(alimentos[i]->getCantidad());
            alimentos[i]->desactivar();

            sonidos->reproducirEfecto("recoleccion");
        }
    }
}

void NivelCampesino::procesarRobos(){
    Campesino *campesino = dynamic_cast<Campesino*>(jugador);

    if (campesino == nullptr || !campesino->estaActiva()){
        return;
    }

    for (unsigned long long i = 0; i < personajes.size(); i++){
        Guerrillero *guerrillero = dynamic_cast<Guerrillero*>(personajes[i]);

        if (guerrillero != nullptr && guerrillero->estaActiva()){
            if (fisica.detectarColision(campesino, guerrillero)){
                int alimentosAntes = campesino->getAlimentos();

                guerrillero->robarAlimentos(campesino);

                if (campesino->getAlimentos() < alimentosAntes){
                    sonidos->reproducirEfecto("robo");
                }
            }
            else{
                guerrillero->finalizarRobo();
            }
        }
    }
}

void NivelCampesino::procesarDanio(){
    if (jugador == nullptr || !jugador->estaActiva()){
        return;
    }

    for (unsigned long long i = 0; i < proyectiles.size(); i++){
        if (fisica.detectarColision(jugador, proyectiles[i])){
            jugador->recibirDanio(proyectiles[i]->getDanio());

            proyectiles[i]->desactivar();

            sonidos->reproducirEfecto("danio");
        }
    }
}

void NivelCampesino::procesarColisiones(){
    procesarRecoleccion();
    procesarRobos();
    procesarDanio();
}

void NivelCampesino::verificarResultado(){
    Campesino *campesino = dynamic_cast<Campesino*>(jugador);

    if (campesino == nullptr){
        return;
    }

    if (!campesino->estaVivo()){
        terminado = true;
        victoria = false;

        sonidos->detenerMusica();
        sonidos->reproducirEfecto("derrota");
    }
    else if (campesino->getAlimentos() >= metaAlimentos){
        terminado = true;
        victoria = true;

        sonidos->detenerMusica();
        sonidos->reproducirEfecto("victoria");
    }
}

void NivelCampesino::actualizarObjetivo(){
    grafica->actualizarObjetivo(
        QString("Alimentos: %1/%2")
            .arg(getAlimentosRecolectados())
            .arg(metaAlimentos)
        );
}

int NivelCampesino::getAlimentosRecolectados(){
    Campesino *campesino = dynamic_cast<Campesino*>(jugador);

    if (campesino != nullptr){
        return campesino->getAlimentos();
    }

    return 0;
}

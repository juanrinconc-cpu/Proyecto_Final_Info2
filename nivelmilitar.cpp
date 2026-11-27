#include "nivelmilitar.h"

NivelMilitar::NivelMilitar(Grafica *grafica, Sonidos *sonidos, double ancho, double alto, double suelo)
    : Nivel(grafica, sonidos, ancho, alto, suelo){
    cantidadGuerrilleros = 3;
    cantidadCampesinos = 4;
    victimasCiviles = 0;
}

void NivelMilitar::iniciar(){
    double ancho = grafica->getEscena()->width();

    grafica->establecerFondo(":/imagenes/fondo_militar.png");

    jugador = generador.generarMilitar(ancho * 0.05);
    agregarPersonaje(jugador);

    for (int i = 0; i < cantidadGuerrilleros; i++){
        double posicion = ancho * (i + 1.0) / (cantidadGuerrilleros + 1);

        Guerrillero *guerrillero = generador.generarGuerrillero(posicion);

        agregarPersonaje(guerrillero);
        agregarAgente(guerrillero, 150, 2.0 + i * 0.5);
    }

    vector<string> nombres = {
        "Jose",
        "Maria",
        "Antonio",
        "Elena"
    };

    vector<int> hijos = {
        3, 2, 4, 1
    };

    vector<string> historias = {
        "Agricultor que sostenia a su familia mediante el cultivo de cafe.",
        "Campesina que trabajaba en una pequena parcela familiar.",
        "Trabajador rural que habia vivido toda su vida en la region.",
        "Madre que buscaba garantizar la educacion de su hijo."
    };

    for (int i = 0; i < cantidadCampesinos; i++){
        double posicion = ancho * (i + 1.0) / (cantidadCampesinos + 1);

        Campesino *campesino = generador.generarCampesino(posicion);

        unsigned long long indice = i % nombres.size();

        campesino->setNombre(nombres[indice]);
        campesino->setCantidadHijos(hijos[indice]);
        campesino->setHistoriaPersonal(historias[indice]);

        agregarPersonaje(campesino);
        agregarAgente(campesino, 150, 2.5 + i * 0.5);
    }

    actualizarGrafica();

    sonidos->reproducirMusica("qrc:/sonidos/ambiente_militar.mp3");
}

void NivelMilitar::procesarDisparoJugador(){
    Militar *militar = dynamic_cast<Militar*>(jugador);

    if (militar != nullptr && grafica->solicitarDisparo()){
        agregarProyectil(generador.generarProyectil(militar));
    }
}

void NivelMilitar::procesarEventos(double){
    procesarDisparoJugador();
}

void NivelMilitar::procesarDanio(){
    for (unsigned long long i = 0; i < proyectiles.size(); i++){
        Generador::Proyectil *proyectil = proyectiles[i];

        if (!proyectil->estaActiva()){
            continue;
        }

        for (unsigned long long j = 0; j < personajes.size(); j++){
            Personaje *personaje = personajes[j];

            if (!personaje->estaActiva()){
                continue;
            }

            Militar *militar = dynamic_cast<Militar*>(personaje);
            Guerrillero *guerrillero = dynamic_cast<Guerrillero*>(personaje);
            Campesino *campesino = dynamic_cast<Campesino*>(personaje);

            int origen = proyectil->getOrigen();

            if (origen == 1 && militar != nullptr){
                continue;
            }

            if (origen == 2 && guerrillero != nullptr){
                continue;
            }

            if (fisica.detectarColision(proyectil, personaje)){
                personaje->recibirDanio(proyectil->getDanio());

                proyectil->desactivar();

                sonidos->reproducirEfecto("danio");

                if (campesino != nullptr && origen == 1 && !campesino->estaVivo()){
                    registrarVictima(campesino);
                }

                break;
            }
        }
    }
}

void NivelMilitar::registrarVictima(Campesino *campesino){
    if (campesino != nullptr){
        victimasCiviles++;

        string historia = "Nombre: " + campesino->getNombre();

        historia = historia + "\nHijos: " + to_string(campesino->getCantidadHijos());

        historia = historia + "\nHistoria: " + campesino->getHistoriaPersonal();

        historiasVictimas.push_back(historia);
    }
}

void NivelMilitar::procesarColisiones(){
    procesarDanio();
}

int NivelMilitar::getGuerrillerosRestantes(){
    int restantes = 0;

    for (unsigned long long i = 0; i < personajes.size(); i++){
        Guerrillero *guerrillero = dynamic_cast<Guerrillero*>(personajes[i]);

        if (guerrillero != nullptr && guerrillero->estaActiva()){
            restantes++;
        }
    }

    return restantes;
}

int NivelMilitar::getGuerrillerosDerrotados(){
    return cantidadGuerrilleros - getGuerrillerosRestantes();
}



int NivelMilitar::getVictimasCiviles(){
    return victimasCiviles;
}

const vector<string> &NivelMilitar::getHistoriasVictimas(){
    return historiasVictimas;
}

void NivelMilitar::verificarResultado(){
    if (jugador == nullptr){
        return;
    }

    if (!jugador->estaVivo()){
        terminado = true;
        victoria = false;

        sonidos->detenerMusica();
        sonidos->reproducirEfecto("derrota");
    }
    else if (getGuerrillerosRestantes() == 0){
        terminado = true;
        victoria = true;

        sonidos->detenerMusica();
        sonidos->reproducirEfecto("victoria");
    }
}

void NivelMilitar::actualizarObjetivo(){
    grafica->actualizarObjetivo(
        QString("Guerrilleros restantes: %1\nVictimas civiles: %2")
            .arg(getGuerrillerosRestantes())
            .arg(victimasCiviles)
        );
}

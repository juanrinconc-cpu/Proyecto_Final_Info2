#include "nivelmilitar.h"

NivelMilitar::NivelMilitar(Grafica *grafica, Sonidos *sonidos, double ancho, double alto, double suelo)
    : Nivel(grafica, sonidos, ancho, alto, suelo){
    cantidadGuerrilleros = 6;
    cantidadCampesinos = 4;
    victimasCiviles = 0;
}

void NivelMilitar::iniciar(){
    grafica->establecerFondo(":/imagenes/fondo_militar.png");

    double ancho = grafica->getEscena()->width();

    Militar *militar = generador.generarMilitar(ancho * 0.05, 0.5);

    jugador = militar;

    agregarPersonaje(militar);

    crearPlataformas();

    Guerrillero *patrullero1 = generador.generarGuerrillero(200, 8);
    Guerrillero *patrullero2 = generador.generarGuerrillero(550, 8);

    patrullero1->setDireccion(1);
    patrullero2->setDireccion(-1);

    agregarPersonaje(patrullero1);
    agregarPersonaje(patrullero2);

    agregarAgente(patrullero1, 150, 2, AgenteInteligente::PATRULLERO);
    agregarAgente(patrullero2, 150, 2, AgenteInteligente::PATRULLERO);

    Guerrillero *defensor1 = generador.generarGuerrillero(700, 10);
    Guerrillero *defensor2 = generador.generarGuerrillero(ancho - 85, 10);

    defensor1->setDireccion(-1);
    defensor2->setDireccion(-1);

    agregarPersonaje(defensor1);
    agregarPersonaje(defensor2);

    agregarAgente(defensor1, 150, 2, AgenteInteligente::DEFENSOR);
    agregarAgente(defensor2, 150, 2, AgenteInteligente::DEFENSOR);

    Guerrillero *elevado1 = generador.generarGuerrillero(182.5, 12);
    Guerrillero *elevado2 = generador.generarGuerrillero(752.5, 12);

    elevado1->setPos(182.5, sueloEscenario - 210 - elevado1->getAlto());
    elevado2->setPos(752.5, sueloEscenario - 210 - elevado2->getAlto());

    elevado1->setDireccion(-1);
    elevado2->setDireccion(-1);

    agregarPersonaje(elevado1);
    agregarPersonaje(elevado2);

    agregarAgente(elevado1, 150, 2, AgenteInteligente::DEFENSOR);
    agregarAgente(elevado2, 150, 2, AgenteInteligente::DEFENSOR);

    vector<string> nombres = {
        "Jose",
        "Maria",
        "Antonio",
        "Elena"
    };

    vector<int> hijos = {
        3,
        2,
        4,
        1
    };

    vector<string> historias = {
        "Era un campesino dedicado al cultivo de cafe y al sostenimiento de su familia.",
        "Trabajaba en una pequena parcela para alimentar a sus hijos.",
        "Habia dedicado toda su vida al trabajo en el campo.",
        "Era una madre que trabajaba para garantizar la educacion de su hijo."
    };

    for (int i = 0; i < cantidadCampesinos; i++){
        double x = ancho * (i + 1.0) / (cantidadCampesinos + 1);

        Campesino *campesino = generador.generarCampesino(x, 20);

        campesino->setNombre(nombres[i % nombres.size()]);
        campesino->setCantidadHijos(hijos[i % hijos.size()]);
        campesino->setHistoriaPersonal(historias[i % historias.size()]);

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
        if (!proyectiles[i]->estaActiva()){
            continue;
        }

        for (unsigned long long j = 0; j < personajes.size(); j++){
            if (!personajes[j]->estaActiva()){
                continue;
            }

            Militar *militar = dynamic_cast<Militar*>(personajes[j]);
            Guerrillero *guerrillero = dynamic_cast<Guerrillero*>(personajes[j]);
            Campesino *campesino = dynamic_cast<Campesino*>(personajes[j]);

            int origen = proyectiles[i]->getOrigen();

            if (origen == 1 && militar != nullptr){
                continue;
            }

            if (origen == 2 && (guerrillero != nullptr || campesino != nullptr)){

                continue;
            }

            if (fisica.detectarColision(proyectiles[i], personajes[j])){
                personajes[j]->recibirDanio(proyectiles[i]->getDanio());

                proyectiles[i]->desactivar();

                sonidos->reproducirEfecto("danio");

                if (campesino != nullptr && origen == 1 &&
                    !campesino->estaVivo()){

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

void NivelMilitar::crearPlataformas(){

    Entidad *plataformaCentral =generador.generarPlataforma(450, sueloEscenario - 70, 100, 6);
    Entidad *plataformaIntermediaIzquierda =generador.generarPlataforma(310, sueloEscenario - 140, 130, 16);
    Entidad *plataformaIntermediaDerecha =generador.generarPlataforma(560, sueloEscenario - 140, 130, 16);
    Entidad *plataformaSuperiorIzquierda =generador.generarPlataforma(130, sueloEscenario - 210, 170, 16);
    Entidad *plataformaSuperiorDerecha =generador.generarPlataforma(700, sueloEscenario - 210, 170, 16);

    agregarPlataforma(plataformaCentral);
    agregarPlataforma(plataformaIntermediaIzquierda);
    agregarPlataforma(plataformaIntermediaDerecha);
    agregarPlataforma(plataformaSuperiorIzquierda);
    agregarPlataforma(plataformaSuperiorDerecha);

}
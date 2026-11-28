#include "nivel.h"

Nivel::Nivel(Grafica *grafica, Sonidos *sonidos, double ancho, double alto, double suelo)
    : fisica(ancho, alto, suelo, 900), generador(ancho, suelo, 1){
    this->grafica = grafica;
    this->sonidos = sonidos;
    jugador = nullptr;
    tiempoTranscurrido = 0;
    terminado = false;
    victoria = false;
}

Nivel::~Nivel(){
    limpiar();
}

void Nivel::agregarPersonaje(Personaje *personaje){
    if (personaje != nullptr){
        personajes.push_back(personaje);
        grafica->actualizarPersonaje(personaje);
        grafica->agregarEntidad(personaje);
    }
}

void Nivel::agregarAgente(Personaje *personaje, double distancia, double intervalo){
    if (personaje != nullptr){
        AgenteInteligente *agente = new AgenteInteligente(personaje, distancia, intervalo);
        agentes.push_back(agente);
    }
}

void Nivel::agregarProyectil(Generador::Proyectil *proyectil){
    if (proyectil == nullptr){
        return;
    }

    proyectiles.push_back(proyectil);

    grafica->asignarImagen(proyectil, "proyectil");
    grafica->agregarEntidad(proyectil);

    qDebug() << "Proyectil generado:" << proyectil->pos();
    qDebug() << "Imagen:" << proyectil->pixmap().size();
    qDebug() << "Visible:" << proyectil->isVisible();
    qDebug() << "En escena:" << (proyectil->scene() != nullptr);

    sonidos->reproducirEfecto("disparo");
}

void Nivel::actualizarJugador(){
    if (jugador != nullptr && jugador->estaActiva()){
        grafica->procesarMovimiento(jugador, &fisica);
    }
}

void Nivel::actualizarAgentes(double tiempo){
    for (unsigned long long i = 0; i < agentes.size(); i++){
        agentes[i]->actualizar(tiempo, personajes);

        if (agentes[i]->solicitarDisparo()){
            Personaje *personaje = agentes[i]->getPersonaje();
            Militar *militar = dynamic_cast<Militar*>(personaje);
            Guerrillero *guerrillero = dynamic_cast<Guerrillero*>(personaje);

            if (militar != nullptr){
                agregarProyectil(generador.generarProyectil(militar));
            }
            else if (guerrillero != nullptr){
                agregarProyectil(generador.generarProyectil(guerrillero));
            }
        }
    }
}

void Nivel::actualizarDisparos(double tiempo){
    for (unsigned long long i = 0; i < personajes.size(); i++){
        if (personajes[i]->estaActiva()){
            Militar *militar = dynamic_cast<Militar*>(personajes[i]);
            Guerrillero *guerrillero = dynamic_cast<Guerrillero*>(personajes[i]);

            if (militar != nullptr){
                militar->actualizarTiempoDisparo(tiempo);
            }
            else if (guerrillero != nullptr){
                guerrillero->actualizarTiempoDisparo(tiempo);
            }
        }
    }
}

void Nivel::actualizarFisica(double tiempo){
    for (unsigned long long i = 0; i < personajes.size(); i++){
        if (personajes[i]->estaActiva()){
            fisica.aplicarGravedad(personajes[i], tiempo);
            fisica.mover(personajes[i], tiempo);
            fisica.verificarLimites(personajes[i]);
        }
    }

    for (unsigned long long i = 0; i < alimentos.size(); i++){
        if (alimentos[i]->estaActiva()){
            fisica.mover(alimentos[i], tiempo);

            if (fisica.estaEnSuelo(alimentos[i])){
                alimentos[i]->desactivar();
            }
        }
    }

    for (unsigned long long i = 0; i < proyectiles.size(); i++){
        if (proyectiles[i]->estaActiva()){
            fisica.mover(proyectiles[i], tiempo);

            if (fisica.fueraDelEscenario(proyectiles[i])){
                proyectiles[i]->desactivar();
            }
        }
    }
}

void Nivel::actualizarGrafica(){
    for (unsigned long long i = 0; i < personajes.size(); i++){
        if (personajes[i]->estaActiva()){
            grafica->actualizarPersonaje(personajes[i]);
        }
    }

    if (jugador != nullptr){
        grafica->actualizarSalud(
            jugador->getSalud(),
            jugador->getSaludMaxima()
            );
    }

    actualizarObjetivo();
}

void Nivel::eliminarInactivos(){
    for (auto it = agentes.begin(); it != agentes.end();){
        if (!(*it)->getPersonaje()->estaActiva()){
            delete *it;
            it = agentes.erase(it);
        }
        else{
            it++;
        }
    }

    for (auto it = personajes.begin(); it != personajes.end();){
        if (!(*it)->estaActiva() && *it != jugador){
            grafica->retirarEntidad(*it);

            delete *it;
            it = personajes.erase(it);
        }
        else{
            it++;
        }
    }

    for (auto it = alimentos.begin(); it != alimentos.end();){
        if (!(*it)->estaActiva()){
            grafica->retirarEntidad(*it);

            delete *it;
            it = alimentos.erase(it);
        }
        else{
            it++;
        }
    }

    for (auto it = proyectiles.begin(); it != proyectiles.end();){
        if (!(*it)->estaActiva()){
            grafica->retirarEntidad(*it);

            delete *it;
            it = proyectiles.erase(it);
        }
        else{
            it++;
        }
    }
}

void Nivel::actualizar(double tiempo){
    if (terminado || tiempo <= 0){
        return;
    }

    tiempoTranscurrido = tiempoTranscurrido + tiempo;

    actualizarDisparos(tiempo);
    actualizarJugador();
    actualizarAgentes(tiempo);
    procesarEventos(tiempo);
    actualizarFisica(tiempo);
    procesarColisiones();
    verificarResultado();
    actualizarGrafica();
    eliminarInactivos();
}

bool Nivel::estaTerminado(){
    return terminado;
}

bool Nivel::getVictoria(){
    return victoria;
}

double Nivel::getTiempoTranscurrido(){
    return tiempoTranscurrido;
}

void Nivel::limpiar(){
    for (unsigned long long i = 0; i < agentes.size(); i++){
        delete agentes[i];
    }

    agentes.clear();

    for (unsigned long long i = 0; i < personajes.size(); i++){
        grafica->retirarEntidad(personajes[i]);
        delete personajes[i];
    }

    personajes.clear();

    for (unsigned long long i = 0; i < alimentos.size(); i++){
        grafica->retirarEntidad(alimentos[i]);
        delete alimentos[i];
    }

    alimentos.clear();

    for (unsigned long long i = 0; i < proyectiles.size(); i++){
        grafica->retirarEntidad(proyectiles[i]);
        delete proyectiles[i];
    }

    proyectiles.clear();

    jugador = nullptr;
    terminado = true;
    sonidos->detenerMusica();
    sonidos->detenerEfectos();
    grafica->limpiarEscena();
}
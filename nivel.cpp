#include "nivel.h"

Nivel::Nivel(Grafica *grafica, Sonidos *sonidos, double ancho, double alto, double suelo)
    : fisica(ancho, alto, suelo, 900), generador(ancho, suelo, 1){
    this->grafica = grafica;
    this->sonidos = sonidos;
    sueloEscenario = suelo;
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

void Nivel::agregarAgente(Personaje *personaje, double distancia, double intervalo,AgenteInteligente::Comportamiento comportamiento){
    if (personaje != nullptr){
        AgenteInteligente *agente = new AgenteInteligente(personaje, distancia, intervalo, comportamiento);
        agente->setObjetivo(jugador);
        agentes.push_back(agente);
    }
}

void Nivel::agregarProyectil(Generador::Proyectil *proyectil, Personaje *personaje){
    if (proyectil == nullptr){
        return;
    }

    proyectiles.push_back(proyectil);

    if (proyectil->esParabolico()){
        grafica->asignarImagen(proyectil, "mortero");
    }
    else{
        grafica->asignarImagen(proyectil, "proyectil");
    }

    grafica->agregarEntidad(proyectil);

    if (personaje != nullptr){
        tiemposDisparo[personaje] = 0.2;
    }

    sonidos->reproducirEfecto("disparo");
}

void Nivel::agregarPlataforma(Entidad *plataforma){
    if (plataforma != nullptr){
        plataformas.push_back(plataforma);
        grafica->dibujarPlataforma(plataforma);
        grafica->agregarEntidad(plataforma);
    }
}

void Nivel::actualizarJugador(){
    if (jugador != nullptr && jugador->estaActiva()){
        double velocidadAnteriorY = jugador->getVelocidadY();
        grafica->procesarMovimiento(jugador, &fisica, plataformas);
        if (velocidadAnteriorY >= 0 &&jugador->getVelocidadY() < 0){
            sonidos->reproducirEfecto("salto");
        }
    }
}
void Nivel::actualizarAgentes(double tiempo){
    for (unsigned long long i = 0; i < agentes.size(); i++){
        agentes[i]->actualizar(tiempo, personajes);

        if (agentes[i]->solicitarDisparo()){
            if (dynamic_cast<Militar*>(jugador) != nullptr &&tiempoTranscurrido < 5){
                continue;
            }

            Personaje *personaje = agentes[i]->getPersonaje();

            Militar *militar = dynamic_cast<Militar*>(personaje);
            Guerrillero *guerrillero = dynamic_cast<Guerrillero*>(personaje);

            if (militar != nullptr){
                agregarProyectil(generador.generarProyectil(militar), militar);
            }
            else if (guerrillero != nullptr){
                if (dynamic_cast<Militar*>(jugador) != nullptr){
                    if (jugador->estaActiva() &&guerrillero->puedeDisparar()){

                        if (jugador->x() < guerrillero->x()){
                            guerrillero->setDireccion(-1);
                        }
                        else{
                            guerrillero->setDireccion(1);
                        }

                        agregarProyectil(generador.generarProyectil(guerrillero, jugador),guerrillero);
                    }
                }
                else{
                    agregarProyectil(generador.generarProyectil(guerrillero),guerrillero);
                }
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

    for (auto it = tiemposDisparo.begin(); it != tiemposDisparo.end();){
        it->second = it->second - tiempo;

        if (it->second <= 0){
            it = tiemposDisparo.erase(it);
        }
        else{
            it++;
        }
    }
}

void Nivel::actualizarFisica(double tiempo){
    for (unsigned long long i = 0; i < personajes.size(); i++){
        if (personajes[i]->estaActiva()){
            double posicionAnteriorY = personajes[i]->y();

            fisica.aplicarGravedad(personajes[i], tiempo);
            fisica.mover(personajes[i], tiempo);

            fisica.resolverPlataformas(
                personajes[i],
                posicionAnteriorY,
                plataformas
                );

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
            if (proyectiles[i]->esParabolico()){
                fisica.aplicarGravedad(proyectiles[i], tiempo);
            }

            fisica.mover(proyectiles[i], tiempo);

            if (proyectiles[i]->esParabolico() &&
                fisica.colisionConPlataformas(proyectiles[i], plataformas)){

                proyectiles[i]->desactivar();
            }
            else if (fisica.fueraDelEscenario(proyectiles[i])){
                proyectiles[i]->desactivar();
            }
            else if (proyectiles[i]->esParabolico() &&
                     proyectiles[i]->y() + proyectiles[i]->getAlto() >= sueloEscenario){

                proyectiles[i]->desactivar();
            }
        }
    }
}

void Nivel::actualizarGrafica(){
    for (unsigned long long i = 0; i < personajes.size(); i++){
        if (personajes[i]->estaActiva()){
            bool disparando = tiemposDisparo.count(personajes[i]) > 0;
            grafica->actualizarPersonaje(personajes[i], disparando);
        }
    }

    for (unsigned long long i = 0; i < proyectiles.size(); i++){
        if (proyectiles[i]->estaActiva() &&
            proyectiles[i]->esParabolico()){
            grafica->actualizarMortero(proyectiles[i]);
        }
    }

    if (jugador != nullptr){
        grafica->actualizarSalud(jugador->getSalud(),jugador->getSaludMaxima());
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
            tiemposDisparo.erase(*it);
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

    for (auto it = plataformas.begin(); it != plataformas.end();){
        if (!(*it)->estaActiva()){
            grafica->retirarEntidad(*it);

            delete *it;
            it = plataformas.erase(it);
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

    tiemposDisparo.clear();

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

    for (unsigned long long i = 0; i < plataformas.size(); i++){
        grafica->retirarEntidad(plataformas[i]);

        delete plataformas[i];
    }

    plataformas.clear();

    jugador = nullptr;
    terminado = true;

    sonidos->detenerMusica();
    sonidos->detenerEfectos();

    grafica->limpiarEscena();
}
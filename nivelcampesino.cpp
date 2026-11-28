#include "nivelcampesino.h"


NivelCampesino::NivelCampesino(Grafica *grafica, Sonidos *sonidos,double ancho, double alto, double suelo)
    : Nivel(grafica, sonidos, ancho, alto, suelo){

    metaAlimentos = 20;
    intervaloAlimentos = 1.5;
    tiempoAlimentos = 0;
    intervaloMorteros = 6;
    tiempoMorteros = 0;
    mula = nullptr;
}
void NivelCampesino::iniciar(){
    grafica->establecerFondo(":/imagenes/fondo_campesino.png");
    double ancho = grafica->getEscena()->width();
    Campesino *campesino = generador.generarCampesino(ancho / 2 - 27.5);
    jugador = campesino;
    agregarPersonaje(campesino);
    Militar *militar = generador.generarMilitar(20, 1);
    militar->setDireccion(1);

    agregarPersonaje(militar);
    agregarAgente(militar, 150, 2, AgenteInteligente::FIJO);

    Guerrillero *guerrillero = generador.generarGuerrillero(ancho - 85, 1);
    guerrillero->setDireccion(-1);

    agregarPersonaje(guerrillero);
    agregarAgente(guerrillero, 150, 2, AgenteInteligente::FIJO);

    Guerrillero *ladron = generador.generarGuerrillero(150);

    ladron->setLadron(true);
    ladron->setDireccion(1);

    agregarPersonaje(ladron);
    agregarAgente(ladron, 150, 2, AgenteInteligente::LADRON);

    crearPlataformas();

    crearMula();

    generarAlimento();

    actualizarGrafica();

    sonidos->reproducirMusica("qrc:/sonidos/ambiente_campesino.mp3");
}

void NivelCampesino::crearPlataformas(){
    Entidad *plataformaIzquierda =generador.generarPlataforma(200, sueloEscenario - 150, 180, 22);
    Entidad *plataformaCentral =generador.generarPlataforma(400, sueloEscenario - 80, 200, 12);
    Entidad *plataformaDerecha =generador.generarPlataforma(620, sueloEscenario - 150, 180, 22);

    agregarPlataforma(plataformaIzquierda);
    agregarPlataforma(plataformaCentral);
    agregarPlataforma(plataformaDerecha);
}

void NivelCampesino::generarAlimento(){
    Generador::Alimento *alimento = generador.generarAlimento();

    if (alimento != nullptr){
        alimentos.push_back(alimento);

        grafica->asignarImagen(alimento, "alimento");
        grafica->agregarEntidad(alimento);
    }
}

void NivelCampesino::crearMula(){
    mula = new Entidad(140, 110);

    mula->setPos(350, sueloEscenario - mula->getAlto());

    mula->setVelocidadX(40);
    mula->setVelocidadY(0);

    grafica->asignarImagen(mula, "mula");
    grafica->agregarEntidad(mula);

    mula->setZValue(-1);
}




void NivelCampesino::actualizarMula(double tiempo){
    if (mula == nullptr){
        return;
    }

    fisica.mover(mula, tiempo);

    double ancho = grafica->getEscena()->width();

    if (mula->x() <= 100){
        mula->setX(100);
        mula->setVelocidadX(40);
    }
    else if (mula->x() + mula->getAncho() >= ancho - 100){
        mula->setX(ancho - 100 - mula->getAncho());
        mula->setVelocidadX(-40);
    }
    QTransform transformacion;
    if (mula->getVelocidadX() < 0){
        transformacion.translate(mula->getAncho(), 0);
        transformacion.scale(-1, 1);
    }
    mula->setTransform(transformacion);
}



void NivelCampesino::generarMortero(){
    double ancho = grafica->getEscena()->width();

    static random_device dispositivo;
    static mt19937 motor(dispositivo());
    uniform_int_distribution<int> distribucion(0, 1);
    int lado = distribucion(motor);

    double x;
    double y = sueloEscenario - 120;
    int direccion;

    if (lado == 0){
        x = 85;
        direccion = 1;
    }
    else{
        x = ancho - 125;
        direccion = -1;
    }

    Generador::Proyectil *mortero =generador.generarMortero(x, y, direccion);
    agregarProyectil(mortero);
}

void NivelCampesino::procesarEventos(double tiempo){
    tiempoAlimentos = tiempoAlimentos + tiempo;
    tiempoMorteros = tiempoMorteros + tiempo;

    actualizarMula(tiempo);

    if (tiempoAlimentos >= intervaloAlimentos){
        generarAlimento();
        tiempoAlimentos = tiempoAlimentos - intervaloAlimentos;
    }
    if (tiempoMorteros >= intervaloMorteros){
        generarMortero();
        tiempoMorteros = tiempoMorteros - intervaloMorteros;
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
        Guerrillero *guerrillero =dynamic_cast<Guerrillero*>(personajes[i]);

        if (guerrillero != nullptr &&guerrillero->estaActiva() && guerrillero->esLadron()){

            if (fisica.estaEnSuelo(campesino) && fisica.detectarColision(guerrillero, campesino)){

                int alimentosAnteriores = campesino->getAlimentos();

                guerrillero->robarAlimentos(campesino);

                if (campesino->getAlimentos() < alimentosAnteriores){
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
    else if (campesino->getAlimentos() >= metaAlimentos &&mula != nullptr && fisica.detectarColision(campesino, mula)){

        terminado = true;
        victoria = true;

        sonidos->detenerMusica();
        sonidos->reproducirEfecto("victoria");
    }
}

void NivelCampesino::actualizarObjetivo(){
    if (getAlimentosRecolectados() >= metaAlimentos){
        grafica->actualizarObjetivo(
            QString("Alimentos: %1/%2 - Busca la mula")
                .arg(getAlimentosRecolectados())
                .arg(metaAlimentos)
            );
    }
    else{
        grafica->actualizarObjetivo(
            QString("Alimentos: %1/%2")
                .arg(getAlimentosRecolectados())
                .arg(metaAlimentos)
            );
    }
}

int NivelCampesino::getAlimentosRecolectados(){
    Campesino *campesino = dynamic_cast<Campesino*>(jugador);

    if (campesino != nullptr){
        return campesino->getAlimentos();
    }

    return 0;
}
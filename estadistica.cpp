#include "estadistica.h"

Estadistica::Estadistica(){
    reiniciar();
}

void Estadistica::registrarCampesino(bool victoria, int alimentos, double tiempo){
    victoriaCampesino = victoria;
    alimentosRecolectados = alimentos;
    tiempoCampesino = tiempo;
    registroCampesino = true;
}

void Estadistica::registrarMilitar(bool victoria, int derrotados, int victimas, double tiempo){
    victoriaMilitar = victoria;
    guerrillerosDerrotados = derrotados;
    victimasCiviles = victimas;
    tiempoMilitar = tiempo;
    registroMilitar = true;
}

int Estadistica::getAlimentosRecolectados(){
    return alimentosRecolectados;
}

int Estadistica::getGuerrillerosDerrotados(){
    return guerrillerosDerrotados;
}

int Estadistica::getVictimasCiviles(){
    return victimasCiviles;
}

double Estadistica::getTiempoCampesino(){
    return tiempoCampesino;
}

double Estadistica::getTiempoMilitar(){
    return tiempoMilitar;
}

double Estadistica::getTiempoTotal(){
    return tiempoCampesino + tiempoMilitar;
}

bool Estadistica::getVictoriaCampesino(){
    return victoriaCampesino;
}

bool Estadistica::getVictoriaMilitar(){
    return victoriaMilitar;
}

string Estadistica::resumenCampesino(){
    if (!registroCampesino){
        return "Nivel campesino sin jugar.";
    }

    string texto = "RESULTADOS DEL NIVEL CAMPESINO\n\n";

    if (victoriaCampesino){
        texto = texto + "Resultado: Victoria\n";
    }
    else{
        texto = texto + "Resultado: Derrota\n";
    }

    texto = texto + "Alimentos conservados: " +
            to_string(alimentosRecolectados) + "\n";

    texto = texto + "Tiempo de partida: " +
            to_string(int(tiempoCampesino)) + " segundos\n";

    return texto;
}

string Estadistica::resumenMilitar(){
    if (!registroMilitar){
        return "Nivel militar sin jugar.";
    }

    string texto = "RESULTADOS DEL NIVEL MILITAR\n\n";

    if (victoriaMilitar){
        texto = texto + "Resultado: Victoria\n";
    }
    else{
        texto = texto + "Resultado: Derrota\n";
    }

    texto = texto + "Guerrilleros derrotados: " +
            to_string(guerrillerosDerrotados) + "\n";

    texto = texto + "Victimas civiles atribuidas al jugador: " +
            to_string(victimasCiviles) + "\n";

    texto = texto + "Tiempo de partida: " +
            to_string(int(tiempoMilitar)) + " segundos\n";

    return texto;
}

void Estadistica::reiniciar(){
    alimentosRecolectados = 0;
    guerrillerosDerrotados = 0;
    victimasCiviles = 0;

    tiempoCampesino = 0;
    tiempoMilitar = 0;

    victoriaCampesino = false;
    victoriaMilitar = false;

    registroCampesino = false;
    registroMilitar = false;
}
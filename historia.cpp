#include "historia.h"

Historia::Historia(){
    introduccion =
        "El conflicto armado colombiano ha afectado profundamente "
        "la vida de numerosas comunidades rurales.\n\n"
        "En medio de la violencia, muchas familias han tenido que "
        "enfrentar el miedo, la perdida de sus seres queridos y las "
        "dificultades para satisfacer sus necesidades basicas.\n\n"
        "En este videojuego experimentaras dos perspectivas diferentes "
        "de un mismo escenario ficticio. Tus decisiones permitiran "
        "reflexionar sobre las consecuencias humanas de la violencia.";

    contextoCampesino =
        "Eres un campesino que intenta conseguir alimentos para "
        "sostener a su familia.\n\n"
        "En medio de los enfrentamientos entre grupos armados, "
        "realizar una actividad cotidiana se convierte en una lucha "
        "por sobrevivir.\n\n"
        "Recolecta los alimentos necesarios, evita los peligros "
        "y protege tu vida.";

    contextoMilitar =
        "Eres un militar que debe cumplir una mision en una zona "
        "rural afectada por el conflicto.\n\n"
        "Sin embargo, en el escenario tambien se encuentran "
        "campesinos que intentan continuar con sus vidas.\n\n"
        "Cumplir tu objetivo no es tu unica responsabilidad. "
        "Tus acciones pueden tener consecuencias irreversibles "
        "sobre la poblacion civil.";

    reflexionFinal =
        "Detras de cada victima existe una historia, una familia "
        "y un proyecto de vida.\n\n"
        "Las consecuencias de la violencia no terminan cuando "
        "finalizan los enfrentamientos.\n\n"
        "Comprender las diferentes perspectivas del conflicto "
        "permite reconocer la importancia de proteger la vida, "
        "respetar a la poblacion civil y construir caminos "
        "hacia la paz.";
}

string Historia::getIntroduccion(){
    return introduccion;
}

string Historia::getContextoCampesino(){
    return contextoCampesino;
}

string Historia::getContextoMilitar(){
    return contextoMilitar;
}

string Historia::getReflexionFinal(){
    return reflexionFinal;
}

string Historia::resultadoCampesino(bool victoria, int alimentos){
    string texto;

    if (victoria){
        texto = "Has conseguido sobrevivir.\n\n";

        texto = texto + "Lograste conseguir " + to_string(alimentos) + " alimentos para tu familia.\n\n";

        texto = texto + "Sin embargo, las dificultades de las " "comunidades rurales no desaparecen al terminar " "una jornada." "Mañana será un nuevo día. ";
    }
    else{
        texto = "No lograste sobrevivir.\n\n";

        texto = texto + "Conseguiste " + to_string(alimentos) + " alimentos antes de perder la vida.\n\n";

        texto = texto + "Tu familia debera afrontar las consecuencias " "de tu ausencia.";
    }

    return texto;
}

string Historia::resultadoMilitar(bool victoria, int victimas){
    string texto;

    if (victoria){
        texto = "Has cumplido el objetivo de la mision.\n\n";
    }
    else{
        texto = "No lograste completar la mision.\n\n";
    }

    if (victimas == 0){
        texto = texto + "No se registraron fallecimientos civiles "    "atribuidos directamente a tus acciones.\n\n";

        texto = texto + "La proteccion de la poblacion civil sigue "  "siendo una responsabilidad fundamental.";
    }
    else{
        texto = texto + "Victimas civiles atribuidas a tus acciones: " + to_string(victimas) + ".\n\n";

        texto = texto + "Cada vida perdida representa una historia "  "interrumpida y una familia afectada.\n\n";

        texto = texto + "El resultado de una mision no elimina " "las consecuencias humanas de tus decisiones.";
    }

    return texto;
}

string Historia::presentarVictimas(const vector<string> &historias){
    string texto;

    if (historias.empty()){
        return "No se registraron victimas civiles mortales " "atribuidas directamente a tus acciones.";
    }

    texto = "LAS HISTORIAS DETRAS DE LAS CIFRAS\n\n";

    for (unsigned long long i = 0; i < historias.size(); i++){
        texto = texto + historias[i] + "\n\n";
    }

    texto = texto + "Estas historias representan personajes " "ficticios del videojuego.\n\n";

    texto = texto + "Cada vida perdida representa mucho mas " "que una cifra.";

    return texto;
}

#ifndef HISTORIA_H
#define HISTORIA_H

#include <string>
#include <vector>

using namespace std;

class Historia{
private:
    string introduccion;
    string contextoCampesino;
    string contextoMilitar;
    string reflexionFinal;

public:
    Historia();

    string getIntroduccion();
    string getContextoCampesino();
    string getContextoMilitar();
    string getReflexionFinal();
    string resultadoCampesino(bool victoria, int alimentos); // Construccion de mensajes segun los resultados de la partida
    string resultadoMilitar(bool victoria, int victimas);

    string presentarVictimas(const vector<string> &historias); // Referencia constante para evitar copiar el contenedor
};


#endif // HISTORIA_H

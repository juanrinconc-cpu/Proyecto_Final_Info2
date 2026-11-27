#ifndef JUEGO_H
#define JUEGO_H

#include <QObject>
#include <QTimer>
#include <QPushButton>
#include <QGraphicsProxyWidget>
#include <QMessageBox>
#include <QApplication>
#include <QGraphicsTextItem>
#include <QFont>
#include "graficas.h"
#include "sonidos.h"
#include "nivel.h"
#include "nivelcampesino.h"
#include "nivelmilitar.h"
#include "historia.h"
#include "estadistica.h"

using namespace std;


class Juego : public QObject{ // Herencia de QObject para utilizar las conexiones de Qt
    Q_OBJECT

private:
    Grafica *grafica;
    Sonidos *sonidos;

    Nivel *nivelActual; // Polimorfismo para administrar ambos niveles

    QTimer *temporizador; // Unico temporizador general del videojuego

    Historia historia;    // Composicion de los componentes narrativos y estadisticos
    Estadistica estadistica;

    int ancho;
    int alto;
    double suelo;
    int intervalo;

    void cargarRecursos();
    void mostrarMenu();
    void mostrarIntroduccion();
    void mostrarInstrucciones();

    void iniciarCampesino();
    void iniciarMilitar();

    void actualizar();
    void finalizarNivel();

    void mostrarEstadisticas();
    void mostrarMensaje(QString titulo, QString texto);

    void eliminarNivel();
    void nuevaPartida();

public:
    Juego();
    ~Juego() override;

    void iniciar();
};



#endif // JUEGO_H

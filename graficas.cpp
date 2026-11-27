#include "graficas.h"

#include <QTransform>
#include <QBrush>
#include <QFont>

Grafica::Grafica(int ancho, int alto) : Control(){
    anchoEscenario = ancho;
    altoEscenario = alto;

    // Creacion de la escena
    escena = new QGraphicsScene(this);
    escena->setSceneRect(0, 0, anchoEscenario, altoEscenario);

    setScene(escena);

    // Configuracion de la ventana
    setFixedSize(anchoEscenario, altoEscenario);
    setFrameShape(QFrame::NoFrame);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // Informacion de la partida
    textoSalud = new QGraphicsTextItem();
    textoObjetivo = new QGraphicsTextItem();

    textoSalud->setDefaultTextColor(Qt::white);
    textoObjetivo->setDefaultTextColor(Qt::white);

    textoSalud->setFont(QFont("Arial", 14));
    textoObjetivo->setFont(QFont("Arial", 14));

    textoSalud->setPos(10, 10);
    textoObjetivo->setPos(anchoEscenario / 2, 10);

    textoSalud->setZValue(10);
    textoObjetivo->setZValue(10);

    escena->addItem(textoSalud);
    escena->addItem(textoObjetivo);
}

QGraphicsScene *Grafica::getEscena(){
    return escena;
}

void Grafica::cargarImagen(std::string nombre, QString ruta){
    QPixmap imagen(ruta);

    if (!imagen.isNull()){
        imagenes[nombre] = imagen;
    }
}

void Grafica::establecerFondo(QString ruta){
    QPixmap fondo(ruta);

    if (!fondo.isNull()){
        fondo = fondo.scaled(anchoEscenario, altoEscenario);

        escena->setBackgroundBrush(QBrush(fondo));
    }
}

void Grafica::agregarEntidad(Entidad *entidad){
    if (entidad != nullptr && entidad->scene() == nullptr){
        escena->addItem(entidad);
    }
}

void Grafica::retirarEntidad(Entidad *entidad){
    if (entidad != nullptr && entidad->scene() == escena){
        escena->removeItem(entidad);
    }
}

void Grafica::asignarImagen(Entidad *entidad, std::string nombre){
    if (entidad != nullptr && imagenes.count(nombre) > 0){
        QPixmap imagen = imagenes[nombre];
        imagen = imagen.scaled(entidad->getAncho(),entidad->getAlto());
        entidad->setPixmap(imagen);
    }
}

void Grafica::actualizarPersonaje(Personaje *personaje)
{
    if (personaje == nullptr || !personaje->estaActiva()){
        return;
    }

    string nombre;

    // Identificacion del tipo de personaje
    if (dynamic_cast<Campesino*>(personaje)){
        nombre = "campesino";
    }
    else if (dynamic_cast<Militar*>(personaje)){
        nombre = "militar";
    }
    else if (dynamic_cast<Guerrillero*>(personaje)){
        nombre = "guerrillero";
    }
    else{
        return;
    }

    // Seleccion de la imagen segun la postura
    if (personaje->estaAgachado()){
        nombre = nombre + "_agachado";
    }

    if (imagenes.count(nombre) > 0){
        QPixmap imagen = imagenes[nombre];

        imagen = imagen.scaled(personaje->getAncho(),personaje->getAlto());

        // Reflejo horizontal segun la direccion
        QTransform transformacion;
        transformacion.scale(personaje->getDireccion(), 1);

        imagen = imagen.transformed(transformacion);

        personaje->setPixmap(imagen);
    }
}

void Grafica::actualizarSalud(int salud, int saludMaxima){
    textoSalud->setPlainText(
        QString("Salud: %1/%2").arg(salud).arg(saludMaxima)
        );
}

void Grafica::actualizarObjetivo(QString texto){
    textoObjetivo->setPlainText(texto);
}

void Grafica::limpiarEscena(){
    escena->clear();
    textoSalud = new QGraphicsTextItem();
    textoObjetivo = new QGraphicsTextItem();
    textoSalud->setDefaultTextColor(Qt::white);
    textoObjetivo->setDefaultTextColor(Qt::white);
    textoSalud->setFont(QFont("Arial", 14));
    textoObjetivo->setFont(QFont("Arial", 14));
    textoSalud->setPos(10, 10);
    textoObjetivo->setPos(anchoEscenario / 2, 10);
    textoSalud->setZValue(10);
    textoObjetivo->setZValue(10);
    escena->addItem(textoSalud);
    escena->addItem(textoObjetivo);
    escena->setBackgroundBrush(QBrush());
    limpiarTeclas();
}
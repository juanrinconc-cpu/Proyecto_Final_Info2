#include "graficas.h"


Grafica::Grafica(int ancho, int alto) : Control(){
    anchoEscenario = ancho;
    altoEscenario = alto;

    escena = new QGraphicsScene(this);
    escena->setSceneRect(0, 0, anchoEscenario, altoEscenario);

    setScene(escena);

    setFixedSize(anchoEscenario, altoEscenario);
    setFrameShape(QFrame::NoFrame);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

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

QGraphicsScene* Grafica::getEscena(){
    return escena;
}

void Grafica::cargarImagen(string nombre, QString ruta){
    QPixmap imagen(ruta);

    if (!imagen.isNull()){
        imagenes[nombre] = imagen;
    }
    else{
        qDebug() << "Error al cargar imagen:" << ruta;
    }
}

void Grafica::establecerFondo(QString ruta){
    QPixmap fondo(ruta);

    if (!fondo.isNull()){
        fondo = fondo.scaled(
            anchoEscenario,
            altoEscenario,
            Qt::IgnoreAspectRatio,
            Qt::SmoothTransformation
            );

        escena->setBackgroundBrush(QBrush(fondo));
    }
    else{
        qDebug() << "Error al cargar fondo:" << ruta;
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

void Grafica::asignarImagen(Entidad *entidad, string nombre){
    if (entidad == nullptr){
        return;
    }

    if (imagenes.count(nombre) == 0){
        qDebug() << "Imagen no encontrada:"
                 << QString::fromStdString(nombre);
        return;
    }

    QPixmap sprite = imagenes[nombre];

    double anchoVisual = entidad->getAncho();
    double altoVisual = entidad->getAlto();

    if (nombre == "alimento"){
        anchoVisual = 50;
        altoVisual = 50;
    }
    else if (nombre == "proyectil"){
        QImage imagen = sprite.toImage();

        int izquierda = imagen.width();
        int derecha = -1;
        int arriba = imagen.height();
        int abajo = -1;

        for (int y = 0; y < imagen.height(); y++){
            for (int x = 0; x < imagen.width(); x++){
                if (qAlpha(imagen.pixel(x, y)) > 20){
                    if (x < izquierda){
                        izquierda = x;
                    }
                    if (x > derecha){
                        derecha = x;
                    }
                    if (y < arriba){
                        arriba = y;
                    }
                    if (y > abajo){
                        abajo = y;
                    }
                }
            }
        }

        if (derecha >= izquierda && abajo >= arriba){
            sprite = sprite.copy(
                izquierda,
                arriba,
                derecha - izquierda + 1,
                abajo - arriba + 1
                );
        }

        anchoVisual = 40;
        altoVisual = 16;
    }

    sprite = sprite.scaled(
        anchoVisual,
        altoVisual,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        );

    if (nombre == "proyectil" && entidad->getVelocidadX() < 0){
        QTransform transformacion;
        transformacion.scale(-1, 1);

        sprite = sprite.transformed(transformacion);
    }

    entidad->setPixmap(sprite);

    double desplazamientoX = (entidad->getAncho() - sprite.width()) / 2;
    double desplazamientoY = (entidad->getAlto() - sprite.height()) / 2;

    entidad->setOffset(desplazamientoX, desplazamientoY);

    if (nombre == "alimento" || nombre == "proyectil"){
        entidad->setZValue(2);
    }
}

void Grafica::actualizarPersonaje(Personaje *personaje){
    if (personaje == nullptr || !personaje->estaActiva()){
        return;
    }

    string nombre;

    if (dynamic_cast<Campesino*>(personaje) != nullptr){
        nombre = "campesino";
    }
    else if (dynamic_cast<Militar*>(personaje) != nullptr){
        nombre = "militar";
    }
    else if (dynamic_cast<Guerrillero*>(personaje) != nullptr){
        nombre = "guerrillero";
    }
    else{
        return;
    }

    string imagen = nombre;

    if (personaje->estaAgachado()){
        imagen = nombre + "_agachado";
    }
    else if (personaje->getVelocidadY() != 0){
        imagen = nombre + "_saltando";
    }
    else if (personaje->getVelocidadX() != 0){
        imagen = nombre + "_caminando";
    }

    if (imagenes.count(imagen) == 0){
        imagen = nombre;
    }

    if (imagenes.count(imagen) == 0){
        return;
    }

    QPixmap sprite = imagenes[imagen];

    double alturaVisual = personaje->getAlturaNormal();

    if (personaje->estaAgachado()){
        alturaVisual *= 0.65;
    }

    sprite = sprite.scaledToHeight(
        alturaVisual,
        Qt::SmoothTransformation
        );

    if (personaje->getDireccion() == -1){
        QTransform transformacion;
        transformacion.scale(-1, 1);

        sprite = sprite.transformed(transformacion);
    }

    personaje->setPixmap(sprite);

    double desplazamientoX = (personaje->getAncho() - sprite.width()) / 2;
    double desplazamientoY = personaje->getAlto() - sprite.height();

    personaje->setOffset(desplazamientoX, desplazamientoY);
    personaje->setZValue(1);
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
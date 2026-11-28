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
    QPixmap sprite(ruta);

    if (sprite.isNull()){
        qDebug() << "Error al cargar imagen:" << ruta;
        return;
    }

    if (nombre == "proyectil" || nombre == "mortero"){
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
    }

    imagenes[nombre] = sprite;
}

void Grafica::establecerFondo(QString ruta){
    QPixmap fondo(ruta);

    if (!fondo.isNull()){
        fondo = fondo.scaled(anchoEscenario, altoEscenario,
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
        qDebug() << "Imagen no encontrada:" << QString::fromStdString(nombre);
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
        anchoVisual = 40;
        altoVisual = 16;
    }
    else if (nombre == "mortero"){
        anchoVisual = 60;
        altoVisual = 24;
    }

    sprite = sprite.scaled(anchoVisual,altoVisual,Qt::KeepAspectRatio,Qt::SmoothTransformation);

    if (nombre == "proyectil" && entidad->getVelocidadX() < 0 && entidad->getVelocidadY() == 0){

        QTransform transformacion;
        transformacion.scale(-1, 1);

        sprite = sprite.transformed(transformacion);
    }

    entidad->setPixmap(sprite);

    double desplazamientoX =(entidad->getAncho() - sprite.width()) / 2;

    double desplazamientoY =(entidad->getAlto() - sprite.height()) / 2;

    entidad->setOffset(desplazamientoX, desplazamientoY);

    if (nombre == "alimento" ||nombre == "proyectil" || nombre == "mortero"){

        entidad->setZValue(2);
    }

    if (nombre == "mortero" ||(nombre == "proyectil" && entidad->getVelocidadY() != 0)){

        entidad->setTransformOriginPoint(entidad->getAncho() / 2, entidad->getAlto() / 2);
        actualizarMortero(entidad);
    }
}

void Grafica::actualizarPersonaje(Personaje *personaje,  bool disparando){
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
        Guerrillero *guerrillero =dynamic_cast<Guerrillero*>(personaje);

        if (guerrillero->esLadron()){
            nombre = "ladron";
        }
        else{
            nombre = "guerrillero";
        }
    }
    else{
        return;
    }

    string imagen = nombre;

    if (nombre != "ladron"){
        if (personaje->estaAgachado()){
            if (nombre == "campesino" || nombre == "militar"){
                imagen = nombre + "_acostado";
            }
            else{
                imagen = nombre + "_agachado";
            }
        }
        else if (disparando &&(nombre == "militar" ||nombre == "guerrillero")){

            imagen = nombre + "_disparando";
        }
        else if (personaje->getVelocidadY() != 0){
            imagen = nombre + "_saltando";
        }
        else if (personaje->getVelocidadX() != 0){
            imagen = nombre + "_caminando";
        }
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
        alturaVisual = 90;
    }
    sprite = sprite.scaledToHeight(alturaVisual,Qt::SmoothTransformation);

    if (personaje->getDireccion() == -1){
        QTransform transformacion;
        transformacion.scale(-1, 1);

        sprite = sprite.transformed(transformacion);
    }

    personaje->setPixmap(sprite);

    double desplazamientoX =(personaje->getAncho() - sprite.width()) / 2;

    double desplazamientoY =personaje->getAlto() - sprite.height();

    personaje->setOffset(desplazamientoX, desplazamientoY);

    personaje->setZValue(1);
}

void Grafica::dibujarPlataforma(Entidad *plataforma){
    if (plataforma == nullptr){
        return;
    }

    int ancho = plataforma->getAncho();
    int alto = plataforma->getAlto();

    if (ancho <= 0 || alto <= 0){
        return;
    }

    QPixmap imagen(ancho, alto);

    imagen.fill(QColor(145, 105, 65));

    QPainter pintor(&imagen);

    pintor.setPen(QPen(QColor(80, 55, 35), 2));

    pintor.drawRect(1, 1, ancho - 2, alto - 2);

    pintor.setPen(QPen(QColor(195, 155, 105), 2));

    pintor.drawLine(2, 3, ancho - 3, 3);

    pintor.setPen(QPen(QColor(105, 75, 45), 1));

    for (int y = 7; y < alto - 2; y += 5){
        pintor.drawLine(4, y, ancho - 5, y);
    }

    pintor.setPen(Qt::NoPen);
    pintor.setBrush(QColor(65, 60, 50));

    pintor.drawEllipse(6, alto / 2 - 2, 4, 4);
    pintor.drawEllipse(ancho - 10, alto / 2 - 2, 4, 4);

    pintor.end();

    plataforma->setPixmap(imagen);
    plataforma->setOffset(0, 0);
    plataforma->setZValue(0);
}

void Grafica::actualizarMortero(Entidad *mortero){
    if (mortero == nullptr || !mortero->estaActiva()){
        return;
    }

    double velocidadX = mortero->getVelocidadX();
    double velocidadY = mortero->getVelocidadY();

    if (velocidadX == 0 && velocidadY == 0){
        return;
    }

    double angulo = atan2(velocidadY, velocidadX);

    angulo = angulo * 180 / 3.141592653589793;

    mortero->setRotation(angulo);
}

void Grafica::actualizarSalud(int salud, int saludMaxima){
    textoSalud->setPlainText(QString("Salud: %1/%2").arg(salud).arg(saludMaxima));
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
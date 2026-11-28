#include "juego.h"

Juego::Juego(){
    ancho = 1000;
    alto = 600;
    suelo = 540;
    intervalo = 16;

    grafica = new Grafica(ancho, alto);
    sonidos = new Sonidos();

    nivelActual = nullptr;

    temporizador = new QTimer(this);

    connect(temporizador, &QTimer::timeout, this, &Juego::actualizar);

    grafica->setWindowTitle("Memorias del conflicto");
}

Juego::~Juego(){
    temporizador->stop();

    eliminarNivel();

    delete grafica;
    delete sonidos;
}

void Juego::iniciar(){
    cargarRecursos();

    grafica->show();

    mostrarIntroduccion();
    mostrarMenu();
}
void Juego::cargarRecursos(){
    grafica->cargarImagen("campesino", ":/imagenes/campesino.png");
    grafica->cargarImagen("campesino_agachado", ":/imagenes/campesino_agachado.png");
    grafica->cargarImagen("campesino_caminando", ":/imagenes/campesino_caminando.png");
    grafica->cargarImagen("campesino_saltando", ":/imagenes/campesino_saltando.png");
    grafica->cargarImagen("campesino_acostado", ":/imagenes/campesino_acostado.png");


    grafica->cargarImagen("militar", ":/imagenes/militar.png");
    grafica->cargarImagen("militar_agachado", ":/imagenes/militar_agachado.png");
    grafica->cargarImagen("militar_caminando", ":/imagenes/militar_caminando.png");
    grafica->cargarImagen("militar_saltando", ":/imagenes/militar_saltando.png");
    grafica->cargarImagen("militar_disparando", ":/imagenes/militar_disparando.png");
    grafica->cargarImagen("militar_acostado", ":/imagenes/militar_acostado.png");



    grafica->cargarImagen("guerrillero", ":/imagenes/guerrillero.png");
    grafica->cargarImagen("guerrillero_agachado", ":/imagenes/guerrillero_agachado.png");
    grafica->cargarImagen("guerrillero_caminando", ":/imagenes/guerrillero_caminando.png");
    grafica->cargarImagen("guerrillero_saltando", ":/imagenes/guerrillero_saltando.png");
    grafica->cargarImagen("guerrillero_disparando", ":/imagenes/guerrillero_disparando.png");

    grafica->cargarImagen("alimento", ":/imagenes/alimento.png");
    grafica->cargarImagen("proyectil", ":/imagenes/proyectil.png");
    grafica->cargarImagen("mula", ":/imagenes/mula.png");
    grafica ->cargarImagen("mortero", ":/imagenes/mortero.png");
    grafica ->cargarImagen("ladron", ":/imagenes/ladron.png");

    sonidos->cargarEfecto("salto", "qrc:/sonidos/salto.wav");
    sonidos->cargarEfecto("disparo", "qrc:/sonidos/disparo.wav");
    sonidos->cargarEfecto("recoleccion", "qrc:/sonidos/recoleccion.wav");
    sonidos->cargarEfecto("danio", "qrc:/sonidos/danio.wav");
    sonidos->cargarEfecto("robo", "qrc:/sonidos/robo.wav");
    sonidos->cargarEfecto("victoria", "qrc:/sonidos/victoria.wav");
    sonidos->cargarEfecto("derrota", "qrc:/sonidos/derrota.wav");
}

void Juego::mostrarMenu(){
    eliminarNivel();

    grafica->limpiarEscena();

    QGraphicsScene *escena = grafica->getEscena();

    QList<QGraphicsItem*> elementos = escena->items();

    for (auto elemento : elementos){
        elemento->hide();
    }

    grafica->establecerFondo(":/imagenes/menu.png");

    QGraphicsTextItem *titulo = escena->addText("MEMORIAS DEL CONFLICTO");

    titulo->setFont(QFont("Georgia", 32, QFont::Bold));
    titulo->setDefaultTextColor(QColor(245, 235, 210));
    titulo->setPos((ancho - titulo->boundingRect().width()) / 2, 45);

    QGraphicsTextItem *subtitulo = escena->addText("Dos perspectivas, una realidad");

    subtitulo->setFont(QFont("Georgia", 16));
    subtitulo->setDefaultTextColor(Qt::white);
    subtitulo->setPos((ancho - subtitulo->boundingRect().width()) / 2, 110);

    vector<QString> opciones = {
        "Perspectiva campesina",
        "Perspectiva militar",
        "Instrucciones",
        "Estadisticas",
        "Nueva partida",
        "Salir"
    };

    for (unsigned long long i = 0; i < opciones.size(); i++){
        QPushButton *boton = new QPushButton(opciones[i]);

        boton->setFixedSize(300, 45);
        boton->setFont(QFont("Georgia", 12));

        boton->setStyleSheet(
            "QPushButton{"
            "background-color: rgba(35, 45, 30, 210);"
            "color: rgb(245, 235, 210);"
            "border: 1px solid rgb(175, 160, 120);"
            "border-radius: 5px;"
            "}"

            "QPushButton:hover{"
            "background-color: rgba(90, 100, 65, 230);"
            "}"

            "QPushButton:pressed{"
            "background-color: rgb(50, 60, 35);"
            "}"
            );

        QGraphicsProxyWidget *elemento = escena->addWidget(boton);

        elemento->setPos((ancho - 300) / 2, 180 + i * 60);

        if (i == 0){
            connect(boton, &QPushButton::clicked, this, &Juego::iniciarCampesino, Qt::QueuedConnection);
        }
        else if (i == 1){
            connect(boton, &QPushButton::clicked, this, &Juego::iniciarMilitar, Qt::QueuedConnection);
        }
        else if (i == 2){
            connect(boton, &QPushButton::clicked, this, &Juego::mostrarInstrucciones);
        }
        else if (i == 3){
            connect(boton, &QPushButton::clicked, this, &Juego::mostrarEstadisticas);
        }
        else if (i == 4){
            connect(boton, &QPushButton::clicked, this, &Juego::nuevaPartida);
        }
        else if (i == 5){
            connect(boton, &QPushButton::clicked, qApp, &QApplication::quit);
        }
    }
}
void Juego::mostrarIntroduccion(){
    mostrarMensaje(
        "Introduccion",
        QString::fromStdString(historia.getIntroduccion())
        );
}

void Juego::mostrarInstrucciones(){
    QString texto =
        "CONTROLES DEL VIDEOJUEGO\n\n"
        "W: Saltar\n"
        "A: Moverse a la izquierda\n"
        "D: Moverse a la derecha\n"
        "S: Agacharse\n"
        "Espacio: Disparar (solo militar)\n\n"

        "PERSPECTIVA CAMPESINA\n\n"
        "Recolecta 20 alimentos para tu familia.\n"
        "Evita los proyectiles y el robo de alimentos.\n\n"

        "PERSPECTIVA MILITAR\n\n"
        "Derrota a todos los guerrilleros.\n"
        "Procura proteger a la poblacion civil.\n\n"

        "En ambas perspectivas perderas si tu salud llega a cero.";

    mostrarMensaje("Instrucciones", texto);
}

void Juego::iniciarCampesino(){
    eliminarNivel();

    mostrarMensaje(
        "Perspectiva campesina",
        QString::fromStdString(historia.getContextoCampesino())
        );

    grafica->limpiarEscena();

    nivelActual = new NivelCampesino(grafica, sonidos, ancho, alto, suelo);

    nivelActual->iniciar();

    grafica->limpiarTeclas();
    grafica->setFocus();

    temporizador->start(intervalo);
}

void Juego::iniciarMilitar(){
    eliminarNivel();

    mostrarMensaje(
        "Perspectiva militar",
        QString::fromStdString(historia.getContextoMilitar())
        );

    grafica->limpiarEscena();

    nivelActual = new NivelMilitar(grafica, sonidos, ancho, alto, suelo);

    nivelActual->iniciar();

    grafica->limpiarTeclas();
    grafica->setFocus();

    temporizador->start(intervalo);
}

void Juego::actualizar(){
    if (nivelActual != nullptr){
        double tiempo = intervalo / 1000.0;

        nivelActual->actualizar(tiempo);

        if (nivelActual->estaTerminado()){
            finalizarNivel();
        }
    }
}

void Juego::finalizarNivel(){
    temporizador->stop();

    NivelCampesino *campesino = dynamic_cast<NivelCampesino*>(nivelActual);
    NivelMilitar *militar = dynamic_cast<NivelMilitar*>(nivelActual);

    if (campesino != nullptr){
        estadistica.registrarCampesino(
            campesino->getVictoria(),
            campesino->getAlimentosRecolectados(),
            campesino->getTiempoTranscurrido()
            );

        mostrarMensaje(
            "Resultado campesino",
            QString::fromStdString(estadistica.resumenCampesino())
            );

        mostrarMensaje(
            "Reflexion",
            QString::fromStdString(
                historia.resultadoCampesino(
                    campesino->getVictoria(),
                    campesino->getAlimentosRecolectados()
                    )
                )
            );
    }
    else if (militar != nullptr){
        estadistica.registrarMilitar(
            militar->getVictoria(),
            militar->getGuerrillerosDerrotados(),
            militar->getVictimasCiviles(),
            militar->getTiempoTranscurrido()
            );

        mostrarMensaje(
            "Resultado militar",
            QString::fromStdString(estadistica.resumenMilitar())
            );

        mostrarMensaje(
            "Consecuencias de tus acciones",
            QString::fromStdString(
                historia.resultadoMilitar(
                    militar->getVictoria(),
                    militar->getVictimasCiviles()
                    )
                )
            );

        mostrarMensaje(
            "Poblacion civil",
            QString::fromStdString(
                historia.presentarVictimas(
                    militar->getHistoriasVictimas()
                    )
                )
            );
    }

    mostrarMensaje(
        "Reflexion final",
        QString::fromStdString(historia.getReflexionFinal())
        );

    mostrarMenu();
}

void Juego::mostrarEstadisticas(){
    string texto = estadistica.resumenCampesino();

    texto = texto + "\n\n" + estadistica.resumenMilitar();

    texto = texto + "\n\nTiempo total de juego: " +
            to_string(int(estadistica.getTiempoTotal())) + " segundos.";

    mostrarMensaje("Estadisticas", QString::fromStdString(texto));
}

void Juego::mostrarMensaje(QString titulo, QString texto){
    QMessageBox mensaje(grafica);

    mensaje.setWindowTitle(titulo);
    mensaje.setText(texto);
    mensaje.setStandardButtons(QMessageBox::Ok);
    mensaje.exec();
}

void Juego::eliminarNivel(){
    temporizador->stop();

    if (nivelActual != nullptr){
        delete nivelActual;
        nivelActual = nullptr;
    }
}

void Juego::nuevaPartida(){
    eliminarNivel();

    estadistica.reiniciar();

    mostrarMensaje(
        "Nueva partida",
        "Las estadisticas han sido reiniciadas. "
        "Selecciona una perspectiva para comenzar."
        );
}
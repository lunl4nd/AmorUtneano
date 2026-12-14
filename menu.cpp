#include <iostream>
#include <windows.h>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Ventana.h"
#include "botones.h"
#include "texto.h"
#include "nuevapartida.h"
#include "datosjugador.h"
#include "escenas.h"
#include "menu.h"
#include "historia.h"



Opciones::Opciones(const std::string& textoOpcion1, const std::string& textoOpcion2, size_t siguienteTexto1, size_t siguienteTexto2, DatosJugador& puntos)
    : opcion1(750, 400, 400, 80, textoOpcion1),
      opcion2(750, 500, 400, 80, textoOpcion2),
      siguienteTextoOpcion1(siguienteTexto1),
      siguienteTextoOpcion2(siguienteTexto2),
      puntos(puntos)

{}

void Opciones::draw(sf::RenderWindow& window) {
    opcion1.draw(window);
    opcion2.draw(window);
}
int Opciones::handleEvent(sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed) {

        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);

            if (opcion1.MouseClick(window)) {
                    puntos.SumarpuntosEze();
                return siguienteTextoOpcion1;

            } else if (opcion2.MouseClick(window)) {
                puntos.SumarpuntosKyle();
                return siguienteTextoOpcion2;

            }
        }
    }
    return -1;
}

OpcionesSiNo::OpcionesSiNo(const std::string& textoOpcionSi, const std::string& textoOpcionNo, DatosJugador& puntos)
    : si(750, 400, 400, 80, textoOpcionSi),
    no(750, 500, 400, 80, textoOpcionNo),
    puntos(puntos) {

    if (!fondopautx.loadFromFile("res/pauseimage.png")) {
        std::cerr << "Error al cargar la imagen del fondo de pausa" << std::endl;
    }
    fondopau.setTexture(fondopautx);
    fondopau.setPosition(0, 0);

    if (!fuente.loadFromFile("fuentes/kg_so_high_school/KGSoHighSchool.ttf")) {
        std::cerr << "Error al cargar la fuente" << std::endl;
    }

    mensaje.setFont(fuente);
    mensaje.setString("¿Estás seguro?\nIr al laboratorio te llevará al final");
    mensaje.setCharacterSize(40);
    mensaje.setFillColor(sf::Color::White);
    mensaje.setPosition(700, 250);
}

void OpcionesSiNo::draw(sf::RenderWindow& window) {
        window.draw(fondopau);
        window.draw(mensaje);
        si.draw(window);
        no.draw(window);
    }



bool OpcionesSiNo::handleEvent(sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed) {

        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);

            if (si.MouseClick(window)) {
                    finalaceptado=true;
                return true;

            } else if (no.MouseClick(window)) {
                finalaceptado=false;
                return false;

            }
        }
    }
    return false;
}

Pausa::Pausa()
    : volveraljuego(839, 400, 220, 80, "Volver al juego"),
      salir(839, 500, 220, 80, "Salir")
{
    if (!fondopautx.loadFromFile("res/pauseimage.png")) {
        std::cerr << "Error al cargar la imagen del fondo de pausa" << std::endl;
    }
    fondopau.setTexture(fondopautx);
    fondopau.setPosition(0, 0);
}

 void Pausa:: setFondo()  {
    if (!fondopautx.loadFromFile("res/pauseimage.png")) {
        cout<< "Error al cargar la imagen del fondo de pausa" <<endl;
    }
    fondopau.setTexture(fondopautx);
    fondopau.setPosition(0, 0);
}

void Pausa::draw(sf::RenderWindow& window) {
    window.draw(fondopau);
    volveraljuego.draw(window);
    salir.draw(window);
}

bool Pausa::handleEvent(sf::Event& event, sf::RenderWindow& window) {

    if (event.type == sf::Event::MouseButtonPressed) {
        if (volveraljuego.MouseClick(window)) {
            return true;
        }
        if (salir.MouseClick(window)) {
            window.close();
        }
    }
    return false;
}


Mapa::Mapa(DatosJugador& puntos)
        : pasillo(839, 200, 220, 80, "Pasillo"),
          salon13(839, 300, 220, 80, "Salon 13"),
          buffet(839, 400, 220, 80, "Buffet"),
          hall(839, 500, 220, 80, "Hall"),
          labo(839, 600, 220, 80, "Laboratorio"),
          volver(839, 700, 220, 80, "Volver"),
          puntos(puntos)
    {
        if (!fondopautx.loadFromFile("res/pauseimage.png")) {
            std::cerr << "Error al cargar la imagen del fondo de pausa" << std::endl;
        }
        fondopau.setTexture(fondopautx);
        fondopau.setPosition(0, 0);
    }

 void Mapa:: setFondo()  {
    if (!fondopautx.loadFromFile("res/pauseimage.png")) {
        cout<< "Error al cargar la imagen del fondo de pausa" <<endl;
    }
    fondopau.setTexture(fondopautx);
    fondopau.setPosition(0, 0);
}

void Mapa::draw(sf::RenderWindow& window) {
    if(!enEscena)
        window.draw(fondopau);
        pasillo.draw(window);
        salon13.draw(window);
        buffet.draw(window);
        hall.draw(window);
        labo.draw(window);
    }



bool Mapa::handleEvent(sf::Event& event, sf::RenderWindow& window, EstadosDialogos& estados, sf::Music& musica) {
    if (event.type == sf::Event::MouseButtonPressed) {
        if (pasillo.MouseClick(window)) {
            std::cout << "Funciona pasillo!" << std::endl;
            enEscena = true;
            window.clear();
            Pasillo(window, puntos, estados, musica);
        } else if (salon13.MouseClick(window)) {
            std::cout << "Funciona Salon 13!" << std::endl;
            enEscena = true;
            window.clear();
            Salon13(window, puntos, estados, musica);
        } else if (buffet.MouseClick(window)) {
            std::cout << "Funciona Buffet!" << std::endl;
            enEscena = true;
            window.clear();
            Buffet(window, puntos, estados, musica);
        } else if (hall.MouseClick(window)) {
            std::cout << "Funciona hall!" << std::endl;
            enEscena = true;
            window.clear();
            Hall(window, puntos, estados, musica);
        } else if (labo.MouseClick(window)) {
            cout<<"Entro al labo"<<endl;
            OpcionesSiNo opciones("Sí", "No", puntos);
            bool finalCalled = false;

            while (window.isOpen() && !finalCalled) {
                sf::Event opcionesEvent;
                while (window.pollEvent(opcionesEvent)) {
                    if (opcionesEvent.type == sf::Event::Closed) {
                        window.close();
                    }

                    if (opciones.handleEvent(opcionesEvent, window)) {
                         if (opciones.Estafinal()) {
                            musica.stop();
                            Final(window, puntos);
                            finalCalled = true;
                        } else {
                            return true;
                        }
                    }
                }

                window.clear();
                opciones.draw(window);
                window.display();
            }
        }
    }
    return false;
}
int menu() {
    NuevaPartida partida;
    Pausa pausita;
    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Amor UTNeano", sf::Style::Fullscreen);
    Boton menu1(839, 800, 220, 80, "Salir");
    Boton menu2(839, 700, 220, 80, "Cargar Partida");
    Boton menu3(839, 600, 220, 80, "Nueva Partida");
    bool pausado = false;
    sf::Event event;
    sf::Texture texture;
    if (!texture.loadFromFile("res/menu_image.bmp"))
        return EXIT_FAILURE;

    sf::Music musica;
    if (!musica.openFromFile("main_menu_music_start.ogg"))
        return -1; // error

    sf::Music musica_loop;
    if (!musica_loop.openFromFile("main_menu_music_loop1.ogg"))
        return -1; // error
    musica_loop.setLoop(true);
    bool music = true;
    musica.play();

    while (window.isOpen()) {
        if (musica.getStatus() != sf::SoundSource::Status::Playing && music) {
            musica_loop.play();
            music = false;
        }

        sf::Sprite sprite(texture);
        sprite.setTexture(texture);
        window.clear();

        window.draw(sprite);
        menu1.draw(window);
        menu2.draw(window);
        menu3.draw(window);

        window.display();

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                if (menu3.MouseClick(window)) {
                    musica.stop();
                    musica_loop.stop();
                    partida.IniciarPartida(window);
                }
                if (menu2.MouseClick(window)) {
                    musica.stop();
                    musica_loop.stop();
                    sf::Music musicaPartida;
                    if (!musicaPartida.openFromFile("musica/duringmatch.ogg")) {
                        return -1; // error
                    }
                    musicaPartida.setLoop(true);
                    musicaPartida.play();
                    DatosJugador jugador;
                    EstadosDialogos estados;
                    jugador.CargarDatos("booleanos.dat", estados);
                    Mapa mapa(jugador);
                    if (jugador.ubicacionActual == "Buffet") {
                        Buffet(window, jugador, estados, musicaPartida);
                    } else if (jugador.ubicacionActual == "Hall") {
                        Hall(window, jugador, estados, musicaPartida);
                    } else if (jugador.ubicacionActual == "Pasillo") {
                        Pasillo(window, jugador, estados, musicaPartida);
                    } else if (jugador.ubicacionActual == "Salon13") {
                        Salon13(window, jugador, estados, musicaPartida);
                    } else {
                        while (window.isOpen()) {
                            while (window.pollEvent(event)) {
                                if (event.type == sf::Event::Closed) {
                                    window.close();
                                }

                                if (mapa.handleEvent(event, window, estados, musicaPartida)) {
                                    break;
                                }
                            }

                            window.clear();
                            mapa.draw(window);
                            window.display();
                        }
                    }
                }
                if (menu1.MouseClick(window)) {
                    return 0;
                }
            }
        }
    }
}



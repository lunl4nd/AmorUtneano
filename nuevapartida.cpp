#include <iostream>
#include <windows.h>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Ventana.h"
#include "botones.h"
#include "texto.h"
#include "nuevapartida.h"
#include "escenas.h"
#include "menu.h"
#include "historia.h"
#include "datosjugador.h"

using namespace std;

void NuevaPartida::IniciarPartida(sf::RenderWindow& window) {
    DatosJugador jugador;
    EstadosDialogos estados;
    ConstEscenas esc1(jugador);
    PrimeraEscena primeraEscena(esc1);
    primeraEscena.SolicitarNombre(window);
    sf::Music musicaInicio;


    if (!musicaInicio.openFromFile("musica/duringmatch.ogg")) {
      cout << "Error al cargar la música." <<endl;
    } else {
        musicaInicio.setLoop(true);
        musicaInicio.play();
    }

    while (!primeraEscena.terminoEscena() && window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            primeraEscena.Actualizar(event, window);
        }

        window.clear();
        primeraEscena.Dibujar(window);
        window.display();
    }

    if (primeraEscena.terminoEscena() && window.isOpen()) {
        jugador.NombreJugador = primeraEscena.inputText;
        std::cout << jugador.NombreJugador << std::endl;
        bool finalizarEscenario = false;

        jugador.datosenCero();
        Escenario1(window, jugador, finalizarEscenario);
        jugador.datosenCero();
        esc1.SetDialogos(esc1.entremedio);

        if (finalizarEscenario && window.isOpen()) {
            esc1.CargarFondo("res/Laboratorio.png", window);
            Boton botonMoverse(200, 900, 200, 50, "Moverse");
            bool mostrarBotonMoverse = true;

            while (mostrarBotonMoverse && window.isOpen()) {
                sf::Event event;
                while (window.pollEvent(event)) {
                    if (event.type == sf::Event::Closed) {
                        window.close();
                    }

                    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                        if (botonMoverse.MouseClick(window)) {
                            mostrarBotonMoverse = false;
                            Mapa mapa(jugador);
                            mapa.setNombreJugador(jugador.NombreJugador);
                            mapa.setFondo();

                            while (window.isOpen()) {
                                while (window.pollEvent(event)) {
                                    if (event.type == sf::Event::Closed) {
                                        window.close();
                                    }

                                    if (mapa.handleEvent(event, window, estados, musicaInicio)) {
                                        break;
                                    }
                                }
                                window.clear();
                                esc1.Dibujar(window);
                                mapa.draw(window);
                                window.display();
                            }
                        }
                    }
                }

                window.clear();
                esc1.Dibujar(window);
                botonMoverse.draw(window);
                window.display();
            }
        }
    }
}

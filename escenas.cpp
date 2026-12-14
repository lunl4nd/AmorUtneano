#include<iostream>
#include <iostream>
#include <windows.h>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Ventana.h"
#include "botones.h"
#include "texto.h"
#include "escenas.h"
#include "menu.h"
#include <fstream>
#include <iomanip>
using namespace std;
///FUNCIONES CONST ESCENAS


///Carga el fondo de la escena
bool ConstEscenas::CargarFondo (const string& filepath, sf::RenderWindow& window)
{
    if (!texturaFondo.loadFromFile(filepath)) {
        cout << "No cargó el fondo" << endl;
        return false;
    }
    fondoSprite.setTexture(texturaFondo);

    sf::Vector2u windowSize = window.getSize();
    sf::Vector2u textureSize = texturaFondo.getSize();

    float scaleX = (1.0f * windowSize.x) / textureSize.x;
    float scaleY = (1.0f * windowSize.y) / textureSize.y;

    fondoSprite.setScale(scaleX, scaleY);
    return true;
}

///Carga el personaje y el texto y se fija si el dialogo tiene opciones
void ConstEscenas::MostrarTextoYSprite(const Dialogo& dialogo, sf::RenderWindow& window) {

        textodialogo.setString(dialogo.texto);
        mostrarPersonajeActual = dialogo.mostrarPersonaje;
        if (mostrarPersonajeActual) {
            if (!personajeTexture.loadFromFile(dialogo.rutaPersonaje)) {
                std::cout << "Error al cargar la textura del personaje" << std::endl;
            } else {
                personajeSprite.setTexture(personajeTexture);
                personajeSprite.setPosition(dialogo.posXPersonaje, dialogo.posYPersonaje);
                personajeSprite.setScale(dialogo.escalaXPersonaje, dialogo.escalaYPersonaje);
            }
        }

        mostrarDoodleActual = dialogo.mostrarDoodle;
        if (mostrarDoodleActual) {
            if (!DoodleTexture.loadFromFile(dialogo.rutaDoodle)) {
                std::cout << "Error al cargar la textura del doodle" << std::endl;
            } else {
                DoodleSprite.setTexture(DoodleTexture);
                DoodleSprite.setPosition(dialogo.posXDoodle, dialogo.posYDoodle);
                sf::FloatRect bounds = DoodleSprite.getLocalBounds();
                float scaleX = 200.f / bounds.width;
                float scaleY = 200.f / bounds.height;
                DoodleSprite.setScale(scaleX, scaleY);
            }
        }
        hayOpciones = dialogo.tieneOpciones;
    }

///Cambia en el vector el dialogo que tiene {nombre}, modifica para que se muestre bien
void ConstEscenas::MostrarTextoConNombre() {
 if (indiceTexto < dialogos.size()) {

        auto& dialogoActual = dialogos[indiceTexto];
        textodialogo.setString(dialogoActual.texto);
    }
}

///Funcion "madre" de todas las escenas, se encarga de mostrar los personajes, qué hacer cuando hay opciones, etc.
void ConstEscenas::ActualizarTexto(sf::RenderWindow& window) {
    if (indiceTexto < dialogos.size()) {
        dialogoActual = dialogos[indiceTexto];
        MostrarTextoYSprite(dialogoActual, window);

        if (dialogoActual.tieneOpciones) {
            hayOpciones = true;
            Opciones opciones(dialogoActual.opcion1, dialogoActual.opcion2, dialogoActual.siguienteTextoOpcion1, dialogoActual.siguienteTextoOpcion2,jugador);

            bool opcionSeleccionada = false;
            sf::Event event;

            while (!opcionSeleccionada) {
                while (window.pollEvent(event)) {
                    if (event.type == sf::Event::MouseButtonPressed) {
                        if (event.mouseButton.button == sf::Mouse::Left) {
                            int siguienteTexto = opciones.handleEvent(event, window);

                            if (siguienteTexto != -1) {
                                indiceTexto = siguienteTexto;

                                if (dialogoActual.siguienteTextoPrincipal != 0) {
                                    indiceTexto = dialogoActual.siguienteTextoPrincipal;
                                }

                                hayOpciones = false;
                                opcionSeleccionada = true;
                            }
                        }
                    }
                }

                opciones.draw(window);
                window.display();
            }
        } else {
            hayOpciones = false;
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space) {
                    indiceTexto++;
                    if (dialogoActual.siguienteTextoPrincipal != 0) {
                        indiceTexto = dialogoActual.siguienteTextoPrincipal;
                    }
                    MostrarTextoConNombre();
                    break;
                }
            }
        }
    } else {
        terminoescena = true;
    }
}
///Dibuja las cosas
  void ConstEscenas::Dibujar(sf::RenderWindow& window) {
    window.draw(fondoSprite);

    if (mostrarPersonajeActual) {
        window.draw(personajeSprite);
    }

    window.draw(fondotext);
    window.draw(textodialogo);

    if (mostrarDoodleActual) {
        window.draw(DoodleSprite);
    }

    if (hayOpciones) {
        Opciones opciones(dialogoActual.opcion1, dialogoActual.opcion2, dialogoActual.siguienteTextoOpcion1, dialogoActual.siguienteTextoOpcion2,jugador);
        opciones.draw(window);
    }
}
///Setea el nombre del jugador en donde aparezca {nombre}
void ConstEscenas::SetNombreJugador(const string& nombre) {
 NombreJugador = nombre;
    for (Dialogo& dialogo : dialogos) {
        size_t pos = dialogo.texto.find("{nombre}");
        while (pos != std::string::npos) {
            dialogo.texto.replace(pos, 8, NombreJugador);
            pos = dialogo.texto.find("{nombre}", pos + NombreJugador.size());
        }
    }
}
///Cambia el vector de dialogos cuando es necesario
void ConstEscenas::SetDialogos(const std::vector<Dialogo>& nuevosDialogos) {
    dialogos = nuevosDialogos;
    indiceTexto = 0;
    hayOpciones = false;

    if (!dialogos.empty()) {
        auto& primerDialogo = dialogos[0];
        hayOpciones = primerDialogo.tieneOpciones;
    }
}



///CONSTRUCCION DE LA PRIMERA ESCENA

PrimeraEscena::PrimeraEscena(ConstEscenas& escenas)
    : constEscenas(escenas),
      indiceTexto(0),
      primeraEscenaActiva(true),
      nombreIngresado(false),
      aceptarButton(840, 510, 200, 50, "Aceptar") {
    if (!fondoTexture.loadFromFile("res/pauseimage.png")) {
        std::cout << "Error al cargar la imagen de fondo" << std::endl;
    }

    fondoSprite.setTexture(fondoTexture);

    if (!fuente.loadFromFile("fuentes/blank_place/blank_place.otf")) {
        std::cout << "Error al cargar la fuente" << std::endl;
    }

    texto.setFont(fuente);
    texto.setCharacterSize(36);
    texto.setFillColor(sf::Color::White);
    texto.setPosition(600, 420);

    textoNombre.setFont(fuente);
    textoNombre.setCharacterSize(36);
    textoNombre.setFillColor(sf::Color::White);
    textoNombre.setPosition(730, 420);
}

void PrimeraEscena::Dibujar(sf::RenderWindow& window) {
    window.clear();
    window.draw(fondoSprite);
    window.draw(texto);
     if (!nombreIngresado) {
        window.draw(textoNombre);
        aceptarButton.draw(window);
    }
    window.display();
}

bool PrimeraEscena::handleEvent(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space) {
            ActualizarTexto();
    }
    return false;

    }

/*void PrimeraEscena::SetNombreJugador(const string& nombre) {
    constEscenas.SetNombreJugador(nombre);
}*/

void PrimeraEscena::Actualizar(sf::Event& event, sf::RenderWindow& window) {
    if (!nombreIngresado) {
        textoNombre.setString("Ingresa tu nombre: " + inputText);
        if (event.type == sf::Event::TextEntered) {
            if (event.text.unicode == '\b') {
                if (!inputText.empty()) {
                    inputText.pop_back();
                }
            } else if (event.text.unicode < 128) {
                inputText += static_cast<char>(event.text.unicode);
            }
        }

        if (event.type == sf::Event::MouseButtonPressed) {
            if (aceptarButton.MouseClick(window)) {
                if (!inputText.empty()) {
                    //NombreJugador = inputText;
                    nombreIngresado = true;
                    //constEscenas.SetNombreJugador(NombreJugador);
                    MostrarTextoConNombre();
                    indiceTexto++;
                }
            }
        }
    } else {
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space) {
            ActualizarTexto();
        }
    }
}
void PrimeraEscena::SolicitarNombre(sf::RenderWindow& window) {
    while (primeraEscenaActiva && window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            Actualizar(event, window);
        }

        window.clear();
        Dibujar(window);
        window.display();
    }

    //NombreJugador = inputText;
   cout << "El nombre del jugador es: " << inputText <<endl;
}

void PrimeraEscena::MostrarTextoConNombre() {
    string textoConNombre = TextosPrim[indiceTexto];
    size_t pos = textoConNombre.find("{nombre}");

    if (pos != string::npos) {
        textoConNombre.replace(pos, 8, inputText);  // Reemplaza {nombre} por el nombre del jugador
    }
    texto.setString(textoConNombre);

}



void PrimeraEscena::ActualizarTexto(){
    if (indiceTexto < TextosPrim.size()) {
        MostrarTextoConNombre();
        indiceTexto++;
    } else {
        primeraEscenaActiva = false;
    }
}



#ifndef ESCENAS_H_INCLUDED
#define ESCENAS_H_INCLUDED
#include <iostream>
#include <windows.h>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Ventana.h"
#include "botones.h"
#include "texto.h"
#include "escenas.h"
#include "menu.h"
#include "datosjugador.h"

using namespace std;


///CONSTRUCCION DE LA ESCENA

class ConstEscenas {
public:

    ConstEscenas(DatosJugador& jugador);
    void MostrarTextoConNombre();
    bool CargarFondo(const std::string& filepath, sf::RenderWindow& window);
    void MostrarTextoYSprite(const Dialogo& dialogo, sf::RenderWindow& window);
    void ActualizarTexto(sf::RenderWindow& window);
    void Dibujar(sf::RenderWindow& window);
    void ActualizarOpciones(sf::RenderWindow& window, int opcionSeleccionada);
    void SetNombreJugador(const std::string& nombre);
    void SetDialogos(const std::vector<Dialogo>& nuevosDialogos);
    bool terminoEscena() const { return terminoescena; }
    bool terminoescena;
    int indiceTexto;
    ///vectores de dialogo
    vector<Dialogo> dialogos;
    vector<Dialogo> kyleintro;
    vector<Dialogo> entremedio;
    vector<Dialogo> ezekieldiag;
    vector<Dialogo> ezekielpost;
    vector<Dialogo> lundiag;
    vector<Dialogo> lunpost;
    vector<Dialogo> candiag;
    vector<Dialogo> canpost;
    vector<Dialogo> kylediag;
    vector<Dialogo> kylepost;
    vector<Dialogo> tomdiag;
    vector<Dialogo> tompost;
    vector<Dialogo> mingo;
    vector<Dialogo> mingomad;
    vector<Dialogo> aussendiag;
    vector<Dialogo> aussenpost;
    vector<Dialogo> wennerdiag;
    vector<Dialogo> wennerpost;
    vector<Dialogo> finalEze;
    vector<Dialogo> finalKyle;

private:
    std::string NombreJugador;
    sf::Texture texturaFondo;
    sf::Sprite fondoSprite;
    sf::Font fuente;
    sf::Text textodialogo;
    sf::RectangleShape fondotext;
    sf::Texture personajeTexture;
    sf::Sprite personajeSprite;
    sf::Texture DoodleTexture;
    sf::Sprite DoodleSprite;
    bool mostrarPersonajeActual;
    bool mostrarDoodleActual;
    bool mostrandoOpciones;
    bool hayOpciones;
    Dialogo dialogoActual;
    DatosJugador& jugador;
};


///PRIMERA ESCENA QUE ESTA TODA EN NEGRO
class PrimeraEscena {
public:
    PrimeraEscena(ConstEscenas& escenas);
    void Dibujar(sf::RenderWindow& window);
    void Actualizar(sf::Event& event, sf::RenderWindow& window);
    void SolicitarNombre (sf::RenderWindow& window);
    bool terminoEscena() const {return !primeraEscenaActiva;}
    bool handleEvent(sf::Event& event);
    void MostrarTextoConNombre();
    string NombreJugador;
    int indiceTexto;
    sf::Text texto;
    string getNombreJugador() const { return NombreJugador; }
 string inputText;
 private:
    sf::Font fuente;
 ConstEscenas& constEscenas;
    sf::Text textoNombre;
    sf::Sprite fondoSprite;
    sf::Texture fondoTexture;

    bool primeraEscenaActiva;
    Boton aceptarButton;
    bool nombreIngresado;
    void ActualizarTexto();
    void SetNombreJugador(const std::string& nombre);

};
#endif // ESCENAS_H_INCLUDED /// borren la utn

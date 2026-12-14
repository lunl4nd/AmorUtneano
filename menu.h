#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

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
#include "datosjugador.h"
using namespace std;


///FUNCION DE MENU PRINCIPAL
    int menu ();

///CLASE DEL MENU DE PAUSA
class Pausa {
public:
    Pausa ();
    void setFondo();
    void draw(sf::RenderWindow& window);
    bool handleEvent(sf::Event& event, sf::RenderWindow& window);


private:
    Boton volveraljuego;
    Boton salir;
    sf::Texture fondopautx;
    sf::Sprite fondopau;
};
///CLASE DE "MENU" OPCIONES
class Opciones {
public:
   Opciones(const std::string& textoOpcion1, const std::string& textoOpcion2, size_t siguienteTexto1, size_t siguienteTexto2, DatosJugador& puntos);
    void draw(sf::RenderWindow& window);
    int handleEvent(sf::Event& event, sf::RenderWindow& window);
    size_t siguienteTextoOpcion1;
    size_t siguienteTextoOpcion2;
private:
    Boton opcion1;
    Boton opcion2;
    DatosJugador& puntos;

};

///CLASE DE "MENU" SÍ/NO
class OpcionesSiNo {
public:
   OpcionesSiNo(const std::string& textoOpcionSi, const std::string& textoOpcionNo, DatosJugador& puntos);
    void setFondo();
    void draw(sf::RenderWindow& window);
    bool handleEvent(sf::Event& event, sf::RenderWindow& window);
    size_t siguienteTextoOpcion1;
    size_t siguienteTextoOpcion2;
    bool Estafinal() const {
    return finalaceptado;
}
private:
    Boton si;
    Boton no;
    sf::Texture fondopautx;
    sf::Sprite fondopau;
    DatosJugador& puntos;
    bool finalaceptado=false;
    sf::Text mensaje;
    sf::Font fuente;

};

///CLASE DEL MENU MAPA
class Mapa
{
public:
    Mapa(DatosJugador& puntos);
    void setFondo();
    void draw(sf::RenderWindow& window);
    bool handleEvent (sf::Event& event,sf::RenderWindow& window, EstadosDialogos& estados, sf::Music& musica);
      void setNombreJugador(const string& nombre) {
        NombreJugador = nombre;
    }
    bool enEscena = false;

private:
    string NombreJugador;
    Boton pasillo;
    Boton salon13;
    Boton buffet;
    Boton hall;
    Boton labo;
    Boton volver;
    sf::Texture fondopautx;
    sf::Sprite fondopau;
    DatosJugador& puntos;


};


#endif // MENU_H_INCLUDED

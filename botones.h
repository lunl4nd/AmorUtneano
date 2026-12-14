#ifndef BOTONES_H_INCLUDED
#define BOTONES_H_INCLUDED

#include <iostream>
#include <windows.h>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "fuentes.h"
///CLASE PARA ESTRUCTURAR BOTONES
class Boton {
public:
    Boton(float x, float y, float ancho, float alto, const std::string& texto);
    void draw(sf::RenderWindow& window);
    bool MouseClick(sf::RenderWindow& window);
    void ajustarBoton(float nuevoAncho,float nuevaAltura);
    sf::RectangleShape formaboton;
    sf::Text botontexto;
private:
sf::Font fuente;
};



class BotonImagen {
public:
    BotonImagen(float x, float y, float width, float height, const std::string& imagePath);
    bool MouseClick(sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);
private:
    sf::Texture texture;
    sf::Sprite sprite;
};



#endif // BOTONES_H_INCLUDED


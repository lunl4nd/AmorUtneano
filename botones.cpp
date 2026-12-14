#include <iostream>
#include <windows.h>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Ventana.h"
#include "botones.h"

using namespace std;
 Boton::Boton(float x, float y, float ancho, float alto, const std::string& texto) {

        formaboton.setPosition(x, y);
        formaboton.setSize(sf::Vector2f(ancho, alto));
        formaboton.setFillColor(sf::Color{14,39,93});


        if (!fuente.loadFromFile("fuentes/kg_so_high_school/KGSoHighSchool.ttf")) {
            cout<<"no se pudo usar la fuente"<<endl;
        }
        botontexto.setFont(fuente);
        botontexto.setString(texto);
        botontexto.setCharacterSize(32);
        botontexto.setFillColor(sf::Color::White);
        botontexto.setPosition(
            x + (ancho - botontexto.getLocalBounds().width) / 2,
            y + (alto - botontexto.getLocalBounds().height) / 4
        );
    }

void Boton::draw(sf::RenderWindow& window) {
        window.draw(formaboton);
        window.draw(botontexto);
    }

bool Boton::MouseClick(sf::RenderWindow& window){
     sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        sf::Vector2f buttonPos = formaboton.getPosition();
        sf::Vector2f buttonSize = formaboton.getSize();
        return formaboton.getGlobalBounds().contains(mousePos.x, mousePos.y);
    }

void Boton::ajustarBoton(float nuevoAncho, float nuevaAltura){
    formaboton.setSize(sf::Vector2f(nuevoAncho, nuevaAltura));
}


BotonImagen::BotonImagen(float x, float y, float width, float height, const std::string& imagePath) {
        if (!texture.loadFromFile(imagePath)) {
            std::cout << "Error al cargar la imagen del botón" << std::endl;
        }
        sprite.setTexture(texture);
        sprite.setPosition(x, y);
        sprite.setScale(width / texture.getSize().x, height / texture.getSize().y);
    }

bool BotonImagen::MouseClick(sf::RenderWindow& window){
        if (sprite.getGlobalBounds().contains(window.mapPixelToCoords(sf::Mouse::getPosition(window)))) {
            return true;
        }
        return false;
    }
void BotonImagen::draw(sf::RenderWindow& window) {
        window.draw(sprite);
    }



#ifndef NUEVAPARTIDA_H_INCLUDED
#define NUEVAPARTIDA_H_INCLUDED
#include <iostream>
#include <windows.h>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Ventana.h"
#include "botones.h"
#include "texto.h"
#include "escenas.h"
using namespace std;
///CLASE PARA ABRIR NUEVA PARTIDA
class NuevaPartida
{
public:

void IniciarPartida(sf::RenderWindow& window);

};


#endif // NUEVAPARTIDA_H_INCLUDED

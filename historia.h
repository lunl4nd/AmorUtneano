#ifndef HISTORIA_H_INCLUDED
#define HISTORIA_H_INCLUDED

void Escenario1(sf::RenderWindow& window, DatosJugador& jugador, bool& finalizarEscenario);
void Pasillo(sf::RenderWindow& window, DatosJugador& jugador, EstadosDialogos& estados, sf::Music& musica);
void Salon13(sf::RenderWindow& window, DatosJugador& jugador, EstadosDialogos& estados,sf::Music& musica);
void Buffet(sf::RenderWindow& window, DatosJugador& jugador, EstadosDialogos& estados,sf::Music& musica);
void Hall(sf::RenderWindow& window, DatosJugador& jugador, EstadosDialogos& estados, sf::Music& musica);
void Final(sf::RenderWindow& window, DatosJugador& jugador);
#endif // HISTORIA_H_INCLUDED

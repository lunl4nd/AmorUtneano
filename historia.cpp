#include <iostream>
#include <windows.h>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Ventana.h"
#include "escenas.h"
#include "historia.h"

using namespace std;
void Escenario1(sf::RenderWindow& window, DatosJugador& jugador, bool& finalizarEscenario)
{
    Dialogo dialogo;
    ConstEscenas esc1(jugador);
    Pausa pausita;

    bool pausado = false;
    bool mostrarBotonMoverse = false;
    bool dialogoKyleEnCurso = false;


    Boton botonDeMoverseFalso(200, 900, 200, 50, "Moverse");

    esc1.CargarFondo("res/Laboratorio.png", window);
    esc1.SetNombreJugador(jugador.NombreJugador);

    while (window.isOpen()&&!finalizarEscenario)
    {
        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed)
            {
                cout << "Se apretó algo." << endl;
                switch (event.key.code)
                {
                case sf::Keyboard::Escape:
                    cout << "Pausando... " << endl;
                    if (!pausado)
                    {
                        pausado = true;
                    }
                    break;

                case sf::Keyboard::Space:
                    cout << "Dialogo avanzando..." << endl;
                    if (!dialogoKyleEnCurso)
                    {
                        if (esc1.indiceTexto < esc1.dialogos.size() - 1)
                        {
                            esc1.indiceTexto++;
                        }
                        else
                        {
                            mostrarBotonMoverse = true;
                        }
                    }
                    else
                    {
                        if (esc1.indiceTexto < esc1.kyleintro.size() - 1)
                        {
                            esc1.indiceTexto++;
                        }
                        else
                        {
                            finalizarEscenario = true;
                            return;
                        }
                    }
                    break;
                }
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                if (mostrarBotonMoverse && botonDeMoverseFalso.MouseClick(window))
                {
                    cout << "Botón de moverse falso presionado." << endl;
                    esc1.SetDialogos(esc1.kyleintro);
                    esc1.SetNombreJugador(jugador.NombreJugador);
                    mostrarBotonMoverse = false;
                    dialogoKyleEnCurso = true; // Indica que el diálogo de Kyle ha comenzado
                    esc1.indiceTexto = 0; // Reiniciar el índice para los diálogos de Kyle
                }
            }
        }


        window.clear();

        if (pausado)
        {
            pausita.draw(window);
            pausado = !pausita.handleEvent(event, window);
        }
        else
        {
            esc1.Dibujar(window);
            esc1.ActualizarTexto(window);
        }
        if (mostrarBotonMoverse)
        {
            botonDeMoverseFalso.draw(window);
        }


        window.display();
    }

    return;
}


void Pasillo(sf::RenderWindow& window, DatosJugador& jugador, EstadosDialogos& estados, sf::Music& musica)
{
    jugador.ubicacionActual = "Pasillo";
    ConstEscenas esc2(jugador);
    Mapa mapa(jugador);
    Pausa pausita;

    esc2.CargarFondo("res/Pasillo.jpg", window);
    esc2.SetDialogos(esc2.entremedio);

    Boton botonMoverse(200, 900, 200, 50, "Moverse");
    BotonImagen ezekiel(580, 200, 250, 600, "res/ezekielboton.png");
    BotonImagen lun(1000, 350, 150, 300, "res/lunboton.png");

    bool enPasillo = true;
    bool endialogo = false;
    bool pausado = false;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            {
                pausado = !pausado; // Cambiar el estado de pausa
            }

            if (pausado)
            {
                pausado = !pausita.handleEvent(event, window); // Manejar eventos de pausa
            }
            else
            {
                if (enPasillo)
                {
                    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
                    {
                        if (botonMoverse.MouseClick(window))
                        {
                            enPasillo = false;
                            mapa.setNombreJugador(jugador.NombreJugador);
                            mapa.setFondo();
                        }
                        else if (ezekiel.MouseClick(window))
                        {
                            std::cout << "Boop! Got your nose Ezekiel!" << std::endl;
                            endialogo = true;

                            if (!estados.habloeze)
                            {
                                esc2.SetDialogos(esc2.ezekieldiag);
                                estados.habloeze = true;
                                jugador.GuardarDatos("booleanos.dat", estados);
                            }
                            else
                            {
                                esc2.SetDialogos(esc2.ezekielpost);
                            }
                            esc2.SetNombreJugador(jugador.NombreJugador);
                            esc2.indiceTexto = 0;

                            while (window.isOpen() && endialogo)
                            {
                                while (window.pollEvent(event))
                                {
                                    if (event.type == sf::Event::Closed)
                                    {
                                        window.close();
                                    }

                                    if (event.type == sf::Event::KeyPressed)
                                    {
                                        switch (event.key.code)
                                        {
                                            case sf::Keyboard::Escape:
                                                pausado = true;
                                                break;

                                            case sf::Keyboard::Space:
                                                if (esc2.indiceTexto < esc2.dialogos.size() - 1)
                                                {
                                                    esc2.indiceTexto++;
                                                }
                                                else
                                                {
                                                    endialogo = false;
                                                    esc2.SetDialogos(esc2.entremedio);
                                                }
                                                break;
                                        }
                                    }

                                    if (pausado)
                                    {
                                        pausado = !pausita.handleEvent(event, window); // Manejar eventos de pausa
                                    }
                                }

                                if (!pausado)
                                {
                                    window.clear();
                                    esc2.Dibujar(window);
                                    esc2.ActualizarTexto(window);
                                    window.display();
                                }
                                else
                                {
                                    window.clear();
                                    pausita.draw(window);
                                    window.display();
                                }
                            }
                        }
                        else if (lun.MouseClick(window))
                        {
                            std::cout << "Tocaste mugre." << std::endl;
                            endialogo = true;

                            if (!estados.habloLun)
                            {
                                esc2.SetDialogos(esc2.lundiag);
                                estados.habloLun = true;
                                jugador.GuardarDatos("booleanos.dat", estados);
                            }
                            else
                            {
                                esc2.SetDialogos(esc2.lunpost);
                            }
                            esc2.SetNombreJugador(jugador.NombreJugador);
                            esc2.indiceTexto = 0;

                            while (window.isOpen() && endialogo)
                            {
                                while (window.pollEvent(event))
                                {
                                    if (event.type == sf::Event::Closed)
                                    {
                                        window.close();
                                    }

                                    if (event.type == sf::Event::KeyPressed)
                                    {
                                        switch (event.key.code)
                                        {
                                            case sf::Keyboard::Escape:
                                                pausado = true;
                                                break;

                                            case sf::Keyboard::Space:
                                                if (esc2.indiceTexto < esc2.dialogos.size() - 1)
                                                {
                                                    esc2.indiceTexto++;
                                                }
                                                else
                                                {
                                                    endialogo = false;
                                                    esc2.SetDialogos(esc2.entremedio);
                                                }
                                                break;
                                        }
                                    }

                                    if (pausado)
                                    {
                                        pausado = !pausita.handleEvent(event, window); // Manejar eventos de pausa
                                    }
                                }

                                if (!pausado)
                                {
                                    window.clear();
                                    esc2.Dibujar(window);
                                    esc2.ActualizarTexto(window);
                                    window.display();
                                }
                                else
                                {
                                    window.clear();
                                    pausita.draw(window);
                                    window.display();
                                }
                            }
                        }
                    }
                }
                else
                {
                    mapa.handleEvent(event, window, estados, musica);
                }
            }
        }

        window.clear();

        if (enPasillo)
        {
            esc2.Dibujar(window);
            if (!endialogo)
            {
                botonMoverse.draw(window);
                ezekiel.draw(window);
                lun.draw(window);
            }
        }
        else
        {
            esc2.Dibujar(window);
            mapa.draw(window);
        }

        if (pausado)
        {
            pausita.draw(window);
        }

        window.display();
    }
}


void Salon13(sf::RenderWindow& window, DatosJugador& jugador, EstadosDialogos& estados, sf::Music& musica)
{
    jugador.ubicacionActual = "Salon13";
    ConstEscenas esc3(jugador);
    Mapa mapa(jugador);
    Pausa pausita;

    esc3.CargarFondo("res/Salon13.jpg", window);
    esc3.SetDialogos(esc3.entremedio);

    Boton botonMoverse(200, 900, 200, 50, "Moverse");
    BotonImagen cande(1300, 350, 250, 500, "res/candeboton.png");
    BotonImagen kyle(300, 200, 300, 650, "res/kyleboton.png");

    bool enSalon = true;
    bool endialogo = false;
    bool pausado = false;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            {
                pausado = !pausado; // Cambiar el estado de pausa
            }

            if (pausado)
            {
                pausado = !pausita.handleEvent(event, window); // Manejar eventos de pausa
            }
            else
            {
                if (enSalon)
                {
                    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
                    {
                        if (botonMoverse.MouseClick(window))
                        {
                            enSalon = false;
                            mapa.setNombreJugador(jugador.NombreJugador);
                            mapa.setFondo();
                        }
                        else if (cande.MouseClick(window))
                        {
                            std::cout << "CANDES IS TALKINGS" << std::endl;
                            endialogo = true;

                            if (!estados.habloCande)
                            {
                                esc3.SetDialogos(esc3.candiag);
                                estados.habloCande = true;
                                jugador.GuardarDatos("booleanos.dat", estados);
                            }
                            else
                            {
                                esc3.SetDialogos(esc3.canpost);
                            }
                            esc3.SetNombreJugador(jugador.NombreJugador);
                            esc3.indiceTexto = 0;

                            while (window.isOpen() && endialogo)
                            {
                                while (window.pollEvent(event))
                                {
                                    if (event.type == sf::Event::Closed)
                                    {
                                        window.close();
                                    }

                                    if (event.type == sf::Event::KeyPressed)
                                    {
                                        switch (event.key.code)
                                        {
                                            case sf::Keyboard::Escape:
                                                pausado = true;
                                                break;

                                            case sf::Keyboard::Space:
                                                if (esc3.indiceTexto < esc3.dialogos.size() - 1)
                                                {
                                                    esc3.indiceTexto++;
                                                }
                                                else
                                                {
                                                    endialogo = false;
                                                    esc3.SetDialogos(esc3.entremedio);
                                                }
                                                break;
                                        }
                                    }

                                    if (pausado)
                                    {
                                        pausado = !pausita.handleEvent(event, window); // Manejar eventos de pausa
                                    }
                                }

                                if (!pausado)
                                {
                                    window.clear();
                                    esc3.Dibujar(window);
                                    esc3.ActualizarTexto(window);
                                    window.display();
                                }
                                else
                                {
                                    window.clear();
                                    pausita.draw(window);
                                    window.display();
                                }
                            }
                        }
                        else if (kyle.MouseClick(window))
                        {
                            std::cout << "tocaste al negro" << std::endl;
                            endialogo = true;

                            if (!estados.habloKyle)
                            {
                                esc3.SetDialogos(esc3.kylediag);
                                estados.habloKyle = true;
                                jugador.GuardarDatos("booleanos.dat", estados);
                            }
                            else
                            {
                                esc3.SetDialogos(esc3.kylepost);
                            }
                            esc3.SetNombreJugador(jugador.NombreJugador);
                            esc3.indiceTexto = 0;

                            while (window.isOpen() && endialogo)
                            {
                                while (window.pollEvent(event))
                                {
                                    if (event.type == sf::Event::Closed)
                                    {
                                        window.close();
                                    }

                                    if (event.type == sf::Event::KeyPressed)
                                    {
                                        switch (event.key.code)
                                        {
                                            case sf::Keyboard::Escape:
                                                pausado = true;
                                                break;

                                            case sf::Keyboard::Space:
                                                if (esc3.indiceTexto < esc3.dialogos.size() - 1)
                                                {
                                                    esc3.indiceTexto++;
                                                }
                                                else
                                                {
                                                    endialogo = false;
                                                    esc3.SetDialogos(esc3.entremedio);
                                                }
                                                break;
                                        }
                                    }

                                    if (pausado)
                                    {
                                        pausado = !pausita.handleEvent(event, window); // Manejar eventos de pausa
                                    }
                                }

                                if (!pausado)
                                {
                                    window.clear();
                                    esc3.Dibujar(window);
                                    esc3.ActualizarTexto(window);
                                    window.display();
                                }
                                else
                                {
                                    window.clear();
                                    pausita.draw(window);
                                    window.display();
                                }
                            }
                        }
                    }
                }
                else
                {
                    mapa.handleEvent(event, window, estados, musica);
                }
            }
        }

        window.clear();

        if (enSalon)
        {
            esc3.Dibujar(window);
            if (!endialogo)
            {
                botonMoverse.draw(window);
                cande.draw(window);
                kyle.draw(window);
            }
        }
        else
        {
            esc3.Dibujar(window);
            mapa.draw(window);
        }

        if (pausado)
        {
            pausita.draw(window);
        }

        window.display();
    }
}

void Buffet(sf::RenderWindow& window, DatosJugador& jugador, EstadosDialogos& estados, sf::Music& musica)
{
    jugador.ubicacionActual = "Buffet";
    ConstEscenas esc4(jugador);
    Mapa mapa(jugador);
    Pausa pausita;

    esc4.CargarFondo("res/Buffet.jpg", window);
    esc4.SetDialogos(esc4.entremedio);

    Boton botonMoverse(200, 900, 200, 50, "Moverse");
    BotonImagen tomi(1300, 150, 350, 700, "res/tomiboton.png");
    BotonImagen mingo(300, 200, 300, 650, "res/mingoboton.png");

    bool enBuffet = true;
    bool endialogo = false;
    bool pausado = false;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            {
                pausado = !pausado; // Cambiar el estado de pausa
            }

            if (pausado)
            {
                pausado = !pausita.handleEvent(event, window); // Manejar eventos de pausa
            }
            else
            {
                if (enBuffet)
                {
                    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
                    {
                        if (botonMoverse.MouseClick(window))
                        {
                            enBuffet = false;
                            mapa.setNombreJugador(jugador.NombreJugador);
                            mapa.setFondo();
                        }
                        else if (tomi.MouseClick(window))
                        {
                            std::cout << "tomi is talking" << std::endl;
                            endialogo = true;

                            if (!estados.habloTomi)
                            {
                                esc4.SetDialogos(esc4.tomdiag);
                                estados.habloTomi = true;
                                jugador.GuardarDatos("booleanos.dat", estados);
                            }
                            else
                            {
                                esc4.SetDialogos(esc4.tompost);
                            }
                            esc4.SetNombreJugador(jugador.NombreJugador);
                            esc4.indiceTexto = 0;

                            while (window.isOpen() && endialogo)
                            {
                                while (window.pollEvent(event))
                                {
                                    if (event.type == sf::Event::Closed)
                                    {
                                        window.close();
                                    }

                                    if (event.type == sf::Event::KeyPressed)
                                    {
                                        switch (event.key.code)
                                        {
                                            case sf::Keyboard::Escape:
                                                pausado = true;
                                                break;

                                            case sf::Keyboard::Space:
                                                if (esc4.indiceTexto < esc4.dialogos.size() - 1)
                                                {
                                                    esc4.indiceTexto++;
                                                }
                                                else
                                                {
                                                    endialogo = false;
                                                    esc4.SetDialogos(esc4.entremedio);
                                                }
                                                break;
                                        }
                                    }

                                    if (pausado)
                                    {
                                        pausado = !pausita.handleEvent(event, window); // Manejar eventos de pausa
                                    }
                                }

                                if (!pausado)
                                {
                                    window.clear();
                                    esc4.Dibujar(window);
                                    esc4.ActualizarTexto(window);
                                    window.display();
                                }
                                else
                                {
                                    window.clear();
                                    pausita.draw(window);
                                    window.display();
                                }
                            }
                        }
                        else if (mingo.MouseClick(window))
                        {
                            std::cout << "tocaste al mingolocho" << std::endl;
                            endialogo = true;

                            if (!estados.habloMingo)
                            {
                                esc4.SetDialogos(esc4.mingo);
                                estados.habloMingo = true;
                                jugador.GuardarDatos("booleanos.dat", estados);
                            }
                            else
                            {
                                esc4.SetDialogos(esc4.mingomad);
                            }
                            esc4.SetNombreJugador(jugador.NombreJugador);
                            esc4.indiceTexto = 0;

                            while (window.isOpen() && endialogo)
                            {
                                while (window.pollEvent(event))
                                {
                                    if (event.type == sf::Event::Closed)
                                    {
                                        window.close();
                                    }

                                    if (event.type == sf::Event::KeyPressed)
                                    {
                                        switch (event.key.code)
                                        {
                                            case sf::Keyboard::Escape:
                                                pausado = true;
                                                break;

                                            case sf::Keyboard::Space:
                                                if (esc4.indiceTexto < esc4.dialogos.size() - 1)
                                                {
                                                    esc4.indiceTexto++;
                                                }
                                                else
                                                {
                                                    endialogo = false;
                                                    esc4.SetDialogos(esc4.entremedio);
                                                }
                                                break;
                                        }
                                    }

                                    if (pausado)
                                    {
                                        pausado = !pausita.handleEvent(event, window); // Manejar eventos de pausa
                                    }
                                }

                                if (!pausado)
                                {
                                    window.clear();
                                    esc4.Dibujar(window);
                                    esc4.ActualizarTexto(window);
                                    window.display();
                                }
                                else
                                {
                                    window.clear();
                                    pausita.draw(window);
                                    window.display();
                                }
                            }
                        }
                    }
                }
                else
                {
                    mapa.handleEvent(event, window, estados, musica);
                }
            }
        }

        window.clear();

        if (enBuffet)
        {
            esc4.Dibujar(window);
            if (!endialogo)
            {
                botonMoverse.draw(window);
                tomi.draw(window);
                mingo.draw(window);
            }
        }
        else
        {
            esc4.Dibujar(window);
            mapa.draw(window);
        }

        if (pausado)
        {
            pausita.draw(window);
        }

        window.display();
    }
}

void Hall(sf::RenderWindow& window, DatosJugador& jugador, EstadosDialogos& estados, sf::Music& musica)
{
    jugador.ubicacionActual = "Hall";
    ConstEscenas esc5(jugador);
    Mapa mapa(jugador);
    Pausa pausita;

    esc5.CargarFondo("res/Hall.jpg", window);
    esc5.SetDialogos(esc5.entremedio);

    Boton botonMoverse(200, 900, 200, 50, "Moverse");
    BotonImagen aussen(920, 320, 100, 200, "res/aussenboton.png");
    BotonImagen wenner(300, 200, 300, 680, "res/wennerboton.png");

    bool enHall = true;
    bool endialogo = false;
    bool pausado = false;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            {
                pausado = !pausado; // Cambiar el estado de pausa
            }

            if (pausado)
            {
                pausado = !pausita.handleEvent(event, window); // Manejar eventos de pausa
            }
            else
            {
                if (enHall)
                {
                    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
                    {
                        if (botonMoverse.MouseClick(window))
                        {
                            enHall = false;
                            mapa.setNombreJugador(jugador.NombreJugador);
                            mapa.setFondo();
                        }
                        else if (aussen.MouseClick(window))
                        {
                            std::cout << "CIERREN LA BOCA AUSSEN HABLA" << std::endl;
                            endialogo = true;

                            if (!estados.habloAussen)
                            {
                                esc5.SetDialogos(esc5.aussendiag);
                                estados.habloAussen = true;
                                jugador.GuardarDatos("booleanos.dat", estados);
                            }
                            else
                            {
                                esc5.SetDialogos(esc5.aussenpost);
                            }
                            esc5.SetNombreJugador(jugador.NombreJugador);
                            esc5.indiceTexto = 0;

                            while (window.isOpen() && endialogo)
                            {
                                while (window.pollEvent(event))
                                {
                                    if (event.type == sf::Event::Closed)
                                    {
                                        window.close();
                                    }

                                    if (event.type == sf::Event::KeyPressed)
                                    {
                                        switch (event.key.code)
                                        {
                                            case sf::Keyboard::Escape:
                                                pausado = true;
                                                break;

                                            case sf::Keyboard::Space:
                                                if (esc5.indiceTexto < esc5.dialogos.size() - 1)
                                                {
                                                    esc5.indiceTexto++;
                                                }
                                                else
                                                {
                                                    endialogo = false;
                                                    esc5.SetDialogos(esc5.entremedio);
                                                }
                                                break;
                                        }
                                    }

                                    if (pausado)
                                    {
                                        pausado = !pausita.handleEvent(event, window); // Manejar eventos de pausa
                                    }
                                }

                                if (!pausado)
                                {
                                    window.clear();
                                    esc5.Dibujar(window);
                                    esc5.ActualizarTexto(window);
                                    window.display();
                                }
                                else
                                {
                                    window.clear();
                                    pausita.draw(window);
                                    window.display();
                                }
                            }
                        }
                        else if (wenner.MouseClick(window))
                        {
                            std::cout << "Wenner hablando" << std::endl;
                            endialogo = true;

                            if (!estados.habloWenner)
                            {
                                esc5.SetDialogos(esc5.wennerdiag);
                                estados.habloWenner = true;
                                jugador.GuardarDatos("booleanos.dat", estados);
                            }
                            else
                            {
                                esc5.SetDialogos(esc5.wennerpost);
                            }
                            esc5.SetNombreJugador(jugador.NombreJugador);
                            esc5.indiceTexto = 0;

                            while (window.isOpen() && endialogo)
                            {
                                while (window.pollEvent(event))
                                {
                                    if (event.type == sf::Event::Closed)
                                    {
                                        window.close();
                                    }

                                    if (event.type == sf::Event::KeyPressed)
                                    {
                                        switch (event.key.code)
                                        {
                                            case sf::Keyboard::Escape:
                                                pausado = true;
                                                break;

                                            case sf::Keyboard::Space:
                                                if (esc5.indiceTexto < esc5.dialogos.size() - 1)
                                                {
                                                    esc5.indiceTexto++;
                                                }
                                                else
                                                {
                                                    endialogo = false;
                                                    esc5.SetDialogos(esc5.entremedio);
                                                }
                                                break;
                                        }
                                    }

                                    if (pausado)
                                    {
                                        pausado = !pausita.handleEvent(event, window); // Manejar eventos de pausa
                                    }
                                }

                                if (!pausado)
                                {
                                    window.clear();
                                    esc5.Dibujar(window);
                                    esc5.ActualizarTexto(window);
                                    window.display();
                                }
                                else
                                {
                                    window.clear();
                                    pausita.draw(window);
                                    window.display();
                                }
                            }
                        }
                    }
                }
                else
                {
                    mapa.handleEvent(event, window, estados, musica);
                }
            }
        }

        window.clear();

        if (enHall)
        {
            esc5.Dibujar(window);
            if (!endialogo)
            {
                botonMoverse.draw(window);
                aussen.draw(window);
                wenner.draw(window);
            }
        }
        else
        {
            esc5.Dibujar(window);
            mapa.draw(window);
        }

        if (pausado)
        {
            pausita.draw(window);
        }

        window.display();
    }
}

void Final(sf::RenderWindow& window, DatosJugador& jugador)
{
    ConstEscenas escfinal(jugador);
    Pausa pausita;
    Boton botonCerrar(800, 600, 300, 80, "Empezar el proyecto");
    bool endialogo = false;
    bool pausado = false;

    sf::Music musicaFinal;

    if (!musicaFinal.openFromFile("musica/musicafinal.ogg")) {
      cout << "Error al cargar la música." <<endl;
    } else {
        musicaFinal.setLoop(true);
        musicaFinal.play();
    }

    if (jugador.puntosEze > jugador.puntosKyle)
    {
        escfinal.SetDialogos(escfinal.finalEze);
        std::cout << "Deberían haberse cargado correctamente los dialogos de Ezekiel." << std::endl;
    }
    else
    {
        escfinal.SetDialogos(escfinal.finalKyle);
        cout<<"Deberían haberse cargado bien los dialogos de Kyle."<<endl;
    }

    escfinal.SetNombreJugador(jugador.NombreJugador);
    escfinal.indiceTexto = 0;

    escfinal.CargarFondo("res/Laboratorio.png", window);

    endialogo = true;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (pausado)
            {
                pausado = !pausita.handleEvent(event, window);
                continue;
            }

            if (endialogo)
            {
                if (event.type == sf::Event::KeyPressed)
                {
                    switch (event.key.code)
                    {
                    case sf::Keyboard::Escape:
                        std::cout << "Pausando en Final... " << std::endl;
                        pausado = true;
                        break;

                    case sf::Keyboard::Space:
                        std::cout << "Dialogo avanzando en Final..." << std::endl;
                        if (escfinal.indiceTexto < escfinal.dialogos.size() - 1)
                        {
                            escfinal.indiceTexto++;
                        }
                        else
                        {
                            endialogo = false;
                        }
                        break;
                    }
                }
            }


            if (event.type == sf::Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == sf::Mouse::Left && escfinal.indiceTexto >= escfinal.dialogos.size() - 1)
                {
                    if (botonCerrar.MouseClick(window))
                    {
                        window.close();
                    }
                }
            }
        }

        window.clear();


        escfinal.CargarFondo("res/Laboratorio.png", window);


        if (endialogo)
        {
            escfinal.Dibujar(window);
            escfinal.ActualizarTexto(window);
        }

        if (!endialogo && escfinal.indiceTexto >= escfinal.dialogos.size() - 1)
        { escfinal.SetDialogos(escfinal.entremedio);
            escfinal.Dibujar(window);
            botonCerrar.draw(window);
        }

        window.display();
    }
}



#ifndef TEXTO_H_INCLUDED
#define TEXTO_H_INCLUDED
#include <iostream>
#include <windows.h>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Ventana.h"
#include "botones.h"

using namespace std;

extern vector<string> TextosPrim;

struct Dialogo {
    std::string texto;
    std::string rutaPersonaje;
    std::string rutaDoodle;
    float posXPersonaje;
    float posYPersonaje;
    float escalaXPersonaje;
    float escalaYPersonaje;
    float posXDoodle;
    float posYDoodle;
    bool mostrarPersonaje;
    bool mostrarDoodle;
    bool tieneOpciones;
    std::string opcion1;
    std::string opcion2;
    size_t siguienteTextoOpcion1;
    size_t siguienteTextoOpcion2;
    size_t siguienteTextoPrincipal;


    /*Dialogo(const std::string& texto,
            const std::string& rutaPersonaje,
            const std::string& rutaDoodle,
            float posXPersonaje, float posYPersonaje,
            float escalaXPersonaje, float escalaYPersonaje,
            float posXDoodle, float posYDoodle,
            bool mostrarPersonaje, bool mostrarDoodle, bool tieneOpciones,
            const std::string& opcion1 = "", const std::string& opcion2 = "",
            size_t siguienteTextoOpcion1 = 0, size_t siguienteTextoOpcion2 = 0)
        : texto(texto), rutaPersonaje(rutaPersonaje), rutaDoodle(rutaDoodle),
          posXPersonaje(posXPersonaje), posYPersonaje(posYPersonaje),
          escalaXPersonaje(escalaXPersonaje), escalaYPersonaje(escalaYPersonaje),
          posXDoodle(posXDoodle), posYDoodle(posYDoodle),
          mostrarPersonaje(mostrarPersonaje), mostrarDoodle(mostrarDoodle), tieneOpciones(tieneOpciones),
          opcion1(opcion1), opcion2(opcion2), siguienteTextoOpcion1(siguienteTextoOpcion1), siguienteTextoOpcion2(siguienteTextoOpcion2) {}
*/
};


#endif // TEXTO_H_INCLUDED

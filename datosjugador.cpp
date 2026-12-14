#include<iostream>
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
#include "datosjugador.h"
using namespace std;

void DatosJugador::datosenCero(){

puntosEze=0;
puntosKyle=0;
if(puntosEze==0&&puntosKyle==0){cout<<"si"<<endl;}
else{
 cout<<"nuh uh"<<endl;
}

}
void DatosJugador::GuardarDatos(const std::string& filename, const EstadosDialogos& estados) {
    std::ofstream file(filename, std::ios::binary);
    if (file.is_open()) {
        size_t nameLength = NombreJugador.size();
        file.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
        file.write(NombreJugador.c_str(), nameLength);
        file.write(reinterpret_cast<const char*>(&puntosEze), sizeof(puntosEze));
        file.write(reinterpret_cast<const char*>(&puntosKyle), sizeof(puntosKyle));
        file.write(reinterpret_cast<const char*>(&estados), sizeof(estados));

        size_t locationLength = ubicacionActual.size();
        file.write(reinterpret_cast<const char*>(&locationLength), sizeof(locationLength));
        file.write(ubicacionActual.c_str(), locationLength);

        file.close();
    } else {
        std::cout << "No se pudo abrir el archivo para guardar." << std::endl;
    }
}
void DatosJugador::CargarDatos(const std::string& filename, EstadosDialogos& estados) {
    std::ifstream file(filename, std::ios::binary);
    if (file.is_open()) {
        size_t nameLength;
        file.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength));
        NombreJugador.resize(nameLength);
        file.read(&NombreJugador[0], nameLength);
        file.read(reinterpret_cast<char*>(&puntosEze), sizeof(puntosEze));
        file.read(reinterpret_cast<char*>(&puntosKyle), sizeof(puntosKyle));
        file.read(reinterpret_cast<char*>(&estados), sizeof(estados));

        size_t locationLength;
        file.read(reinterpret_cast<char*>(&locationLength), sizeof(locationLength));
        ubicacionActual.resize(locationLength);
        file.read(&ubicacionActual[0], locationLength);

        file.close();
    } else {
        std::cout << "No se pudo abrir el archivo para cargar." << std::endl;
    }
}



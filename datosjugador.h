#ifndef DATOSJUGADOR_H_INCLUDED
#define DATOSJUGADOR_H_INCLUDED

struct EstadosDialogos {
    bool habloAussen = false;
    bool habloWenner = false;
    bool habloTomi = false;
    bool habloMingo = false;
    bool habloLun = false;
    bool habloeze= false;
    bool habloCande= false;
    bool habloKyle= false;
};
class DatosJugador
{
public:
 string NombreJugador;
 int puntosEze=0;
 int puntosKyle=0;
 string ubicacionActual;
 void SumarpuntosEze (){puntosEze++;}
 void SumarpuntosKyle (){puntosKyle++;}
 void datosenCero();
 void mostrarganador();
 void GuardarDatos (const string& filename, const EstadosDialogos& estados);
void CargarDatos (const string& filename, EstadosDialogos& estados);
private:
};



#endif // DATOSJUGADOR_H_INCLUDED

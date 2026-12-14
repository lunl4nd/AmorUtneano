#include <iostream>
#include <windows.h>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Ventana.h"
#include "botones.h"
#include "texto.h"
#include "escenas.h"
#include "menu.h"
///Vector de texto de la primera escena
vector<string> TextosPrim = {
    "{nombre}",
    "Estudiante de la Tecnicatura en Programación \nde la Universidad Tecnológica Nacional \nFacultad Regional General Pacheco.",
    "20 de agosto."
};
///Constructor de la Construcción de escenas, contiene las cosas que necesita para armar la escena
ConstEscenas:: ConstEscenas(DatosJugador& jugador)
: indiceTexto (0), terminoescena(false), mostrarPersonajeActual(false), mostrarDoodleActual(false),mostrandoOpciones(false),jugador(jugador) {

    if (!fuente.loadFromFile("fuentes/blank_place/blank_place.otf")) {
            std::cout << "Error al cargar la fuente" << std::endl;
        }
        textodialogo.setFont(fuente);
        textodialogo.setCharacterSize(24);
        textodialogo.setFillColor(sf::Color::White);
        textodialogo.setPosition(500, 900);

        fondotext.setPosition(0, 850);
        fondotext.setSize(sf::Vector2f(4000, 12000));
        fondotext.setFillColor(sf::Color::Black);
///Los vectores de dialogos, con la esctructura de struct dialogos
dialogos = {
    {"Bien chicos, necesito que para hoy vayan pensando con\n quién van a hacer el trabajo","res/neutralwenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
    {"Los equipos tienen que ser de dos integrantes y tienen que elegir entre un sistema\n gestor de datos y un juego.",
    "res/neutralwenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
    {"Eso es todo, vayan al recreo ahora que después seguimos viendo las cosas.",
     "res/neutralwenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true,true,false,"", "", 0, 0,0},
    {"Equipos de a dos personas... Me pregunto con quién puedo llegar a hacerlo...",
    "res/neutralwenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, false,false,false,"", "", 0, 0,0},
    {"{nombre}! Te fuiste a la Luna, entendes, porque Lun, Luna", "res/neutralwenner.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, false,true,false,"", "", 0, 0,0},
    {"¡Ay callate Ezekiel!", "res/neutralwenner.png",
    "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, false,true,false,"", "", 0, 0,0},
    {"¡Hey! ¡No me podes decir que no fue gracioso!", "res/ezehappy.png",
     "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true,true,false,"", "", 0, 0,0},
    {"Él es Ezekiel. Parece ser el tipo de persona extrovertida, que no le cuesta nada.\nAunque a veces puede ser medio tonto con algunas cosas",
    "res/ezehappy.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true,false,false,"", "", 0, 0,0},
    {"Por otro lado, está Lun, quien parece ser la artista \nde la clase vestida de futura programadora",
    "res/lunneutral.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true,false,false,"", "", 0, 0,0},
    {"¿Y al final vas a hacer equipo con Aussen, Lun?", "res/ezeneutral.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true,true,false,"", "", 0, 0,0},
    {"¿Eh? Ah, sí. Me pareció bueno lo que hizo en programación 1,\nentonces preferiría tenerlo de mi lado para mi proyecto. ¿Y vos?",
    "res/lunneutral.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true,true,false,"", "", 0, 0,0},
   {"Yo todavía no elegí con quién, tendría que ver. ¿Y vos, {nombre}?",
    "res/ezeneutral.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true, true, false,},
    {"Yo todavía no elegí con quién, tendría que ver. ¿Y vos, {nombre}?",
    "res/ezeneutral.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true, true, true,
    "Tendría que ver", "Lo voy a hacer por mi cuenta", 13, 16,0},
    {"¡Hacé equipo conmigo!",
    "res/ezehappy.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true,true,false,"", "", 0, 0},
    {"...",
    "res/ezetrueneutral.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true,true,false,"", "", 0, 0},
    {"Digo, si querés considerarlo, estoy abierto a esperar a que te decidas…",
    "res/ezeflustered.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true,true,false,"", "", 0, 0,18},
    {"¡Naaa, {nombre}! ¡Considerá a alguien por lo menos! Podría ser yo… ",
    "res/ezehappy.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true, true, false, "", "", 0, 0},
    {"Digo, podrías considerar trabajar conmigo, obviamente no te voy a forzar.",
    "res/ezeflustered.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true, true, false, "", "", 0, 0},
     {"...",
    "res/ezetrueneutral.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true, true, false, "", "", 0, 0},
    {"Pensalo nomás.",
    "res/ezeneutral.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, true, true, false, "", "", 0, 0},
     {"Y así sin más, Ezekiel se fue a otro lado del laboratorio.",
    "res/ezeneutral.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, false, false, false, "", "", 0, 0},
    {"(suspiro) En fin... Voy a ir a buscar algo para comer.",
    "res/ezeneutral.png", "res/edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870, false, false, false, "", "", 0, 0},
};

kyleintro = {
{"{nombre}, hola. ¿Tenés con quién trabajar ya?","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"No todavía, ni siquiera pensé en qué quiero hacer.","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,false,false,"", "", 0, 0,0},
{"Hm. Bueno, te la hago corta entonces. Yo pensaba hacer una base de\n datos, así que, si te parece bien, podés hacer equipo conmigo.\n Sólo avisame, ¿si?",
"res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Si, gracias por ofrecer, Kyle.","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,false,false,"", "", 0, 0,0},
{"Cuando terminó la conversación, Kyle simplemente se fue a una de las computadoras.","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,false,false,false,"", "", 0, 0,0},
{"A veces él me llama la atención. Es un chico reservado, pero que tiene la pinta de\n saber trabajar en equipo. En fin, sigo mi camino.", "res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,false,false,false,"", "", 0, 0,0},
};

entremedio={
{"","", "", 680, 20, 0.4f, 0.4f, 200, 870,false,false,false,"", "", 0, 0,0},

};

ezekieldiag={
{"¡{nombre}! Me alegro de que te acerques a sacarme una charlita","res/ezehappy.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Sabés, hace no mucho conseguí una pequeña changa con mi tía. Le hago de niñero para mi prima,\n Abigail.","res/ezeneutral.png", "res/Edoodle.png",
680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"No gano como para decir \"Wow voy a ser millonario\", pero algo es algo","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Con esa plata me quiero comprar piedras! Dicen que ayudan con las energías...","res/ezehappy.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Cosa que realmente necesito en casa...","res/ezetrueneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"¿Vos creés en las energías de las piedras?","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"¿Vos creés en las energías de las piedras?","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,true,
"Si, tengo un par en casa.", "No, no creo en eso en lo absoluto.", 7, 9,0},
{"¡¿En serio?! ¡Tenés que hablarme de eso! Quiero entender bien para qué sirve cada una","res/ezehappy.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Sería de gran ayuda si lo hicieras, {nombre}... Así pasamos tiempo juntos también.","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,11},
{"Ah... Bueno, está bien. Cada uno cree en lo que cree","res/ezetrueneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Tenías las vibras de saber, no sé por qué. Bueno, ya encontraremos\nalgo que tengamos en común para conocernos.","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Gracias por la charlita, {nombre}.","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
};

ezekielpost={
{"¿Necesitas algo más, {nombre}?","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"No, estoy bien, gracias Ezekiel.","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,false,false,"", "", 0, 0,0},
};

lundiag={
{"¿Hm? Ah, hola {nombre}. Justo andaba pensando en preguntarte algo","res/lunneutral.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Últimamente estoy pensando en jugar algo como para inspirarme. ","res/lunneutral.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Pensaba piratear algo, pero honestamente no sé qué. Tengo el humor para\nambas cosas, para un indie o un Triple A.","res/lunpensativo.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Por un lado los indie tienen más temas, pero los triple A tienen historias más largas","res/lunpensativo.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"¿Vos qué pensas, {nombre}?","res/lunpensativo.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"¿Vos qué pensas, {nombre}?","res/lunpensativo.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,true,"Prefiero triple A por las historias", "Prefiero indie por la variedad", 6, 8,0},
{"Puede ser. Tendría que probar algunos, ojalá que no me revienten la PC","res/lunneutral.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Creo tener uno que nunca pasé la primera parte, quizás cuando llegue a casa lo instale","res/lunneutral.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,10},
{"Claro, al haber variedad con los temas, quizás me ayuda\na saber bien qué quiero hacer para el proyecto","res/lunneutral.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"O quizás me lleve la sorpresa de jugar algo que me shockee a las 3 de la mañana","res/lunpensativo.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Gracias, {nombre}.","res/lunhappy.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
};

lunpost={
{"Gracias {nombre} por la decisión. Hoy a la noche me encargo.","res/lunhappy.png", "res/Ldoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
};

candiag={
{"Ella es Cande. Formamos una amistad el cuatrimestre pasado. Siempre sabe cómo\nhablar de lo que siente o lo que siento.","res/canneutral.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,false,false,"", "", 0, 0,0},
{"Hola corazón, ¿cómo estás? ¿Venís bien con la idea para progra 2?","res/canneutral.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Todavía no tengo compañero. Ni siquiera sé qué quiero hacer en realidad.","res/canneutral.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,false,false,"", "", 0, 0,0},
{"Bueno, está bien. Ya encontrarás compañero.","res/canneutral.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Lo que sí, a Kyle lo encuentro mucho más callado y serio. No se siente como si fuera él.","res/canworried.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"No creo que sea mi imaginación, pero, ¿vos lo ves así también?","res/canworried.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"No creo que sea mi imaginación, pero, ¿vos lo ves así también?","res/canworried.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,true,
"Nah, solamente sos vos.", "Sí, y me preocupa.", 7, 9,0},
{"¿En serio? Bueno, supongo que ya se le pasará","res/canneutral.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"A lo mejor es un mal día para él.","res/canneutral.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,11},
{"A mí también. Bueno, ya hablaré con él para ver cómo está.\nCualquier cosa hablale vos también, {nombre}","res/canworried.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Ya se sentirá mejor.","res/canworried.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Bueno, voy a volver a ver el diagrama.","res/canneutral.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0}
};

canpost={
{"¡Suerte con el trabajo, {nombre}!","res/canneutral.png", "res/cdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0}
};

kylediag={
{"Hola Kyle, ¿Cómo andás?","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,false,false,"", "", 0, 0,0},
{"¿Hm? Ah, hola {nombre}. Estoy bien, como siempre.","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Estaba pensando en la base de datos. En qué podría, o podríamos, hacer.","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"...","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"{nombre}... ¿Alguna vez sentiste como que estás estancado?\n¿Como si todos los días fueran iguales? ","res/kyleworried.png", "res/Kdoodle.png",
680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"{nombre}... ¿Alguna vez sentiste como que estás estancado?\n¿Como si todos los días fueran iguales? ","res/kyleworried.png", "res/Kdoodle.png",
680, 20, 0.4f, 0.4f, 200, 870,true,true,true,"No, ¿Por qué?", "Si, me he sentido así", 6, 8,0},
{"Ah. Bueno, supongo que ya se me pasará. Es una pequeña etapa.","res/kyleneutral.png", "res/Kdoodle.png",
680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"O eso espero.","res/kyleworried.png", "res/Kdoodle.png",
680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,11},
{"¿Te has estado sintiendo así?","res/kyleworried.png", "res/Kdoodle.png",
680, 20, 0.4f, 0.4f, 200, 870,true,false,false,"", "", 0, 0,0},
{"Más o menos, pero... me siento mejor ahora que sé que no soy el único.","res/kyleworried.png", "res/Kdoodle.png",
680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Gracias, {nombre}. De verdad.","res/kylehappy.png", "res/Kdoodle.png",
680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0, },
{"Suerte en lo que tenías que hacer.","res/kyleneutral.png", "res/Kdoodle.png",
680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},

};

kylepost={
{"Acordate que el profe nos dijo que en un rato teníamos que volver.","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
};

tomdiag={
{"¡{nombre}! {nombre}, menos mal que apareciste.","res/tuworried.png", "res/tdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Este es Tomi, es un compañero mío de programación. Fue rápido en formar equipo y va a hacer\n un juego de pesca.",
"res/tuworried.png", "res/tdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,false,false,"", "", 0, 0,0},
{"Necesito tu ayuda, {nombre}. Me voy a juntar con una amiga, y quiero comprarle algo. ","res/tworried.png", "res/tdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"No estoy muy seguro de qué, tengo pensadas dos cosas: gomitas dulces o ácidas","res/tworried.png", "res/tdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"¿Vos qué pensas? ¿Cuáles debería elegir?","res/tworried.png", "res/tdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"¿Vos qué pensas? ¿Cuáles debería elegir?","res/tworried.png", "res/tdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,true,"Dulces", "Ácidas", 6, 7,0},
{"Puede ser dulces, me parece buena opción. Gracias {nombre} ","res/tneutral.png", "res/tdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,8},
{"Me parece buena opción las gomitas ácidas. Gracias, {nombre} ","res/tneutral.png", "res/tdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Ahora me voy a ir al VEA a comprarlas.","res/tneutral.png", "res/tdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
};

tompost={

{"Gracias por la decisión de nuevo, {nombre}. ","res/tneutral.png", "res/tdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
};

mingo={
{"¡Si tenés hambre, tenés que ir a hacerte algo vos! ¡No hay NADA en\nel buffet!","res/mingo.png", "res/mdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"¡Yo ni siquiera trabajo acá! ¡Soy estudiante también!","res/mingo.png", "res/mdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
};

mingomad={
{"¡¡¡Pero te dije que no hay nada!!! ¡¡¡Cocinate vos!!!","res/mingo.png", "res/mdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
};

aussendiag={
{"Este es Aussen. Es compañero mío de programación 2, lo noto pensativo.","res/auxpensativo.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,false,false,"", "", 0, 0,0},
{"Ah Buenas {nombre}, No noté que estabas acá, disculpá. Andaba en otra.","res/auxneutral.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Tenía que hacerle un par de cosas al auto, pensaba en arreglar una falla que \ntengo con el gnc.",
"res/auxneutral.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Los autos viejos aguantan mas, y los nuevos tienen cosas que se estropean facilmente","res/auxpensativo.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"No sé. Es algo que me gusta. Honestamente, me gusta mucho el Chevrolet Classic para auto diario.",
"res/auxpensativo.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"¿A vos cuáles te gustan más?","res/auxneutral.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"¿A vos cuáles te gustan más?","res/auxneutral.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,true,"Los autos nuevos", "Los autos viejos", 7, 9,0},
{"¿Los autos nuevos? Sí, tienen buenos motores, los caros, tipo BMW o Mercedes. \nPero los comunes viven yendo al mecánico después de unos 100-150 mil kilometros...",
"res/auxpensativo.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,11},
{"Siguen siendo una buena opción igual, la alternativa barata jajaja.","res/auxneutral.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Tienen buenos diseños, y te das cuenta cuando los ves en marcha\n que fueron hechos para que duren.",
"res/auxpensativo.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Buena decisión, a decir verdad.","res/auxpensativo.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Bueno, me voy a ir a comprar. Nos vemos.","res/auxneutral.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
};

aussenpost={

{"¿Qué medida era la llave de los purgadores traseros del Corsa? ¿ 10, o 8 milimetros?","res/auxpensativo.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Aussen parece estar ya muy absorto en sus pensamientos. Mejor no lo molesto","res/auxpensativo.png", "res/auxdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,false,false,"", "", 0, 0,0},
};

wennerdiag={
{"Hola, {nombre}. ¿Cómo estás hoy?","res/neutralwenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Justo estaba hablando con unos alumnos sobre Cuarteto de Nos.","res/neutralwenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Curiosamente, algunos de ellos decían que no les gusta mucho la banda, mientras que otros son grandes fans.\nEs interesante ver cómo sus canciones pueden generar opiniones tan divididas.",
"res/neutralwenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"¿Te gusta Cuarteto de Nos?","res/neutralwenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"¿Te gusta Cuarteto de Nos?","res/neutralwenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,true,"No es de mi onda", "Si, me gusta", 5, 6,0},
{"Cada uno con sus opiniones, claro. La música es algo muy personal.\n Es interesante cómo diferentes estilos pueden resonar de manera tan distinta con cada persona",
"res/neutralwenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,7},
{"A mí también me encantan. Una de mis canciones favoritas es \n‘Yendo a la casa de Damián’. Tiene una letra muy ingeniosa y un ritmo genial.",
"res/happywenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Bueno, {nombre}, fue un placer hablar con vos contigo. Nos vemos después del recreo","res/neutralwenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
};

wennerpost={
{"Aprovechá el recreo para comprarte algo para comer.","res/neutralwenner.png", "res/wdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
};

finalEze={
{"Luego de haber ido a pensar, ya sé con quién quiero estar.","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,false,false,false,"", "", 0, 0,0},
{"Y ese alguien es...","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,false,false,false,"", "", 0, 0,0},
{"Ezekiel.","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,false,false,"", "", 0, 0,0},
{"¿Hm? ¿Me llamaste, {nombre}?","res/ezetrueneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Si. Pensé en tu oferta, de hacer el juego para el proyecto.","res/ezetrueneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,false,false,"", "",
 0, 0,0},
{"Quiero hacerlo con vos.","res/ezetrueneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,false,false,"", "", 0, 0,0},
{"...¿Eh?","res/ezetrueneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"¿EN SERIO?","res/ezehappy.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Gracias, gracias, gracias {nombre}. De verdad que no te voy a defraudar.","res/ezehappy.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,
false,"", "", 0, 0,0},
{"Es lo que menos querría en el mundo.","res/ezeflustered.png", "res/Edoodle.png",
680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
{"Te prometo que vamos a hacer el mejor juego que hayan visto en esta materia","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Vos confiá en mí. Confiá en nosotros.","res/ezeneutral.png", "res/Edoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,true,true,false,"", "", 0, 0,0},
};

finalKyle={

{"Luego de haber ido a pensar, ya sé con quién quiero estar.","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
false,false,false,"", "", 0, 0,0},
{"Y ese alguien es...","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
false,false,false,"", "", 0, 0,0},
{"Kyle.","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,false,false,"", "", 0, 0,0},
{"¿Qué pasa?","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Quiero hacer la base de datos con vos.","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,false,false,"", "", 0, 0,0},
{"Hm.","res/kyleneutral.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Gracias por la oportunidad.","res/kylehappy.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Podés confiar en que hiciste una buena elección, gracias.","res/kylehappy.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
{"Estaba pensando en hacer una base de datos de una red social. ¿Te parece bien?","res/kylehappy.png", "res/Kdoodle.png", 680, 20, 0.4f, 0.4f, 200, 870,
true,true,false,"", "", 0, 0,0},
};
}





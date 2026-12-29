#ifndef INC_JUEGO_H_
#define INC_JUEGO_H_

/* Estados principales de la máquina de estados del juego Buzz */
typedef enum
{
    ESTADO_INICIO,                // Inicialización del juego

    ESTADO_ESPERANDO_JUGADORES,   // Registro de jugadores mediante BUZZ

    ESTADO_SELECCION_DIFICULTAD, // Selección de dificultad con potenciómetro

    ESTADO_CARGAR_PREGUNTA,      // Cargar una pregunta y preparar su temporizador

    ESTADO_PREGUNTA_NORMAL,      // Respuestas simultáneas de los jugadores

    ESTADO_PREGUNTA_RAPIDA,      // Gestión de BUZZ y posibles rebotes

    ESTADO_CALCULAR_PUNTOS,      // Actualización de puntuaciones

    ESTADO_MOSTRAR_RESULTADO,    // Mostrar aciertos y errores

    ESTADO_MOSTRAR_PUNTUACIONES, // Mostrar clasificación provisional

    ESTADO_FIN_PARTIDA           // Mostrar ganador y finalizar partida

} estado_juego_t;

#endif /* INC_JUEGO_H_ */

/* Estado actual del juego, definido en juego.c */
extern estado_juego_t estado_actual;

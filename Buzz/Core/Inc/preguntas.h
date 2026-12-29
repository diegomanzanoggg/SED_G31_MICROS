/*
 * preguntas.h
 *
 *  Created on: 6 dic 2026
 *      Author: alexv
 */

#ifndef INC_PREGUNTAS_H_
#define INC_PREGUNTAS_H_

#include <stdint.h>

/* Estructura que almacena toda la información de una pregunta */
typedef struct
{
    uint8_t nivel;          // 1=Facil, 2=Media, 3=Dificil

    char pregunta[100];     // Texto de la pregunta

    char respuestaA[50];    // Opcion A
    char respuestaB[50];    // Opcion B
    char respuestaC[50];    // Opcion C
    char respuestaD[50];    // Opcion D

    uint8_t correcta;       // 1=A, 2=B, 3=C, 4=D

} pregunta_t;

/* Banco de preguntas disponible */
extern const pregunta_t preguntas[];

/* Numero total de preguntas almacenadas */
extern const uint32_t NUM_PREGUNTAS;

/* funcion para la seleccion de preguntas */
uint32_t Preguntas_Seleccionar(uint32_t *seleccion, uint32_t cantidad, uint8_t nivel);

#endif /* INC_PREGUNTAS_H_ */

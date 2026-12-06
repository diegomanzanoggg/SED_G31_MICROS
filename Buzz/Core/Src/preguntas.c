/*
 * preguntas.c
 *
 *  Created on: 6 dic 2026
 *      Author: alexv
 */


#include "preguntas.h"

/* Banco de preguntas, de momento contiene preguntas de prueba*/
pregunta_t preguntas[] =
{
    {
        1,
        "¿Cual es la capital de Espana?",
        "Paris",
        "Madrid",
        "Roma",
        "Berlin",
        2
    },

    {
        1,
        "¿Cuanto es 2+2?",
        "3",
        "4",
        "5",
        "6",
        2
    }
};

/* Numero total de preguntas almacenadas actualmente */
const uint32_t NUM_PREGUNTAS =
        sizeof(preguntas) / sizeof(preguntas[0]);

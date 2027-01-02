/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include <stdio.h>
#include "preguntas.h" //fichero del formato de preguntas
#include "juego.h"  // Definición de los estados de la máquina del juego

//PARA MOSTRAR EN CONSOLA DURANTE LAS PRUEBAS ------BORRAR DESPUES----
int __io_putchar(int ch)
{
	ITM_SendChar((uint32_t)ch);
	return ch;
}
// PARA MOSTRAR EN CONSOLA DURANTE LAS PRUEBAS -------BORRAR DESPUES-----

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* Tiempo máximo para responder una pregunta */
#define TIEMPO_MAX_RESPUESTA 10000U

/* Tiempo durante el que se muestra la respuesta correcta */
#define TIEMPO_MOSTRAR_RESULTADO 5000U

/* Tiempo durante el que se muestran las puntuaciones */
#define TIEMPO_MOSTRAR_PUNTUACIONES 5000U

/*preguntas por partida */
#define PREGUNTAS_POR_PARTIDA 5U

/*definiciones para el nivel de dificultad en la partida*/
#define NIVEL_FACIL 1U
#define NIVEL_MEDIO 2U
#define NIVEL_DIFICIL 3U



/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* Almacena la pregunta que se está utilizando actualmente.
 * Su contenido se cargará desde el banco de preguntas*/
pregunta_t pregunta_actual;

uint32_t indice_pregunta = 0;
uint32_t seleccion_preguntas[PREGUNTAS_POR_PARTIDA];
uint32_t total_preguntas_partida = 0;
uint32_t tiempo_inicio_resultado = 0;
uint32_t tiempo_inicio_puntuaciones = 0;

/* Respuestas seleccionadas por cada jugador.
 * 0 = Sin responder.
 * 1 = A, 2 = B, 3 = C, 4 = D.
 */
uint8_t respuesta_j1 = 0;
uint8_t respuesta_j2 = 0;

/* Instante en el que comienza la pregunta, en milisegundos */
uint32_t tiempo_inicio = 0;

/* Tiempo que tarda cada jugador en responder, en milisegundos */
uint32_t tiempo_respuesta_j1 = 0;

uint32_t tiempo_respuesta_j2 = 0;

/* Indica qué jugador ha respondido primero.
 * 0 = Ninguno, 1 = Jugador 1, 2 = Jugador 2 */
uint8_t primer_jugador = 0;

/* Indica si la pregunta sigue activa.
 * 1 = Se aceptan respuestas.
 * 0 = La pregunta ha terminado.
 */
uint8_t pregunta_activa = 1;

/* Puntuación acumulada de cada jugador durante la partida*/
int16_t puntos_j1 = 0;
int16_t puntos_j2 = 0;

/* Controla que la respuesta correcta se imprima una sola vez */
uint8_t mostrar_resultado_pendiente = 0;

/* Controla que las puntuaciones se impriman una sola vez */
uint8_t mostrar_puntuaciones_pendiente = 0;

/* Indica qué jugadores se han registrado. 0 = No registrado. 1 = Registrado.*/
uint8_t jugador_activo[2] = {0, 0};

/* Número de jugadores registrados */
uint8_t num_jugadores = 0;

/* Control para mostrar el mensaje inicial una sola vez */
uint8_t mensaje_registro_pendiente = 1;

/*Variables para preguntas BUZZ*/
/* Jugador que ha ganado el turno en una pregunta rápida.
 * 0 = Ninguno.
 * 1 = Jugador 1.
 * 2 = Jugador 2.
 */
volatile uint8_t jugador_buzz = 0;

/* Indica si está permitido pulsar BUZZ.
 * 0 = BUZZ deshabilitado.
 * 1 = BUZZ habilitado.
 */
volatile uint8_t buzz_habilitado = 0;

/* Jugadores excluidos de los rebotes por haber fallado. Se reservan tres posiciones para la versión definitiva.
 */
uint8_t jugador_excluido[3] = {0, 0, 0};

/* Instante de inicio de la ventana de respuesta rápida */
uint32_t tiempo_inicio_buzz = 0;

/* Indica si hay que inicializar una nueva ventana BUZZ. También servirá para reiniciar el tiempo durante los rebotes.
 */
uint8_t iniciar_ventana_buzz = 1;
/* Respuesta del jugador que ha ganado el turno BUZZ.
 * 0 = Sin responder, 1=A, 2=B, 3=C, 4=D.
 */
uint8_t respuesta_rapida = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */

  /* Registrar el instante en el que comienza la pregunta
  tiempo_inicio = HAL_GetTick();*/

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
while (1)
{
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

      /* Máquina de estados principal del juego */
      switch (estado_actual)
      {
          /* =====================================================
           * ESTADO INICIO
           * ===================================================== */
      	  case ESTADO_INICIO:

			  /* Reiniciar variables de la partida */
				  indice_pregunta = 0;
				  puntos_j1 = 0;
				  puntos_j2 = 0;

			  /* Reiniciar registro de jugadores */
				  jugador_activo[0] = 0;
				  jugador_activo[1] = 0;
				  num_jugadores = 0;

				  mensaje_registro_pendiente = 1;

			  /* Pasar al registro de jugadores */
				  estado_actual = ESTADO_ESPERANDO_JUGADORES;

          break;

      	case ESTADO_ESPERANDO_JUGADORES:

      	    /* Mostrar instrucciones una sola vez */
      	    if (mensaje_registro_pendiente == 1)
      	    {
      	        printf("\r\nREGISTRO DE JUGADORES\r\n");
      	        printf("Pulsa BUZZ para unirte.\r\n");
      	        printf("Pulsa USER para comenzar.\r\n");

      	        fflush(stdout);
      	        mensaje_registro_pendiente = 0;
      	    }

      	    /* Registrar jugador 1 mediante su botón BUZZ */
      	    if ((jugador_activo[0] == 0) &&
      	        (HAL_GPIO_ReadPin(BUZZ_J1_GPIO_Port, BUZZ_J1_Pin) == GPIO_PIN_RESET))
      	    {
      	        jugador_activo[0] = 1;
      	        num_jugadores++;

      	        printf("Jugador 1 registrado\r\n");
      	        fflush(stdout);
      	    }

      	    /* Registrar jugador 2 mediante su botón BUZZ */
      	    if ((jugador_activo[1] == 0) &&
      	        (HAL_GPIO_ReadPin(BUZZ_J2_GPIO_Port, BUZZ_J2_Pin) == GPIO_PIN_RESET))
      	    {
      	        jugador_activo[1] = 1;
      	        num_jugadores++;

      	        printf("Jugador 2 registrado\r\n");
      	        fflush(stdout);
      	    }

      	    /* USER confirma el inicio si existe al menos un jugador */
      	    if ((num_jugadores > 0) &&
      	        (HAL_GPIO_ReadPin(BTN_USER_OK_GPIO_Port, BTN_USER_OK_Pin) == GPIO_PIN_SET))
      	    {
      	        /* Seleccionar preguntas para la partida */
      	        total_preguntas_partida = Preguntas_Seleccionar(
      	            seleccion_preguntas,
      	            PREGUNTAS_POR_PARTIDA,
      	            NIVEL_FACIL);

      	        if (total_preguntas_partida > 0U)
      	        {
      	            estado_actual = ESTADO_CARGAR_PREGUNTA;
      	        }
      	        else
      	        {
      	            estado_actual = ESTADO_FIN_PARTIDA;
      	        }
      	    }

      	    break;

          /* =====================================================
           * ESTADO PREGUNTA NORMAL
           * ===================================================== */
          case ESTADO_PREGUNTA_NORMAL:

              /* Comprobar si se ha agotado el tiempo de respuesta */
              if ((HAL_GetTick() - tiempo_inicio) >= TIEMPO_MAX_RESPUESTA)
              {
                  pregunta_activa = 0;
              }

              /* ---------------------------------------------
               * LECTURA DEL JUGADOR 1
               * --------------------------------------------- */

              /* Leer las respuestas del jugador 1 únicamente si está registrado, todavía no ha respondido y la pregunta sigue activa.
               */
              if ((jugador_activo[0] == 1) &&
                  (respuesta_j1 == 0) &&
                  (pregunta_activa == 1))
              {
                  if (HAL_GPIO_ReadPin(RESP_A_J1_GPIO_Port, RESP_A_J1_Pin) == GPIO_PIN_RESET)
                  {
                      respuesta_j1 = 1;
                  }
                  else if (HAL_GPIO_ReadPin(RESP_B_J1_GPIO_Port, RESP_B_J1_Pin) == GPIO_PIN_RESET)
                  {
                      respuesta_j1 = 2;
                  }
                  else if (HAL_GPIO_ReadPin(RESP_C_J1_GPIO_Port, RESP_C_J1_Pin) == GPIO_PIN_RESET)
                  {
                      respuesta_j1 = 3;
                  }
                  else if (HAL_GPIO_ReadPin(RESP_D_J1_GPIO_Port, RESP_D_J1_Pin) == GPIO_PIN_RESET)
                  {
                      respuesta_j1 = 4;
                  }

                  /* Registrar el tiempo de respuesta del jugador 1 */
                  if (respuesta_j1 != 0)
                  {
                      tiempo_respuesta_j1 = HAL_GetTick() - tiempo_inicio;
                  }
              }

              /* ---------------------------------------------
               * LECTURA DEL JUGADOR 2
               * --------------------------------------------- */

              /* Leer las respuestas del jugador 2 únicamente si está registrado, todavía no ha respondido y la pregunta sigue activa.
               */
              if ((jugador_activo[1] == 1) &&
                  (respuesta_j2 == 0) &&
                  (pregunta_activa == 1))
              {
                  if (HAL_GPIO_ReadPin(RESP_A_J2_GPIO_Port, RESP_A_J2_Pin) == GPIO_PIN_RESET)
                  {
                      respuesta_j2 = 1;
                  }
                  else if (HAL_GPIO_ReadPin(RESP_B_J2_GPIO_Port, RESP_B_J2_Pin) == GPIO_PIN_RESET)
                  {
                      respuesta_j2 = 2;
                  }
                  else if (HAL_GPIO_ReadPin(RESP_C_J2_GPIO_Port, RESP_C_J2_Pin) == GPIO_PIN_RESET)
                  {
                      respuesta_j2 = 3;
                  }
                  else if (HAL_GPIO_ReadPin(RESP_D_J2_GPIO_Port, RESP_D_J2_Pin) == GPIO_PIN_RESET)
                  {
                      respuesta_j2 = 4;
                  }

                  /* Registrar el tiempo de respuesta del jugador 2 */
                  if (respuesta_j2 != 0)
                  {
                      tiempo_respuesta_j2 = HAL_GetTick() - tiempo_inicio;
                  }
              }

              /* ---------------------------------------------
               * FINALIZACIÓN DE LA PREGUNTA
               * --------------------------------------------- */

              /* Finalizar cuando todos los jugadores registrados hayan respondido.
               * Los jugadores no registrados no se tienen en cuenta.
               */
              if (((jugador_activo[0] == 0) || (respuesta_j1 != 0)) &&
                  ((jugador_activo[1] == 0) || (respuesta_j2 != 0)))
              {
                  pregunta_activa = 0;
              }

              /* Determinar qué jugador ha respondido primero */
              if ((respuesta_j1 != 0) && (respuesta_j2 != 0))
              {
                  if (tiempo_respuesta_j1 < tiempo_respuesta_j2)
                  {
                      primer_jugador = 1;
                  }
                  else if (tiempo_respuesta_j2 < tiempo_respuesta_j1)
                  {
                      primer_jugador = 2;
                  }
                  else
                  {
                      /* Empate en el tiempo de respuesta */
                      primer_jugador = 0;
                  }
              }

              /* ---------------------------------------------
               * COMPROBACIÓN DE RESPUESTAS
               * --------------------------------------------- */

              /* Comprobar la respuesta del jugador 1 */
              if (respuesta_j1 != 0)
              {
                  if (respuesta_j1 == pregunta_actual.correcta)
                  {
                      HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, GPIO_PIN_SET);
                  }
                  else
                  {
                      HAL_GPIO_WritePin(LED_ROJO_GPIO_Port, LED_ROJO_Pin, GPIO_PIN_SET);
                  }
              }

              /* Comprobar la respuesta del jugador 2 */
              if (respuesta_j2 != 0)
              {
                  if (respuesta_j2 == pregunta_actual.correcta)
                  {
                      HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, GPIO_PIN_SET);
                  }
                  else
                  {
                      HAL_GPIO_WritePin(LED_ROJO_GPIO_Port, LED_ROJO_Pin, GPIO_PIN_SET);
                  }
              }

              /* Cuando termina la pregunta, pasar al siguiente estado */
              if (pregunta_activa == 0)
              {
                  estado_actual = ESTADO_CALCULAR_PUNTOS;
              }

              break;


          /* =====================================================
           * ESTADO CALCULAR PUNTOS
           * ===================================================== */
          case ESTADO_CALCULAR_PUNTOS:

              /* Comprobar si cada jugador está registrado y ha acertado */
              uint8_t acierto_j1 = (jugador_activo[0] == 1) &&
                                   (respuesta_j1 != 0) &&
                                   (respuesta_j1 == pregunta_actual.correcta);

              uint8_t acierto_j2 = (jugador_activo[1] == 1) &&
                                   (respuesta_j2 != 0) &&
                                   (respuesta_j2 == pregunta_actual.correcta);

              /* Si ambos aciertan, asignar puntos según el tiempo */
              if (acierto_j1 && acierto_j2)
              {
                  if (tiempo_respuesta_j1 < tiempo_respuesta_j2)
                  {
                      puntos_j1 += 3;
                      puntos_j2 += 2;
                  }
                  else if (tiempo_respuesta_j2 < tiempo_respuesta_j1)
                  {
                      puntos_j1 += 2;
                      puntos_j2 += 3;
                  }
                  else
                  {
                      /* Empate: ambos reciben 3 puntos */
                      puntos_j1 += 3;
                      puntos_j2 += 3;
                  }
              }
              else if (acierto_j1)
              {
                  /* Solo J1 ha acertado */
                  puntos_j1 += 3;
              }
              else if (acierto_j2)
              {
                  /* Solo J2 ha acertado */
                  puntos_j2 += 3;
              }

              /* Registrar el inicio de la visualización del resultado */
              tiempo_inicio_resultado = HAL_GetTick();

              /* Preparar la impresión de la respuesta correcta */
              mostrar_resultado_pendiente = 1;

              /* Pasar al estado de mostrar resultado */
              estado_actual = ESTADO_MOSTRAR_RESULTADO;

              break;

          case ESTADO_CARGAR_PREGUNTA:
        	  pregunta_actual = preguntas[seleccion_preguntas[indice_pregunta]];

        	  // PARA VER LAS PREGUNTAS Y RESPUESTAS POR CONSOLA ----BORRAR DESPUES---
        	  printf("\r\nPregunta %lu\r\n", (unsigned long)(indice_pregunta + 1U));
        	  printf("%s\r\n", pregunta_actual.pregunta);
        	  printf("A) %s\r\n", pregunta_actual.respuestaA);
        	  printf("B) %s\r\n", pregunta_actual.respuestaB);
        	  printf("C) %s\r\n", pregunta_actual.respuestaC);
        	  printf("D) %s\r\n", pregunta_actual.respuestaD);
        	  fflush(stdout);
        	  // PARA VER LAS PREGUNTAS Y RESPUESTAS POR CONSOLA ------BORRAR DESPUES----

        	  respuesta_j1 = 0;
        	  respuesta_j2 = 0;
        	  tiempo_respuesta_j1 = 0;
        	  tiempo_respuesta_j2 = 0;
        	  primer_jugador = 0;
        	  pregunta_activa = 1;

        	  // reinicio de los leds de la placa al cargar una pregunta
        	  HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, GPIO_PIN_RESET);
        	  HAL_GPIO_WritePin(LED_ROJO_GPIO_Port, LED_ROJO_Pin, GPIO_PIN_RESET);

        	  /* Registrar el inicio de la pregunta */
        	  tiempo_inicio = HAL_GetTick();

        	  /* Prueba temporal: la primera pregunta será rápida */
        	  if (indice_pregunta == 0)
        	  {
        	      /* Preparar la ventana BUZZ */
        	      iniciar_ventana_buzz = 1;

        	      estado_actual = ESTADO_PREGUNTA_RAPIDA;
        	  }
        	  else
        	  {
        	      /* El resto de preguntas serán normales */
        	      estado_actual = ESTADO_PREGUNTA_NORMAL;
        	  }

        	  break;

          case ESTADO_MOSTRAR_RESULTADO:

              /* Mostrar la respuesta correcta una sola vez al entrar en este estado, durante los primeros instantes.
               */
              if (mostrar_resultado_pendiente == 1)
              {
                  printf("\r\nRESPUESTA CORRECTA\r\n");

                  /* Identificar la opción correcta de la pregunta actual */
                  switch (pregunta_actual.correcta)
                  {
                      case 1:
                          printf("A) %s\r\n", pregunta_actual.respuestaA);
                          break;

                      case 2:
                          printf("B) %s\r\n", pregunta_actual.respuestaB);
                          break;

                      case 3:
                          printf("C) %s\r\n", pregunta_actual.respuestaC);
                          break;

                      case 4:
                          printf("D) %s\r\n", pregunta_actual.respuestaD);
                          break;

                      default:
                          printf("Respuesta no disponible\r\n");
                          break;
                  }

                  fflush(stdout);

                  /* Evitar imprimir repetidamente en cada vuelta del while */
                  mostrar_resultado_pendiente = 0;
              }

              /* Mantener el resultado durante 5 segundos */
              if ((HAL_GetTick() - tiempo_inicio_resultado) >= TIEMPO_MOSTRAR_RESULTADO)
              {
                  /* Apagar los LEDs de resultado */
                  HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, GPIO_PIN_RESET);
                  HAL_GPIO_WritePin(LED_ROJO_GPIO_Port, LED_ROJO_Pin, GPIO_PIN_RESET);

                  /* Preparar la visualización de puntuaciones */
                  tiempo_inicio_puntuaciones = HAL_GetTick();
                  mostrar_puntuaciones_pendiente = 1;

                  estado_actual = ESTADO_MOSTRAR_PUNTUACIONES;
              }

              break;

          case ESTADO_MOSTRAR_PUNTUACIONES:

              /* Mostrar las puntuaciones una sola vez */
              if (mostrar_puntuaciones_pendiente == 1)
              {
                  printf("\r\nPUNTUACIONES ACUMULADAS\r\n");
                  printf("Jugador 1: %d puntos\r\n", puntos_j1);
                  printf("Jugador 2: %d puntos\r\n", puntos_j2);

                  fflush(stdout);

                  /* Evitar repetir el mensaje continuamente */
                  mostrar_puntuaciones_pendiente = 0;
              }

              /* Mantener las puntuaciones durante 5 segundos */
              if ((HAL_GetTick() - tiempo_inicio_puntuaciones) >= TIEMPO_MOSTRAR_PUNTUACIONES)
              {
                  /* Comprobar si quedan preguntas en la partida */
                  if (indice_pregunta + 1U < total_preguntas_partida)
                  {
                      /* Avanzar a la siguiente pregunta */
                      indice_pregunta++;

                      estado_actual = ESTADO_CARGAR_PREGUNTA;
                  }
                  else
                  {
                      /* Finalizar la partida */
                      estado_actual = ESTADO_FIN_PARTIDA;
                  }
              }

              break;

          case ESTADO_PREGUNTA_RAPIDA:

              /* Inicializar la ventana BUZZ una sola vez */
              if (iniciar_ventana_buzz == 1)
              {
                  jugador_buzz = 0;
                  buzz_habilitado = 1;

                  /* Registrar el inicio de los 10 segundos */
                  tiempo_inicio_buzz = HAL_GetTick();

                  /* Encender LED naranja para indicar que se puede pulsar BUZZ */
                  HAL_GPIO_WritePin(LED_NARANJA_GPIO_Port,
                                    LED_NARANJA_Pin,
                                    GPIO_PIN_SET);

                  iniciar_ventana_buzz = 0;
              }

              /* Comprobar si alguien ha ganado el turno */
              if (jugador_buzz != 0)
              {
                  /* Bloquear nuevas pulsaciones BUZZ */
                  buzz_habilitado = 0;

                  /* Apagar LED naranja */
                  HAL_GPIO_WritePin(LED_NARANJA_GPIO_Port,
                                    LED_NARANJA_Pin,
                                    GPIO_PIN_RESET);

                  /* Leer únicamente los botones del jugador que ganó el BUZZ */
                  if (respuesta_rapida == 0)
                  {
                      if (jugador_buzz == 1)
                      {
                          /* Respuestas del jugador 1 */
                          if (HAL_GPIO_ReadPin(RESP_A_J1_GPIO_Port, RESP_A_J1_Pin) == GPIO_PIN_RESET)
                              respuesta_rapida = 1;
                          else if (HAL_GPIO_ReadPin(RESP_B_J1_GPIO_Port, RESP_B_J1_Pin) == GPIO_PIN_RESET)
                              respuesta_rapida = 2;
                          else if (HAL_GPIO_ReadPin(RESP_C_J1_GPIO_Port, RESP_C_J1_Pin) == GPIO_PIN_RESET)
                              respuesta_rapida = 3;
                          else if (HAL_GPIO_ReadPin(RESP_D_J1_GPIO_Port, RESP_D_J1_Pin) == GPIO_PIN_RESET)
                              respuesta_rapida = 4;
                      }
                      else if (jugador_buzz == 2)
                      {
                          /* Respuestas del jugador 2 */
                          if (HAL_GPIO_ReadPin(RESP_A_J2_GPIO_Port, RESP_A_J2_Pin) == GPIO_PIN_RESET)
                              respuesta_rapida = 1;
                          else if (HAL_GPIO_ReadPin(RESP_B_J2_GPIO_Port, RESP_B_J2_Pin) == GPIO_PIN_RESET)
                              respuesta_rapida = 2;
                          else if (HAL_GPIO_ReadPin(RESP_C_J2_GPIO_Port, RESP_C_J2_Pin) == GPIO_PIN_RESET)
                              respuesta_rapida = 3;
                          else if (HAL_GPIO_ReadPin(RESP_D_J2_GPIO_Port, RESP_D_J2_Pin) == GPIO_PIN_RESET)
                              respuesta_rapida = 4;
                      }
                  }

                  /* Comprobar la respuesta rápida cuando el jugador haya contestado */
                  if (respuesta_rapida != 0)
                  {
                      if (respuesta_rapida == pregunta_actual.correcta)
                      {
                          /* Respuesta correcta: sumar 3 puntos al ganador */
                          if (jugador_buzz == 1)
                          {
                              puntos_j1 += 3;
                          }
                          else if (jugador_buzz == 2)
                          {
                              puntos_j2 += 3;
                          }

                          /* Señalizar el acierto */
                          HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, GPIO_PIN_SET);

                          /* Finalizar la pregunta rápida */
                          tiempo_inicio_resultado = HAL_GetTick();
                          mostrar_resultado_pendiente = 1;
                          estado_actual = ESTADO_MOSTRAR_RESULTADO;
                      }
                      else
                      {
                          /* Respuesta incorrecta: restar un punto */
                          if (jugador_buzz == 1)
                          {
                              puntos_j1 -= 1;
                              jugador_excluido[0] = 1;
                          }
                          else if (jugador_buzz == 2)
                          {
                              puntos_j2 -= 1;
                              jugador_excluido[1] = 1;
                          }

                          /* Señalizar el error */
                          HAL_GPIO_WritePin(LED_ROJO_GPIO_Port, LED_ROJO_Pin, GPIO_PIN_SET);

                          /* El rebote se implementará en el siguiente paso. De momento, finalizar la pregunta tras el error.
                           */
                          tiempo_inicio_resultado = HAL_GetTick();
                          mostrar_resultado_pendiente = 1;
                          estado_actual = ESTADO_MOSTRAR_RESULTADO;
                      }
                  }
              }
              break;

          case ESTADO_FIN_PARTIDA:
        	  break;



          /* =====================================================
           * RESTO DE ESTADOS
           * ===================================================== */
          default:
              /* Los demás estados se implementarán progresivamente */
              break;

      }

    /* USER CODE END 3 */
  }

}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 8;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, LED_BUZZ_J1_Pin|LED_BUZZ_J2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, LED_VERDE_Pin|LED_NARANJA_Pin|LED_ROJO_Pin|LED_AZUL_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : BTN_USER_OK_Pin */
  GPIO_InitStruct.Pin = BTN_USER_OK_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BTN_USER_OK_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : BUZZ_J1_Pin BUZZ_J2_Pin */
  GPIO_InitStruct.Pin = BUZZ_J1_Pin|BUZZ_J2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : RESP_A_J1_Pin RESP_B_J1_Pin RESP_C_J1_Pin RESP_D_J1_Pin
                           RESP_A_J2_Pin */
  GPIO_InitStruct.Pin = RESP_A_J1_Pin|RESP_B_J1_Pin|RESP_C_J1_Pin|RESP_D_J1_Pin
                          |RESP_A_J2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_BUZZ_J1_Pin LED_BUZZ_J2_Pin */
  GPIO_InitStruct.Pin = LED_BUZZ_J1_Pin|LED_BUZZ_J2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : RESP_B_J2_Pin RESP_C_J2_Pin RESP_D_J2_Pin */
  GPIO_InitStruct.Pin = RESP_B_J2_Pin|RESP_C_J2_Pin|RESP_D_J2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_VERDE_Pin LED_NARANJA_Pin LED_ROJO_Pin LED_AZUL_Pin */
  GPIO_InitStruct.Pin = LED_VERDE_Pin|LED_NARANJA_Pin|LED_ROJO_Pin|LED_AZUL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(BUZZ_J1_EXTI_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(BUZZ_J1_EXTI_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
/* Interrupción de los botones BUZZ. Registra únicamente al primer jugador que pulsa.*/
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    /* Solo aceptar BUZZ cuando esté habilitado y no haya ganador */
    if ((buzz_habilitado == 1) && (jugador_buzz == 0))
    {
        /* Comprobar si ha pulsado el jugador 1 */
        if ((GPIO_Pin == BUZZ_J1_Pin) &&
            (jugador_activo[0] == 1) &&
            (jugador_excluido[0] == 0))
        {
            jugador_buzz = 1;
            buzz_habilitado = 0;
        }

        /* Comprobar si ha pulsado el jugador 2 */
        else if ((GPIO_Pin == BUZZ_J2_Pin) &&
                 (jugador_activo[1] == 1) &&
                 (jugador_excluido[1] == 0))
        {
            jugador_buzz = 2;
            buzz_habilitado = 0;
        }
    }
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

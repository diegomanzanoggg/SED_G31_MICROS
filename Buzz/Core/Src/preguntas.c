/* Banco de preguntas de Buzz. Fuente: Documentación/preguntas.txt. */
#include "preguntas.h"

#include <stdlib.h>

const pregunta_t preguntas[] =
{
    { 1, "¿Cuál es la capital de España?", "París", "Madrid", "Roma", "Berlín", 2 },
    { 1, "¿Cuánto es 2+2?", "3", "4", "5", "6", 2 },
    { 1, "¿Cuál es el planeta rojo?", "Venus", "Júpiter", "Marte", "Saturno", 3 },
    { 1, "¿Cuántos días tiene una semana?", "5", "6", "7", "8", 3 },
    { 1, "¿Cuál es el símbolo químico del agua?", "CO2", "H2O", "O2", "NaCl", 2 },
    { 1, "¿Cuántos continentes hay?", "5", "6", "7", "8", 3 },
    { 1, "¿Cuál es la capital de Italia?", "Roma", "Milán", "Venecia", "Nápoles", 1 },
    { 1, "¿Cuánto es 5x6?", "25", "35", "40", "30", 4 },
    { 1, "¿Cuál es el satélite natural de la Tierra?", "Marte", "Venus", "La Luna", "Europa", 3 },
    { 1, "¿Cuántos minutos tiene una hora?", "50", "60", "70", "80", 2 },
    { 1, "¿Qué animal es conocido como el rey de la selva?", "Tigre", "Elefante", "León", "Gorila", 3 },
    { 1, "¿Cuál es el símbolo químico del oro?", "Ag", "Au", "Al", "Ar", 2 },
    { 1, "¿Cuál es la capital de Francia?", "Londres", "Berlín", "París", "Lisboa", 3 },
    { 1, "¿Cuánto es la raíz cuadrada de 81?", "7", "8", "9", "10", 3 },
    { 1, "¿Cuál es el continente donde está Egipto?", "Asia", "África", "Europa", "América", 2 },
    { 1, "¿Cuántos meses tiene un año?", "10", "11", "12", "13", 3 },
    { 1, "¿Cuál es el instrumento musical con teclas blancas y negras?", "Guitarra", "Violín", "Piano", "Flauta", 3 },
    { 1, "¿Cuántos jugadores tiene un equipo de fútbol en el campo?", "9", "10", "11", "12", 3 },
    { 1, "¿Cuál es la capital de Portugal?", "Madrid", "Roma", "Lisboa", "París", 3 },
    { 1, "¿Cuánto es 10+15?", "20", "25", "30", "35", 2 },
    { 2, "¿Quién pintó la Mona Lisa?", "Van Gogh", "Picasso", "Da Vinci", "Goya", 3 },
    { 2, "¿Cuál es el océano más grande?", "Atlántico", "Índico", "Ártico", "Pacífico", 4 },
    { 2, "¿Cuál es el río más largo del mundo?", "Nilo", "Tajo", "Ebro", "Miño", 1 },
    { 2, "¿Cuál es el país más grande del mundo?", "China", "Estados Unidos", "Canadá", "Rusia", 4 },
    { 2, "¿En qué año comenzó la Segunda Guerra Mundial?", "1939", "1914", "1945", "1929", 1 },
    { 2, "¿Cuál es la montaña más alta del mundo?", "K2", "Everest", "Aneto", "Mont Blanc", 2 },
    { 2, "¿Cuántos lados tiene un hexágono?", "5", "6", "7", "8", 2 },
    { 2, "¿Cuál es el metal cuyo símbolo es Fe?", "Plata", "Hierro", "Oro", "Cobre", 2 },
    { 2, "¿Quién escribió Don Quijote?", "Lope de Vega", "Miguel de Cervantes", "Quevedo", "Góngora", 2 },
    { 2, "¿Cuál es el gas más abundante en la atmósfera terrestre?", "Oxígeno", "Hidrógeno", "Dióxido de carbono", "Nitrógeno", 4 },
    { 2, "¿Qué órgano bombea la sangre en el cuerpo humano?", "Pulmón", "Corazón", "Hígado", "Riñón", 2 },
    { 2, "¿Cuántos planetas tiene el sistema solar?", "7", "8", "9", "10", 2 },
    { 2, "¿Quién descubrió América en 1492?", "Magallanes", "Colón", "Elcano", "Cortés", 2 },
    { 2, "¿Cuál es la moneda oficial de Japón?", "Euro", "Yuan", "Yen", "Won", 3 },
    { 2, "¿Cuál es el hueso más largo del cuerpo humano?", "Tibia", "Fémur", "Radio", "Húmero", 2 },
    { 2, "¿Qué instrumento mide la temperatura?", "Barómetro", "Termómetro", "Amperímetro", "Voltímetro", 2 },
    { 2, "¿Qué planeta tiene anillos visibles?", "Marte", "Venus", "Saturno", "Mercurio", 3 },
    { 2, "¿Quién escribió La Odisea?", "Homero", "Platón", "Sócrates", "Aristóteles", 1 },
    { 2, "¿Cuántos grados tiene un ángulo recto?", "45", "60", "90", "180", 3 },
    { 2, "¿Cuál es el idioma oficial de Brasil?", "Español", "Portugués", "Inglés", "Francés", 2 },
    { 3, "¿Cuál es la velocidad aproximada de la luz?", "300000 km/s", "30000 km/s", "3000 km/s", "300 km/s", 1 },
    { 3, "¿Cuál es el idioma más hablado del mundo?", "Español", "Inglés", "Chino mandarín", "Hindi", 3 },
    { 3, "¿Qué elemento químico tiene número atómico 1?", "Helio", "Oxígeno", "Hidrógeno", "Carbono", 3 },
    { 3, "¿Quién propuso la teoría de la relatividad?", "Newton", "Tesla", "Einstein", "Bohr", 3 },
    { 3, "¿Cuál es la capital de Canadá?", "Toronto", "Montreal", "Vancouver", "Ottawa", 4 },
    { 3, "¿Qué científico formuló las leyes del movimiento?", "Einstein", "Newton", "Galileo", "Faraday", 2 },
    { 3, "¿Qué país tiene forma aproximada de bota?", "Grecia", "Italia", "Portugal", "Croacia", 2 },
    { 3, "¿Cuál es el mayor órgano del cuerpo humano?", "Pulmón", "Hígado", "Piel", "Corazón", 3 },
    { 3, "¿Cuántos huesos tiene un adulto sano?", "186", "206", "226", "246", 2 },
    { 3, "¿Qué unidad mide la resistencia eléctrica?", "Voltio", "Amperio", "Ohmio", "Vatio", 3 },
    { 3, "¿Qué planeta tarda más en dar una vuelta al Sol?", "Júpiter", "Saturno", "Urano", "Neptuno", 4 },
    { 3, "¿Cuál es la fórmula química del amoníaco?", "NH3", "NO2", "HNO3", "CH4", 1 },
    { 3, "¿Qué metal es líquido a temperatura ambiente?", "Mercurio", "Hierro", "Plomo", "Aluminio", 1 },
    { 3, "¿Cuántas provincias tiene Andalucía?", "6", "7", "8", "9", 3 },
    { 3, "¿Cuál es la capital de Australia?", "Sídney", "Melbourne", "Canberra", "Perth", 3 },
    { 3, "¿Qué científico descubrió la penicilina?", "Pasteur", "Darwin", "Fleming", "Curie", 3 },
    { 3, "¿Cuál es el mayor desierto del mundo?", "Sahara", "Arabia", "Gobi", "Antártida", 4 },
    { 3, "¿Qué país tiene más husos horarios oficiales?", "Rusia", "Estados Unidos", "Francia", "China", 3 },
    { 3, "¿Qué elemento químico tiene símbolo K?", "Kriptón", "Potasio", "Calcio", "Cobalto", 2 },
    { 3, "¿En qué continente se encuentra Surinam?", "África", "Asia", "Oceanía", "América del Sur", 4 },
};

const uint32_t NUM_PREGUNTAS = sizeof(preguntas) / sizeof(preguntas[0]);

/* Selecciona preguntas del nivel indicado sin repetir índices. */
uint32_t Preguntas_Seleccionar(uint32_t *seleccion, uint32_t cantidad,
                              uint8_t nivel)
{
    uint32_t candidatas[sizeof(preguntas) / sizeof(preguntas[0])];
    uint32_t total_candidatas = 0;

    for (uint32_t i = 0; i < NUM_PREGUNTAS; i++)
    {
        if (preguntas[i].nivel == nivel)
        {
            candidatas[total_candidatas] = i;
            total_candidatas++;
        }
    }

    if (cantidad > total_candidatas)
    {
        cantidad = total_candidatas;
    }

    /* Barajado parcial de Fisher-Yates. */
    for (uint32_t i = 0; i < cantidad; i++)
    {
        uint32_t posicion = i + (uint32_t)rand() % (total_candidatas - i);
        seleccion[i] = candidatas[posicion];
        candidatas[posicion] = candidatas[i];
    }

    return cantidad;
}

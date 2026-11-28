
// ============================================================================
// WattControl - Gestor inteligente de energia para un minimercado
// EA3 POO: funciones, sobrecarga, strings y matrices.
//
// Archivo: configuracion.h
// Contiene las librerias, directivas y constantes generales del proyecto.
// ============================================================================

// Evita que este archivo se incluya mas de una vez durante
// la compilacion de una misma unidad de compilacion.
#pragma once

// ---------------------------------------------------------------------------
// 1. LIBRERIAS
// ---------------------------------------------------------------------------

#include <iostream>  // Permite utilizar cout y cin para mostrar y recibir datos.
#include <iomanip>   // Permite dar formato a los resultados con setw, fixed y setprecision.
#include <string>    // Permite almacenar y manipular cadenas de texto.
#include <limits>    // Permite limpiar el buffer de entrada al validar datos.
#include <cstdlib>   // Permite utilizar rand(), srand() y exit().
#include <ctime>     // Permite utilizar time() para generar semillas aleatorias.
#include <cmath>     // Permite utilizar isfinite() para validar valores numericos.
#include <cctype>    // Permite validar caracteres con isupper(), isdigit() e isalpha().

// Permite utilizar elementos como cout, cin y string
// sin necesidad de escribir std:: antes de cada uno.
using namespace std;

// ---------------------------------------------------------------------------
// 2. DIRECTIVAS DEL PREPROCESADOR
// ---------------------------------------------------------------------------

// #define permite definir valores simbolicos que el preprocesador
// reemplaza por su valor correspondiente antes de la compilacion.

// Cantidad de horas que tiene un dia.
// Representa las columnas de nuestras matrices.
#define HORAS_DIA 24

// Cantidad de dias que tiene una semana.
// Representa las filas de nuestras matrices.
#define DIAS_SEMANA 7

// Cantidad maxima de cargas electricas que administra el minimercado.
#define MAX_CARGAS 3

// Permite simular una falla de lectura con una probabilidad
// de 1 entre 20 por cada hora, como se realizaba en la EA2.
#define FALLA_CADA 20

// ---------------------------------------------------------------------------
// 3. POTENCIAS DE LAS CARGAS ELECTRICAS
// ---------------------------------------------------------------------------

// const indica que el valor de una variable no puede modificarse
// durante la ejecucion del programa.

// Las potencias se expresan en kilovatios (kW).
// La letra f indica que el valor es de tipo float.

// Refrigeradores: carga critica que debe permanecer encendida
// para garantizar la conservacion de los productos.
const float POTENCIA_REFRIGERADORES = 2.5f;

// Aire acondicionado: carga aplazable que puede apagarse
// cuando las condiciones del mercado no son favorables.
const float POTENCIA_AIRE = 3.5f;

// Calentador de agua: carga aplazable que puede esperar
// hasta que las condiciones permitan su funcionamiento.
const float POTENCIA_CALENTADOR = 2.0f;

// Potencia maxima contratada por el minimercado.
// Las tres cargas suman 8 kW y superan el limite de 7 kW.
// Cuando esto sucede, el gestor apaga la carga aplazable
// de mayor potencia.
const float POTENCIA_CONTRATADA = 7.0f;

// ---------------------------------------------------------------------------
// 4. CONDICIONES DEL MERCADO DE ENERGIA
// ---------------------------------------------------------------------------

// Precio limite de la energia, expresado en COP/kWh.
// Si el precio supera los 800 pesos, las cargas aplazables
// deben permanecer apagadas.
const float PRECIO_CARO = 800.0f;

// Precio utilizado para detectar una emergencia de racionamiento.
// La emergencia ocurre cuando el precio supera los 1500 COP/kWh
// y el nivel de los embalses esta por debajo del 40 %.
const float PRECIO_EMERGENCIA = 1500.0f;

// Nivel minimo de referencia de los embalses, expresado en porcentaje.
// Si el nivel es inferior al 40 %, solamente debe funcionar
// la carga critica.
const float NIVEL_EMBALSE_ALERTA = 40.0f;

// ---------------------------------------------------------------------------
// 5. HORAS PICO
// ---------------------------------------------------------------------------

// Define la hora de inicio de la franja de mayor demanda energetica.
const int HORA_PICO_INICIO = 18;

// Define la ultima hora incluida en la franja de mayor demanda.
// Las horas 18, 19 y 20 se consideran horas pico.
// Durante estas horas se deben aplazar las cargas no criticas.
const int HORA_PICO_FIN = 20;

// ---------------------------------------------------------------------------
// 6. HORAS MINIMAS DE FUNCIONAMIENTO
// ---------------------------------------------------------------------------

// Cantidad minima de horas que debe funcionar diariamente
// el aire acondicionado para mantener condiciones adecuadas
// dentro del minimercado.
const int HORAS_MINIMAS_AIRE = 6;

// Cantidad minima de horas que debe funcionar diariamente
// el calentador para cubrir las necesidades de agua caliente.
const int HORAS_MINIMAS_CALENTADOR = 2;

// Estas constantes permitiran comprobar cuantos dias de la semana
// cada carga aplazable cumplio sus horas minimas de funcionamiento.

// ---------------------------------------------------------------------------
// 7. PROYECCION DEL AHORRO MENSUAL
// ---------------------------------------------------------------------------

// Cantidad de semanas utilizadas para estimar el ahorro mensual.
// Se multiplica el ahorro semanal por 4, como lo solicita la EA3.
const int SEMANAS_MES = 4;

// ---------------------------------------------------------------------------
// 8. ARREGLO CON LOS NOMBRES DE LOS DIAS
// ---------------------------------------------------------------------------

// Arreglo unidimensional de tipo string que almacena
// los nombres de los siete dias de la semana.

// Cada posicion corresponde a una fila de las matrices
// de precios y costos que implementaremos posteriormente.

// Los indices comienzan desde cero:
// DIAS[0] representa el lunes.
// DIAS[6] representa el domingo.

// const evita que los nombres sean modificados durante la ejecucion.

const string DIAS[DIAS_SEMANA] = {
    "Lunes",
    "Martes",
    "Miercoles",
    "Jueves",
    "Viernes",
    "Sabado",
    "Domingo"
};

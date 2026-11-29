
// ============================================================================
// WattControl - Gestor inteligente de energia para un minimercado
// EA3 POO: funciones, sobrecarga, strings y matrices.
//
// Archivo: Mercado.h
// Contiene los precios de energia de una semana completa,
// las lecturas manuales y el nivel de los embalses.
// ============================================================================

// Evita que este archivo se incluya mas de una vez.
#pragma once

// Incluye las librerias y constantes generales del proyecto.
#include "configuracion.h"

// ---------------------------------------------------------------------------
// 1. CLASE Mercado
// ---------------------------------------------------------------------------

// Esta clase representa el mercado de energia electrica.
//
// En la EA2 generabamos los precios utilizando rand().
// En la EA3 utilizaremos una matriz con los precios
// proporcionados en el Anexo B del proyecto de aula.
//
// La clase Negocio consultara los datos de Mercado
// mediante una relacion de asociacion.

class Mercado {

private:

    // -----------------------------------------------------------------------
    // 2. MATRIZ SEMANAL DE PRECIOS
    // -----------------------------------------------------------------------

    // Fuente: Anexo B del proyecto de aula WattControl.
    // Precios de bolsa nacional de energia de XM.
    // Periodo: 21 al 27 de septiembre de 2026.
    // Unidad de medida: COP/kWh.
    //
    // La matriz contiene 7 filas y 24 columnas.
    //
    // Cada fila representa un dia de la semana.
    // Cada columna representa una hora del dia.
    //
    // Los indices comienzan desde cero:
    // Fila 0: lunes.
    // Fila 6: domingo.
    // Columna 0: hora 00:00.
    // Columna 23: hora 23:00.
    //
    // const evita que los precios sean modificados
    // durante la ejecucion del programa.

    const float PRECIOS[DIAS_SEMANA][HORAS_DIA] = {

        // Lunes 21 de septiembre.
        {398,398,461,502,502,511,511,502,
         511,502,511,565,565,565,596,596,
         753,753,1093,1093,884,753,596,565},

        // Martes 22 de septiembre.
        {415,415,421,499,499,538,538,510,
         499,499,538,573,538,573,661,712,
         1040,712,1611,837,860,712,661,661},

        // Miercoles 23 de septiembre.
        {463,465,465,465,465,467,465,467,
         465,465,465,465,465,465,504,648,
         656,656,1612,1273,940,656,648,580},

        // Jueves 24 de septiembre.
        {569,569,569,569,569,569,569,569,
         569,495,569,569,569,569,712,712,
         712,712,1601,1601,928,712,712,712},

        // Viernes 25 de septiembre.
        {526,526,526,526,526,537,537,642,
         537,537,537,642,537,970,970,970,
         970,970,1603,1603,970,970,970,833},

        // Sabado 26 de septiembre.
        {584,584,598,603,603,640,640,603,
         598,598,598,705,705,705,705,705,
         705,705,1602,751,705,705,640,598},

        // Domingo 27 de septiembre.
        {456,570,518,609,609,609,570,456,
         456,456,456,456,456,456,609,609,
         641,644,890,890,890,817,644,620}
    };

    // -----------------------------------------------------------------------
    // 3. ATRIBUTOS PARA LAS LECTURAS MANUALES
    // -----------------------------------------------------------------------

    // Almacena la hora ingresada manualmente por el usuario.
    int horaManual;

    // Almacena el precio ingresado manualmente en COP/kWh.
    float precioManual;

    // Almacena el nivel de los embalses de la lectura manual.
    float embalsesManual;

    // Almacena el nivel de los embalses utilizado
    // durante la simulacion semanal.
    float nivelEmbalses;

    // Indica si el usuario ya registro una lectura manual.
    //
    // true  = existe una lectura registrada.
    // false = todavia no existe una lectura.
    bool existeLecturaManual;

public:

    // -----------------------------------------------------------------------
    // 4. CONSTRUCTOR
    // -----------------------------------------------------------------------

    // Inicializa los atributos cuando se crea
    // un objeto de tipo Mercado.
    //
    // Inicialmente no existe una lectura manual.
    // Los niveles de los embalses comienzan en 100 %
    // como valores iniciales, no como mediciones reales.

    Mercado()
        : horaManual(0),
          precioManual(0.0f),
          embalsesManual(100.0f),
          nivelEmbalses(100.0f),
          existeLecturaManual(false) {
    }

    // -----------------------------------------------------------------------
    // 5. METODO PARA CONSULTAR LA MATRIZ DE PRECIOS
    // -----------------------------------------------------------------------

    // Recibe dos parametros:
    //
    // dia: indice de la fila, entre 0 y 6.
    // hora: indice de la columna, entre 0 y 23.
    //
    // Retorna el precio almacenado en la posicion
    // correspondiente de la matriz.
    //
    // Los ciclos for de Negocio garantizaran que
    // los indices se encuentren dentro de estos limites.
    //
    // Este metodo reemplaza a generarPrecio(),
    // que utilizabamos anteriormente con rand().
    //
    // const indica que el metodo no modifica
    // los atributos del objeto.

    float precio(int dia, int hora) const {

        return PRECIOS[dia][hora];
    }

    // -----------------------------------------------------------------------
    // 6. METODO PARA GUARDAR UNA LECTURA MANUAL
    // -----------------------------------------------------------------------

    // Permite conservar la funcionalidad de la EA2
    // donde el usuario puede ingresar manualmente
    // una hora, un precio y un nivel de embalses.
    //
    // La lectura manual no modifica la matriz PRECIOS
    // ni el nivel utilizado en la simulacion semanal.

    void guardarLectura(
        int hora,
        float precio,
        float embalses
    ) {

        horaManual = hora;

        precioManual = precio;

        embalsesManual = embalses;

        // Indica que ya existe una lectura disponible.
        existeLecturaManual = true;
    }

    // -----------------------------------------------------------------------
    // 7. METODOS GETTERS DE LA LECTURA MANUAL
    // -----------------------------------------------------------------------

    // Permite comprobar si el usuario ya ingreso
    // los datos de una lectura manual.

    bool tieneLecturaManual() const {
        return existeLecturaManual;
    }

    // Retorna la hora de la lectura manual.
    int getHoraManual() const {
        return horaManual;
    }

    // Retorna el precio de la lectura manual.
    float getPrecioManual() const {
        return precioManual;
    }

    // Retorna el nivel de embalses de la lectura manual.
    float getEmbalsesManual() const {
        return embalsesManual;
    }

    // -----------------------------------------------------------------------
    // 8. METODOS PARA EL NIVEL DE LOS EMBALSES
    // -----------------------------------------------------------------------

    // Establece el nivel de embalses que se utilizara
    // durante la simulacion semanal.
    //
    // El valor sera solicitado y validado previamente
    // mediante la funcion leerEmbalses().

    void establecerNivelEmbalses(float nivel) {

        nivelEmbalses = nivel;
    }

    // Retorna el nivel de embalses utilizado
    // durante la simulacion semanal.

    float getNivelEmbalses() const {

        return nivelEmbalses;
    }
};

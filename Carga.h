
// ============================================================================
// WattControl - Gestor inteligente de energia para un minimercado
// EA3 POO: funciones, sobrecarga, strings y matrices.
//
// Archivo: Carga.h
// Contiene la clase base abstracta que representa cualquier
// equipo electrico administrado por WattControl.
// ============================================================================

// Evita que este archivo se incluya mas de una vez.
#pragma once

// Incluye las librerias y constantes generales del proyecto.
#include "configuracion.h"

// ---------------------------------------------------------------------------
// 1. CLASE BASE ABSTRACTA: Carga
// ---------------------------------------------------------------------------

// Esta clase contiene los atributos y comportamientos comunes
// de todos los equipos electricos del minimercado.
//
// Se considera abstracta porque contiene un metodo virtual puro.
// No se pueden crear objetos directamente de esta clase.
//
// Las clases CargaCritica y CargaAplazable heredaran de ella.

class Carga {

protected:

    // protected permite que los atributos sean utilizados
    // dentro de esta clase y de sus clases hijas.
    // No permite acceder directamente a ellos desde main().

    // Nombre que identifica al equipo electrico.
    string nombre;

    // Potencia electrica del equipo expresada en kilovatios (kW).
    float potenciaKW;

    // Estado actual del equipo:
    // true  = encendido.
    // false = apagado.
    bool encendida;

    // Cantidad de horas que el equipo ha funcionado
    // durante la simulacion.
    int horasUso;

    // Energia total consumida por el equipo,
    // expresada en kilovatios-hora (kWh).
    float energiaKWh;

public:

    // -----------------------------------------------------------------------
    // 2. CONSTRUCTOR
    // -----------------------------------------------------------------------

    // El constructor se ejecuta automaticamente cuando se crea
    // un objeto de alguna de las clases hijas.
    //
    // Recibe dos parametros:
    // nombreCarga: nombre del equipo electrico.
    // potencia: potencia del equipo expresada en kW.
    //
    // La lista de inicializacion asigna los valores iniciales
    // a los atributos de la clase.
    //
    // Cada carga comienza apagada, con cero horas de uso
    // y cero energia consumida.

    Carga(string nombreCarga, float potencia)
        : nombre(nombreCarga),
          potenciaKW(potencia),
          encendida(false),
          horasUso(0),
          energiaKWh(0.0f) {
    }

    // -----------------------------------------------------------------------
    // 3. DESTRUCTOR VIRTUAL
    // -----------------------------------------------------------------------

    // El destructor se ejecuta cuando finaliza la vida de un objeto.
    //
    // virtual permite que, si un objeto derivado se destruye
    // mediante un puntero a Carga, se ejecute correctamente
    // el destructor correspondiente a su clase.

    virtual ~Carga() {
    }

    // -----------------------------------------------------------------------
    // 4. METODO VIRTUAL PURO
    // -----------------------------------------------------------------------

    // Este metodo determina si una carga debe encenderse
    // dependiendo de las condiciones del mercado.
    //
    // Recibe tres parametros:
    // hora: hora del dia que se esta evaluando.
    // precio: precio de la energia en COP/kWh.
    // nivelEmbalses: porcentaje del nivel de los embalses.
    //
    // Retorna:
    // true  = la carga debe encenderse.
    // false = la carga debe permanecer apagada.
    //
    // La palabra virtual permite aplicar polimorfismo.
    // El = 0 indica que es un metodo virtual puro.
    //
    // Cada clase hija debe implementar su propia version
    // de este metodo para poder crear objetos de ella.

    virtual bool debeEncender(
        int hora,
        float precio,
        float nivelEmbalses
    ) = 0;

    // -----------------------------------------------------------------------
    // 5. METODO PARA ENCENDER LA CARGA
    // -----------------------------------------------------------------------

    // Cambia el estado de la carga a verdadero.
    //
    // void indica que el metodo no devuelve ningun valor.
    // Este metodo no acumula horas ni consumo de energia,
    // solamente modifica el estado del equipo.

    void encender() {
        encendida = true;
    }

    // -----------------------------------------------------------------------
    // 6. METODO PARA APAGAR LA CARGA
    // -----------------------------------------------------------------------

    // Cambia el estado de la carga a falso.
    // Indica que el equipo no se encuentra funcionando.

    void apagar() {
        encendida = false;
    }

    // -----------------------------------------------------------------------
    // 7. METODO PARA REGISTRAR UNA HORA DE FUNCIONAMIENTO
    // -----------------------------------------------------------------------

    // Registra el uso del equipo durante una hora de simulacion.
    //
    // Solamente acumula horas y energia cuando la carga
    // se encuentra encendida.
    //
    // Formula:
    // Energia (kWh) = Potencia (kW) x Tiempo (h).
    //
    // Como cada iteracion representa una hora,
    // se suma directamente el valor de potenciaKW.

    void registrarUsoHora() {

        // Verifica si la carga se encuentra encendida.
        if (encendida) {

            // Incrementa en uno las horas de funcionamiento.
            horasUso++;

            // Acumula la energia consumida durante esa hora.
            energiaKWh += potenciaKW;
        }
    }

    // -----------------------------------------------------------------------
    // 8. METODO PARA REINICIAR LAS ESTADISTICAS
    // -----------------------------------------------------------------------

    // Restablece los atributos relacionados con la simulacion.
    //
    // Se utilizara antes de comenzar una nueva simulacion semanal,
    // evitando que los resultados anteriores se acumulen
    // con los de la nueva simulacion.
    //
    // El nombre y la potencia no se modifican porque
    // son caracteristicas propias del equipo.

    void reiniciarEstadisticas() {

        // Establece el estado inicial de la carga.
        encendida = false;

        // Reinicia el contador de horas de funcionamiento.
        horasUso = 0;

        // Reinicia la energia acumulada.
        energiaKWh = 0.0f;
    }

    // -----------------------------------------------------------------------
    // 9. METODOS GETTERS
    // -----------------------------------------------------------------------

    // Los getters permiten consultar los atributos de una clase
    // sin acceder directamente a ellos.
    //
    // De esta manera se aplica el principio de encapsulamiento.
    //
    // La palabra const despues de los parentesis indica
    // que el metodo no modifica el estado del objeto.

    // Retorna el nombre del equipo electrico.
    string getNombre() const {
        return nombre;
    }

    // Retorna la potencia electrica del equipo en kW.
    float getPotencia() const {
        return potenciaKW;
    }

    // Retorna el estado actual del equipo.
    bool estaEncendida() const {
        return encendida;
    }

    // Retorna las horas acumuladas de funcionamiento.
    int getHorasUso() const {
        return horasUso;
    }

    // Retorna la energia total consumida en kWh.
    float getEnergiaKWh() const {
        return energiaKWh;
    }
};

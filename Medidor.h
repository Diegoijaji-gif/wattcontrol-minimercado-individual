
// ============================================================================
// WattControl - Gestor inteligente de energia para un minimercado
// EA3 POO: funciones, sobrecarga, strings y matrices.
//
// Archivo: Medidor.h
// Contiene la clase encargada de registrar y acumular
// el consumo de energia y su costo economico.
// ============================================================================

// Evita que este archivo se incluya mas de una vez.
#pragma once

// Incluye las funciones propias del proyecto, especialmente
// la funcion costo() que utilizaremos para calcular
// el costo del consumo electrico.
//
// funciones.h tambien incluye configuracion.h,
// por lo que tenemos acceso a las librerias y constantes.
#include "funciones.h"

// ---------------------------------------------------------------------------
// 1. CLASE Medidor
// ---------------------------------------------------------------------------

// Esta clase representa el medidor de energia del minimercado.
//
// Su responsabilidad consiste en registrar y acumular
// la energia consumida por todas las cargas electricas
// y calcular el costo total de dicho consumo.
//
// En la clase Negocio se creara un objeto de tipo Medidor,
// estableciendo una relacion de composicion.

class Medidor {

private:

    // -----------------------------------------------------------------------
    // 2. ATRIBUTOS DE LA CLASE
    // -----------------------------------------------------------------------

    // private impide que los atributos sean modificados
    // directamente desde otras clases o desde main().
    // De esta manera se aplica el encapsulamiento.

    // Almacena la energia total consumida por todas
    // las cargas electricas durante la simulacion.
    // Se expresa en kilovatios-hora (kWh).
    float energiaTotalKWh;

    // Almacena el costo total de la energia consumida
    // por las cargas que permanecieron encendidas.
    // Se expresa en pesos colombianos (COP).
    float costoTotalCOP;

public:

    // -----------------------------------------------------------------------
    // 3. CONSTRUCTOR
    // -----------------------------------------------------------------------

    // El constructor se ejecuta automaticamente
    // cuando se crea un objeto de tipo Medidor.
    //
    // No recibe parametros porque todos los medidores
    // comienzan con sus acumuladores en cero.
    //
    // La lista de inicializacion asigna los valores
    // iniciales a los atributos de la clase.

    Medidor()
        : energiaTotalKWh(0.0f),
          costoTotalCOP(0.0f) {
    }

    // -----------------------------------------------------------------------
    // 4. METODO PARA REGISTRAR EL CONSUMO
    // -----------------------------------------------------------------------

    // Registra el consumo de una carga electrica
    // durante una hora de funcionamiento.
    //
    // Recibe dos parametros:
    //
    // potenciaKW: potencia de la carga en kilovatios.
    // precioCOP: precio de la energia en COP/kWh.
    //
    // Este metodo sera llamado desde la clase Negocio
    // cuando una carga permanezca encendida.
    //
    // void indica que el metodo no retorna ningun valor,
    // porque su objetivo es actualizar los acumuladores.

    void registrar(float potenciaKW, float precioCOP) {

        // ---------------------------------------------------------------
        // 4.1. CALCULAR LA ENERGIA CONSUMIDA
        // ---------------------------------------------------------------

        // Formula:
        // Energia (kWh) = Potencia (kW) x Tiempo (h).
        //
        // Como cada iteracion de nuestra simulacion
        // representa una hora, la energia consumida
        // equivale numericamente a la potencia de la carga.

        float energiaHora = potenciaKW;

        // ---------------------------------------------------------------
        // 4.2. CALCULAR EL COSTO DE LA ENERGIA
        // ---------------------------------------------------------------

        // Utilizamos la primera version de la funcion
        // sobrecargada costo(), definida en funciones.h.
        //
        // Esta version recibe dos valores de tipo float
        // y calcula el costo de funcionamiento durante una hora.
        //
        // Formula:
        // Costo = Energia consumida x Precio de la energia.

        float costoHora = costo(potenciaKW, precioCOP);

        // ---------------------------------------------------------------
        // 4.3. ACUMULAR LA ENERGIA Y EL COSTO
        // ---------------------------------------------------------------

        // El operador += permite sumar un nuevo valor
        // al contenido actual de una variable.

        // Acumula la energia consumida por la carga.
        energiaTotalKWh += energiaHora;

        // Acumula el costo generado por la carga.
        costoTotalCOP += costoHora;
    }

    // -----------------------------------------------------------------------
    // 5. METODO PARA REINICIAR EL MEDIDOR
    // -----------------------------------------------------------------------

    // Restablece los acumuladores a cero.
    //
    // Se utilizara antes de iniciar una nueva simulacion
    // semanal para evitar que los resultados anteriores
    // se mezclen con los de la nueva simulacion.
    //
    // No es necesario destruir ni crear nuevamente
    // el objeto Medidor.

    void reiniciar() {

        // Reinicia la energia total consumida.
        energiaTotalKWh = 0.0f;

        // Reinicia el costo total acumulado.
        costoTotalCOP = 0.0f;
    }

    // -----------------------------------------------------------------------
    // 6. METODOS GETTERS
    // -----------------------------------------------------------------------

    // Los getters permiten consultar los atributos privados
    // sin modificarlos directamente.
    //
    // La palabra const despues de los parentesis indica
    // que el metodo no modifica el estado del objeto.

    // Retorna la energia total consumida durante
    // la simulacion, expresada en kWh.

    float getEnergiaTotal() const {
        return energiaTotalKWh;
    }

    // Retorna el costo total de la energia consumida
    // durante la simulacion, expresado en COP.

    float getCostoTotal() const {
        return costoTotalCOP;
    }
};

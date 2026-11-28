
// ============================================================================
// WattControl - Gestor inteligente de energia para un minimercado
// EA3 POO: funciones, sobrecarga, strings y matrices.
//
// Archivo: CargaCritica.h
// Contiene la clase hija que representa los equipos electricos
// indispensables para el funcionamiento del minimercado.
// ============================================================================

// Evita que este archivo se incluya mas de una vez.
#pragma once

// Incluye la clase base Carga, de la cual heredaremos
// los atributos y metodos comunes de los equipos electricos.
#include "Carga.h"

// ---------------------------------------------------------------------------
// 1. CLASE HIJA: CargaCritica
// ---------------------------------------------------------------------------

// La expresion public Carga indica que CargaCritica
// hereda publicamente de la clase base Carga.
//
// La herencia permite reutilizar los atributos y metodos
// definidos en la clase padre, evitando repetir codigo.
//
// En nuestro minimercado, los refrigeradores representan
// la carga critica porque son indispensables para conservar
// los productos en condiciones adecuadas.

class CargaCritica : public Carga {

public:

    // -----------------------------------------------------------------------
    // 2. CONSTRUCTOR DE LA CLASE HIJA
    // -----------------------------------------------------------------------

    // Recibe dos parametros:
    // nombreCarga: nombre del equipo electrico.
    // potencia: potencia del equipo expresada en kW.
    //
    // Mediante la lista de inicializacion se llama al constructor
    // de la clase padre Carga, enviandole ambos parametros.
    //
    // De esta manera, la clase padre se encarga de inicializar
    // el nombre, la potencia, el estado y los acumuladores.

    CargaCritica(string nombreCarga, float potencia)
        : Carga(nombreCarga, potencia) {
    }

    // -----------------------------------------------------------------------
    // 3. IMPLEMENTACION DEL METODO debeEncender()
    // -----------------------------------------------------------------------

    // Este metodo fue declarado como virtual puro en la clase
    // base Carga, por lo que debemos proporcionar su implementacion.
    //
    // Recibe los mismos tres parametros definidos en la clase padre:
    //
    // hora: hora del dia que se esta evaluando.
    // precio: precio de la energia en COP/kWh.
    // nivelEmbalses: porcentaje del nivel de los embalses.
    //
    // La palabra override indica que estamos sobrescribiendo
    // un metodo virtual heredado de la clase padre.
    //
    // Esto permite aplicar el polimorfismo, ya que cada tipo
    // de carga implementa su propia decision de funcionamiento.

    bool debeEncender(
        int hora,
        float precio,
        float nivelEmbalses
    ) override {

        // La carga critica no necesita evaluar estos parametros,
        // porque debe permanecer encendida sin importar
        // las condiciones del mercado energetico.
        //
        // Se mantienen los parametros para respetar la firma
        // del metodo virtual definido en la clase padre.
        //
        // La conversion a void indica que no utilizaremos
        // estos parametros y evita advertencias del compilador
        // relacionadas con parametros sin utilizar.

        (void)hora;
        (void)precio;
        (void)nivelEmbalses;

        // Retorna true porque la carga critica siempre
        // debe recibir la decision de permanecer encendida.

        return true;
    }
};

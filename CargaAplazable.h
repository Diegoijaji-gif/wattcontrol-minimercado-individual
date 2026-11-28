
// ============================================================================
// WattControl - Gestor inteligente de energia para un minimercado
// EA3 POO: funciones, sobrecarga, strings y matrices.
//
// Archivo: CargaAplazable.h
// Contiene la clase hija que representa los equipos electricos
// cuyo funcionamiento puede aplazarse dependiendo de las
// condiciones del mercado energetico.
// ============================================================================

// Evita que este archivo se incluya mas de una vez.
#pragma once

// Incluye la clase base Carga, de la cual heredaremos
// los atributos y metodos comunes de los equipos electricos.
#include "Carga.h"

// ---------------------------------------------------------------------------
// 1. CLASE HIJA: CargaAplazable
// ---------------------------------------------------------------------------

// La expresion public Carga establece una relacion de herencia
// entre la clase padre Carga y la clase hija CargaAplazable.
//
// En nuestro minimercado, el aire acondicionado y el calentador
// de agua son cargas aplazables porque pueden permanecer apagados
// temporalmente cuando las condiciones no son favorables.

class CargaAplazable : public Carga {

private:

    // -----------------------------------------------------------------------
    // 2. ATRIBUTOS PROPIOS DE LA CLASE
    // -----------------------------------------------------------------------

    // private indica que este atributo solamente puede ser
    // utilizado directamente dentro de esta clase.

    // Almacena la cantidad minima de horas que debe funcionar
    // diariamente una carga aplazable.
    //
    // Aire acondicionado: 6 horas diarias.
    // Calentador de agua: 2 horas diarias.
    //
    // En la EA3 utilizaremos este atributo para comprobar
    // cuantos dias de la semana cada equipo cumplio
    // sus horas minimas de funcionamiento.

    int horasMinimas;

public:

    // -----------------------------------------------------------------------
    // 3. CONSTRUCTOR DE LA CLASE HIJA
    // -----------------------------------------------------------------------

    // Recibe tres parametros:
    //
    // nombreCarga: nombre del equipo electrico.
    // potencia: potencia del equipo expresada en kW.
    // minimoHoras: cantidad minima de horas de uso diario.
    //
    // Los dos primeros parametros se envian al constructor
    // de la clase padre Carga.
    //
    // El tercer parametro inicializa el atributo propio
    // horasMinimas de la clase CargaAplazable.

    CargaAplazable(
        string nombreCarga,
        float potencia,
        int minimoHoras
    )
        : Carga(nombreCarga, potencia),
          horasMinimas(minimoHoras) {
    }

    // -----------------------------------------------------------------------
    // 4. IMPLEMENTACION DEL METODO debeEncender()
    // -----------------------------------------------------------------------

    // Este metodo sobrescribe el metodo virtual puro
    // declarado en la clase padre Carga.
    //
    // Recibe tres parametros:
    //
    // hora: hora del dia que se esta evaluando.
    // precio: precio de la energia en COP/kWh.
    // nivelEmbalses: porcentaje del nivel de los embalses.
    //
    // Retorna:
    // true  = la carga puede encenderse.
    // false = la carga debe aplazarse.
    //
    // override permite comprobar que estamos sobrescribiendo
    // correctamente el metodo virtual de la clase padre.
    //
    // De esta manera se aplica el polimorfismo.

    bool debeEncender(
        int hora,
        float precio,
        float nivelEmbalses
    ) override {

        // -------------------------------------------------------------------
        // 4.1. VERIFICAR SI ES HORA PICO
        // -------------------------------------------------------------------

        // El operador && significa Y logico.
        // Las dos condiciones deben cumplirse al mismo tiempo.
        //
        // La hora debe ser mayor o igual a 18
        // y menor o igual a 20.
        //
        // Se utilizan las constantes definidas en configuracion.h
        // para evitar escribir numeros magicos dentro del codigo.

        bool horaPico = (
            hora >= HORA_PICO_INICIO &&
            hora <= HORA_PICO_FIN
        );

        // -------------------------------------------------------------------
        // 4.2. VERIFICAR LAS CONDICIONES DE APLAZAMIENTO
        // -------------------------------------------------------------------

        // El operador || significa O logico.
        // Basta con que una de las condiciones sea verdadera
        // para que la carga deba aplazarse.
        //
        // Primera condicion:
        // Los embalses se encuentran por debajo del 40 %.
        //
        // Segunda condicion:
        // La hora evaluada pertenece a la franja de horas pico.
        //
        // Tercera condicion:
        // El precio de la energia supera los 800 COP/kWh.

        bool debeAplazarse = (
            nivelEmbalses < NIVEL_EMBALSE_ALERTA ||
            horaPico ||
            precio > PRECIO_CARO
        );

        // -------------------------------------------------------------------
        // 4.3. RETORNAR LA DECISION FINAL
        // -------------------------------------------------------------------

        // El operador ! representa la negacion logica.
        // Invierte el valor de una variable booleana.
        //
        // Si debeAplazarse es true, retorna false.
        // Si debeAplazarse es false, retorna true.
        //
        // Por lo tanto, la carga solamente puede encenderse
        // cuando ninguna condicion de aplazamiento se cumple.

        return !debeAplazarse;
    }

    // -----------------------------------------------------------------------
    // 5. METODO GETTER DE LAS HORAS MINIMAS
    // -----------------------------------------------------------------------

    // Permite consultar las horas minimas de funcionamiento
    // sin acceder directamente al atributo privado horasMinimas.
    //
    // Retorna un numero entero.
    //
    // const indica que este metodo no modifica los atributos
    // del objeto.
    //
    // En la EA3, la clase Negocio utilizara este metodo para
    // comprobar diariamente si cada carga aplazable cumplio
    // sus horas minimas de funcionamiento.

    int getHorasMinimas() const {
        return horasMinimas;
    }
};

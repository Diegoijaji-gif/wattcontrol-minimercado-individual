
// ============================================================================
// WattControl - Gestor inteligente de energia para un minimercado
// EA3 POO: funciones, sobrecarga, strings y matrices.
//
// Archivo: main.cpp
// Contiene la funcion principal del programa, la creacion
// de los objetos y el menu de opciones para el usuario.
// ============================================================================

// ---------------------------------------------------------------------------
// 1. INCLUSION DE ARCHIVOS DE CABECERA
// ---------------------------------------------------------------------------

// Contiene las librerias y constantes generales del proyecto.
#include "configuracion.h"

// Contiene las funciones propias, sobrecargadas y de validacion.
#include "funciones.h"

// Permite crear el objeto que representa la carga critica.
#include "CargaCritica.h"

// Permite crear los objetos que representan las cargas aplazables.
#include "CargaAplazable.h"

// Permite crear el objeto que administra los precios de energia.
#include "Mercado.h"

// Permite crear el negocio y administrar la simulacion semanal.
#include "Negocio.h"

// ---------------------------------------------------------------------------
// 2. FUNCION PRINCIPAL
// ---------------------------------------------------------------------------

// main() es el punto de entrada del programa.
// La ejecucion comienza desde esta funcion.
//
// int indica que la funcion retorna un numero entero
// al sistema operativo cuando finaliza el programa.

int main() {

    cout << "==============================================\n";
    cout << "               WATTCONTROL EA3                \n";
    cout << "     Gestor inteligente de energia semanal    \n";
    cout << "==============================================\n";

    // -----------------------------------------------------------------------
    // 3. SOLICITUD Y VALIDACION DE LOS NOMBRES
    // -----------------------------------------------------------------------

    // La funcion pedirNombre() solicita una cadena de texto,
    // comprueba que cumpla las condiciones y retorna el nombre valido.
    //
    // Internamente utiliza getline(), empty(), length(),
    // size() y at(), como solicita la EA3.
    //
    // Si el nombre no cumple las condiciones, la funcion
    // vuelve a solicitarlo hasta recibir un dato correcto.

    string nombreNegocio = pedirNombre(
        "Ingrese el nombre del negocio: "
    );

    string nombreResponsable = pedirNombre(
        "Ingrese el nombre del responsable: "
    );

    // -----------------------------------------------------------------------
    // 4. CREACION DEL OBJETO MERCADO
    // -----------------------------------------------------------------------

    // Se crea un objeto de tipo Mercado.
    //
    // Este objeto contiene la matriz PRECIOS[7][24]
    // con los 168 precios de energia del Anexo B.
    //
    // Se crea fuera del negocio para establecer
    // posteriormente una relacion de asociacion.

    Mercado mercado;

    // -----------------------------------------------------------------------
    // 5. CREACION DE LAS CARGAS ELECTRICAS
    // -----------------------------------------------------------------------

    // Las tres cargas se crean de manera independiente
    // utilizando las constantes de configuracion.h.
    //
    // Esto permitira establecer una relacion de agregacion
    // entre el negocio y los equipos electricos.

    // 5.1. Carga critica: refrigeradores.
    // Debe permanecer encendida durante la simulacion.

    CargaCritica refrigeradores(
        "Refrigeradores",
        POTENCIA_REFRIGERADORES
    );

    // 5.2. Carga aplazable: aire acondicionado.
    // Tiene una potencia de 3.5 kW y requiere
    // un minimo de 6 horas diarias de funcionamiento.

    CargaAplazable aire(
        "Aire acondicionado",
        POTENCIA_AIRE,
        HORAS_MINIMAS_AIRE
    );

    // 5.3. Carga aplazable: calentador de agua.
    // Tiene una potencia de 2 kW y requiere
    // un minimo de 2 horas diarias de funcionamiento.

    CargaAplazable calentador(
        "Calentador de agua",
        POTENCIA_CALENTADOR,
        HORAS_MINIMAS_CALENTADOR
    );

    // -----------------------------------------------------------------------
    // 6. CREACION DEL OBJETO NEGOCIO
    // -----------------------------------------------------------------------

    // El constructor de Negocio recibe tres parametros:
    //
    // nombreNegocio: nombre validado del negocio.
    // nombreResponsable: nombre validado del responsable.
    // &mercado: direccion de memoria del objeto Mercado.
    //
    // El operador & permite obtener la direccion de un objeto.
    //
    // ASOCIACION:
    // Negocio conoce al Mercado mediante un puntero,
    // pero no es propietario de dicho objeto.
    //
    // COMPOSICION:
    // Al crear el objeto Negocio, tambien se crea
    // automaticamente el objeto Medidor que contiene.

    Negocio minimercado(
        nombreNegocio,
        nombreResponsable,
        &mercado
    );

    // -----------------------------------------------------------------------
    // 7. AGREGACION DE LAS CARGAS
    // -----------------------------------------------------------------------

    // El metodo agregarCarga() recibe la direccion
    // de cada uno de los equipos electricos.
    //
    // Negocio almacena estas direcciones en un arreglo
    // de punteros de tipo Carga*.
    //
    // De esta manera puede administrar objetos de las
    // clases CargaCritica y CargaAplazable utilizando
    // un mismo arreglo y aplicando el polimorfismo.

    minimercado.agregarCarga(&refrigeradores);

    minimercado.agregarCarga(&aire);

    minimercado.agregarCarga(&calentador);

    // Muestra los datos del negocio, el responsable
    // y las cargas electricas registradas.

    minimercado.mostrarCargas();

    // -----------------------------------------------------------------------
    // 8. MENU PRINCIPAL
    // -----------------------------------------------------------------------

    // Variable que almacena la opcion seleccionada por el usuario.
    int opcion;

    // El ciclo do-while garantiza que el menu se muestre
    // al menos una vez.
    //
    // El menu se repetira mientras la opcion sea diferente de cero.

    do {

        cout << "\n============== MENU WATTCONTROL ==============\n";

        cout << "1. Ingresar lectura manual\n";
        cout << "2. Evaluar decision de cada carga\n";
        cout << "3. Simular la semana real (168 horas)\n";
        cout << "4. Ver reporte semanal\n";
        cout << "0. Salir del programa\n";

        cout << "==============================================\n";

        // Utiliza la funcion leerEntero() para evitar
        // que el programa acepte entradas no numericas
        // como opciones del menu.

        opcion = leerEntero("Seleccione una opcion: ");

        // switch permite ejecutar diferentes instrucciones
        // dependiendo del valor almacenado en opcion.

        switch (opcion) {

            // ---------------------------------------------------------------
            // OPCION 1: INGRESAR LECTURA MANUAL
            // ---------------------------------------------------------------

            case 1:

                // Solicita la hora, el precio de la energia
                // y el nivel de los embalses.
                //
                // La validacion se realiza dentro del metodo
                // ingresarLecturaManual() de la clase Negocio.

                minimercado.ingresarLecturaManual();

                break;

            // ---------------------------------------------------------------
            // OPCION 2: EVALUAR LAS CARGAS
            // ---------------------------------------------------------------

            case 2:

                // Evalua la lectura manual ingresada anteriormente.
                //
                // Aplica las reglas de funcionamiento mediante
                // el polimorfismo y verifica que no se supere
                // la potencia contratada del negocio.

                minimercado.evaluarLecturaManual();

                break;

            // ---------------------------------------------------------------
            // OPCION 3: SIMULAR LA SEMANA COMPLETA
            // ---------------------------------------------------------------

            case 3: {

                // Solicita un porcentaje de embalses
                // mediante la funcion leerEmbalses().
                //
                // La funcion garantiza que el valor ingresado
                // se encuentre entre 0 y 100.

                float embalses = leerEmbalses(
                    "Nivel de embalses para la semana (0 a 100 %): "
                );

                // Llama al metodo encargado de recorrer
                // los siete dias y las 24 horas de cada dia.
                //
                // La simulacion aplica las reglas de la EA2,
                // registra el consumo de energia y almacena
                // los costos en la matriz semanal.

                minimercado.simularSemana(embalses);

                break;
            }

            // ---------------------------------------------------------------
            // OPCION 4: MOSTRAR REPORTE SEMANAL
            // ---------------------------------------------------------------

            case 4:

                // Presenta los resultados de la ultima simulacion:
                //
                // - Costo de cada dia.
                // - Dia mas caro.
                // - Hora mas cara.
                // - Costo con gestor y sin gestor.
                // - Ahorro semanal y proyeccion mensual.
                // - Consumo de energia.
                // - Cumplimiento de las horas minimas.

                minimercado.mostrarResumen();

                break;

            // ---------------------------------------------------------------
            // OPCION 0: SALIR DEL PROGRAMA
            // ---------------------------------------------------------------

            case 0:

                cout << "\nGracias por utilizar WattControl.\n";
                cout << "El programa ha finalizado correctamente.\n";

                break;

            // ---------------------------------------------------------------
            // OPCION NO VALIDA
            // ---------------------------------------------------------------

            default:

                // default se ejecuta cuando el usuario
                // ingresa una opcion que no existe en el menu.

                cout << "Opcion invalida. Intente nuevamente.\n";

                break;
        }

    } while (opcion != 0);

    // -----------------------------------------------------------------------
    // 9. FINALIZACION DEL PROGRAMA
    // -----------------------------------------------------------------------

    // return 0 indica al sistema operativo que el programa
    // termino correctamente.

    return 0;
}

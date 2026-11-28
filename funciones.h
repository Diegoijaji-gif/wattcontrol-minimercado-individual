
// ============================================================================
// WattControl - Gestor inteligente de energia para un minimercado
// EA3 POO: funciones, sobrecarga, strings y matrices.
//
// Archivo: funciones.h
// Contiene las funciones de calculo, sobrecarga y validacion
// de los datos ingresados por el usuario.
// ============================================================================

// Evita que este archivo se incluya mas de una vez.
#pragma once

// Incluye las librerias y constantes generales del proyecto.
// Las comillas indican que es un archivo de nuestro propio proyecto.
#include "configuracion.h"

// ---------------------------------------------------------------------------
// 1. FUNCIONES PROPIAS Y SOBRECARGA
// ---------------------------------------------------------------------------

// Una funcion es un bloque de codigo que realiza una tarea especifica.
// Puede recibir datos mediante parametros y devolver un resultado
// mediante la instruccion return.

// inline permite definir estas funciones en un archivo de cabecera
// sin generar definiciones duplicadas al incluirlo en varios archivos.

// PRIMERA VERSION DE costo():
// Calcula el costo de una carga electrica durante una hora.
//
// Parametros:
// potenciaKW: potencia de la carga en kilovatios.
// precio: precio de la energia en COP/kWh.
//
// Retorna el costo de funcionamiento durante una hora en pesos colombianos.

inline float costo(float potenciaKW, float precio) {
    return potenciaKW * precio;
}

// SEGUNDA VERSION DE costo():
// Calcula el costo acumulado de varias horas o dias.
//
// Esta funcion tiene el mismo nombre que la anterior,
// pero recibe parametros diferentes. Esto se conoce como sobrecarga.
//
// costos[]: arreglo que contiene los costos que se desean sumar.
// n: cantidad de elementos del arreglo.
// const evita que la funcion modifique los datos del arreglo.

inline float costo(const float costos[], int n) {

    // Variable acumuladora que comienza en cero.
    float total = 0.0f;

    // Recorre todas las posiciones del arreglo.
    for (int i = 0; i < n; i++) {

        // Acumula el costo de cada posicion.
        total += costos[i];
    }

    // Devuelve la suma de todos los costos.
    return total;
}

// ---------------------------------------------------------------------------
// 2. FUNCION PARA CALCULAR EL PROMEDIO
// ---------------------------------------------------------------------------

// Calcula el promedio de los valores almacenados en un arreglo.
// Recibe el arreglo de datos y su cantidad de elementos.
//
// Reutiliza la segunda version de costo() para sumar los valores,
// evitando repetir el mismo ciclo for.

inline float promedio(const float datos[], int n) {

    // Evita realizar una division entre cero.
    if (n <= 0) {
        return 0.0f;
    }

    // Promedio = suma de los valores / cantidad de elementos.
    return costo(datos, n) / n;
}

// ---------------------------------------------------------------------------
// 3. FUNCION PARA ENCONTRAR EL VALOR MAYOR
// ---------------------------------------------------------------------------

// Busca la posicion donde se encuentra el valor mas alto
// dentro de un arreglo.
//
// No devuelve directamente el valor mayor, sino su indice.
// Esto permitira identificar el dia o la hora mas cara.

inline int posicionMaximo(const float datos[], int n) {

    // Si el arreglo no tiene elementos, devuelve -1
    // para indicar que no existe una posicion valida.
    if (n <= 0) {
        return -1;
    }

    // Inicialmente supone que el mayor esta en la posicion cero.
    int posicion = 0;

    // Comienza desde la posicion 1 porque la posicion 0
    // ya se tomo como referencia.
    for (int i = 1; i < n; i++) {

        // Compara el valor actual con el mayor encontrado.
        if (datos[i] > datos[posicion]) {

            // Guarda la posicion del nuevo valor mayor.
            posicion = i;
        }
    }

    // Retorna el indice donde se encuentra el mayor valor.
    return posicion;
}

// ---------------------------------------------------------------------------
// 4. FUNCION PARA CALCULAR EL PORCENTAJE DE AHORRO
// ---------------------------------------------------------------------------

// Compara el costo de energia sin utilizar el gestor
// con el costo obtenido al utilizar WattControl.
//
// Retorna el porcentaje de ahorro economico.

inline float porcentajeAhorro(float sinGestor, float conGestor) {

    // Evita una division entre cero.
    if (sinGestor <= 0.0f) {
        return 0.0f;
    }

    // Calcula la diferencia entre los dos costos.
    float ahorro = sinGestor - conGestor;

    // Convierte la diferencia en un porcentaje.
    return (ahorro / sinGestor) * 100.0f;
}

// ---------------------------------------------------------------------------
// 5. VALIDACION DE TEXTOS MEDIANTE STRING
// ---------------------------------------------------------------------------

// Comprueba si el nombre del negocio o del responsable es valido.
//
// Condiciones:
// 1. No puede estar vacio.
// 2. Debe tener al menos tres letras.
// 3. Debe comenzar con una letra mayuscula.
//
// Si encuentra un error, devuelve un mensaje.
// Si el nombre es correcto, devuelve una cadena vacia "".

inline string problemaNombre(const string& nombre) {

    // empty() devuelve true si la cadena no contiene caracteres.
    if (nombre.empty()) {
        return "no puede estar vacio";
    }

    // length() devuelve la cantidad de caracteres de la cadena.
    if (nombre.length() < 3) {
        return "debe tener minimo 3 letras";
    }

    // at(0) permite acceder al primer caracter del nombre.
    // isupper() verifica si el caracter es una letra mayuscula.
    // El operador ! niega el resultado de la condicion.
    // static_cast<unsigned char> permite pasar el caracter
    // de forma segura a las funciones de cctype.
    if (!isupper(static_cast<unsigned char>(nombre.at(0)))) {
        return "debe comenzar con una letra mayuscula";
    }

    // Contador para comprobar que existan al menos tres letras.
    int cantidadLetras = 0;

    // size() devuelve la longitud de la cadena,
    // al igual que length().
    for (size_t i = 0; i < nombre.size(); i++) {

        // isalpha() verifica si el caracter es una letra.
        if (isalpha(static_cast<unsigned char>(nombre.at(i)))) {
            cantidadLetras++;
        }
    }

    // Evita aceptar nombres como A12 o A seguido de espacios.
    if (cantidadLetras < 3) {
        return "debe contener minimo 3 letras";
    }

    // Una cadena vacia indica que no se encontraron errores.
    return "";
}

// ---------------------------------------------------------------------------
// 6. FUNCION PARA SOLICITAR Y VALIDAR UN NOMBRE
// ---------------------------------------------------------------------------

// Solicita un nombre mediante un mensaje recibido como parametro.
// Repite la solicitud hasta que el nombre cumpla las condiciones.
//
// Esta misma funcion se utilizara para solicitar el nombre
// del minimercado y el nombre de su responsable.

inline string pedirNombre(const string& mensaje) {

    // Almacena el nombre ingresado por el usuario.
    string nombre;

    // Almacena el mensaje de error, si existe.
    string problema;

    // do-while ejecuta la solicitud al menos una vez.
    do {

        cout << mensaje;

        // getline() permite leer una linea completa,
        // incluyendo los espacios entre palabras.
        if (!getline(cin, nombre)) {
            cout << "\nFin de la entrada.\n";
            exit(0);
        }

        // Llama a la funcion encargada de validar el nombre.
        problema = problemaNombre(nombre);

        // Si existe un problema, muestra el mensaje correspondiente.
        if (problema != "") {
            cout << "El nombre " << problema << ".\n";
        }

    } while (problema != "");

    // Devuelve el nombre cuando cumple todas las condiciones.
    return nombre;
}

// ---------------------------------------------------------------------------
// 7. VALIDACION DE NUMEROS ENTEROS
// ---------------------------------------------------------------------------

// Funcion reutilizada de la EA2.
// Solicita un numero entero y repite la pregunta
// cuando cin detecta una entrada incorrecta.

inline int leerEntero(const string& mensaje) {

    int valor;

    // Ciclo que se repite hasta obtener un dato valido.
    while (true) {

        cout << mensaje;

        // Comprueba si cin pudo leer correctamente un entero.
        if (cin >> valor) {

            // Descarta los caracteres restantes de la linea,
            // incluyendo el salto de linea.
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            return valor;
        }

        // eof() detecta el final de la entrada de datos.
        if (cin.eof()) {
            cout << "\nFin de la entrada. El programa terminara.\n";
            exit(0);
        }

        cout << "Entrada invalida. Escriba un numero entero.\n";

        // clear() elimina el estado de error de cin.
        cin.clear();

        // ignore() descarta la entrada incorrecta.
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// ---------------------------------------------------------------------------
// 8. VALIDACION DEL PRECIO DE ENERGIA
// ---------------------------------------------------------------------------

// Funcion reutilizada de la EA2.
// Solicita un precio numerico, finito y mayor que cero.
// El precio se expresa en COP/kWh.

inline float leerPrecio(const string& mensaje) {

    float valor;

    while (true) {

        cout << mensaje;

        // Comprueba si se ingreso un valor numerico.
        if (cin >> valor) {

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            // isfinite() verifica que el numero no sea infinito
            // ni un valor numerico indefinido (NaN).
            if (isfinite(valor) && valor > 0.0f) {
                return valor;
            }

            cout << "El precio debe ser mayor que cero.\n";

        } else {

            if (cin.eof()) {
                cout << "\nFin de la entrada.\n";
                exit(0);
            }

            cout << "Entrada invalida. Escriba un valor numerico.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// ---------------------------------------------------------------------------
// 9. VALIDACION DEL NIVEL DE LOS EMBALSES
// ---------------------------------------------------------------------------

// Funcion reutilizada de la EA2.
// Solicita un porcentaje numerico entre 0 y 100,
// incluyendo ambos valores.

inline float leerEmbalses(const string& mensaje) {

    float valor;

    while (true) {

        cout << mensaje;

        // Comprueba si la entrada es numerica.
        if (cin >> valor) {

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            // El operador && exige que todas las condiciones
            // se cumplan para aceptar el porcentaje.
            if (isfinite(valor) && valor >= 0.0f && valor <= 100.0f) {
                return valor;
            }

            cout << "Nivel invalido. Debe estar entre 0 y 100.\n";

        } else {

            if (cin.eof()) {
                cout << "\nFin de la entrada.\n";
                exit(0);
            }

            cout << "Entrada invalida. Escriba un porcentaje numerico.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

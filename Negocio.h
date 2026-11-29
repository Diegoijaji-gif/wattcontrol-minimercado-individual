// ============================================================================
// WattControl - Gestor inteligente de energia para un minimercado
// EA3 POO: funciones, sobrecarga, strings y matrices.
// Archivo: Negocio.h
// Administra las cargas, la simulacion semanal y el reporte de resultados.
// ============================================================================
#pragma once

#include "Carga.h"          // Agregacion: arreglo de punteros a Carga.
#include "CargaCritica.h"   // Identifica las cargas criticas ante una falla.
#include "CargaAplazable.h" // Consulta las horas minimas y la potencia aplazable.
#include "Medidor.h"        // Composicion: medidor propio del negocio.
#include "Mercado.h"        // Asociacion: consulta los precios de energia.
#include "funciones.h"      // Funciones de calculo y validacion.

class Negocio {
private:
    // 1. DATOS Y RELACIONES DE POO
    string nombre;
    string responsable;
    Medidor medidor;             // Composicion: pertenece al negocio.
    Carga* cargas[MAX_CARGAS];   // Agregacion: objetos creados fuera de Negocio.
    int cantidadCargas;
    Mercado* mercado;           // Asociacion: mercado creado fuera de Negocio.

    // 2. RESULTADOS DE LA SIMULACION
    // Cada fila representa un dia y cada columna una hora.
    float costos[DIAS_SEMANA][HORAS_DIA]; // Costo con gestor en COP.

    // Guarda las horas de uso de cada carga por separado para cada dia.
    // Fila = dia; columna = posicion de la carga en el arreglo cargas.
    int horasPorDia[DIAS_SEMANA][MAX_CARGAS];
    float costoSinGestor;
    int horasSimuladas;
    int fallasLectura;
    int emergencias;
    bool existeSimulacion;

    // 3. METODOS INTERNOS DE APOYO
    // Suma las potencias de todas las cargas registradas.
    float potenciaInstalada() const {
        float total = 0.0f;
        for (int i = 0; i < cantidadCargas; i++) {
            total += cargas[i]->getPotencia();
        }
        return total;
    }

    // Reinicia los acumuladores antes de una nueva simulacion semanal.
    void reiniciarSimulacion() {
        medidor.reiniciar();
        for (int i = 0; i < cantidadCargas; i++) {
            cargas[i]->reiniciarEstadisticas();
        }
        for (int dia = 0; dia < DIAS_SEMANA; dia++) {
            for (int hora = 0; hora < HORAS_DIA; hora++) {
                costos[dia][hora] = 0.0f;
            }
            for (int i = 0; i < MAX_CARGAS; i++) {
                horasPorDia[dia][i] = 0;
            }
        }
        costoSinGestor = 0.0f;
        horasSimuladas = 0;
        fallasLectura = 0;
        emergencias = 0;
        existeSimulacion = false;
    }

    // Aplica las reglas de EA2 mediante polimorfismo.
    // Retorna true si tuvo que apagar una carga por exceso de potencia.
    bool aplicarReglas(int hora, float precio, float embalses) {
        float potenciaEncendida = 0.0f;
        for (int i = 0; i < cantidadCargas; i++) {
            // Cada clase hija ejecuta su propia version de debeEncender().
            if (cargas[i]->debeEncender(hora, precio, embalses)) {
                cargas[i]->encender();
                potenciaEncendida += cargas[i]->getPotencia();
            } else {
                cargas[i]->apagar();
            }
        }

        // Si todas las cargas suman mas de 7 kW, se apaga la
        // carga aplazable encendida de mayor potencia, como en EA2.
        if (potenciaEncendida > POTENCIA_CONTRATADA) {
            int indiceMayor = -1;
            float mayorPotencia = 0.0f;
            for (int i = 0; i < cantidadCargas; i++) {
                // dynamic_cast permite comprobar el tipo real del objeto.
                CargaAplazable* aplazable =
                    dynamic_cast<CargaAplazable*>(cargas[i]);
                if (aplazable != nullptr && cargas[i]->estaEncendida() &&
                    cargas[i]->getPotencia() > mayorPotencia) {
                    mayorPotencia = cargas[i]->getPotencia();
                    indiceMayor = i;
                }
            }
            if (indiceMayor != -1) {
                cargas[indiceMayor]->apagar();
                return true;
            }
        }
        return false;
    }

    // Ante una falla de lectura, solo funcionan las cargas criticas.
    void operarSoloCriticas() {
        for (int i = 0; i < cantidadCargas; i++) {
            if (dynamic_cast<CargaCritica*>(cargas[i]) != nullptr) {
                cargas[i]->encender();
            } else {
                cargas[i]->apagar();
            }
        }
    }

    // Registra una hora de consumo DESPUES de decidir que equipos funcionan.
    // Retorna el costo de esa hora para guardarlo en la matriz costos.
    float registrarConsumo(int dia, float precio) {
        float costoHora = 0.0f;
        for (int i = 0; i < cantidadCargas; i++) {
            if (cargas[i]->estaEncendida()) {
                cargas[i]->registrarUsoHora();
                horasPorDia[dia][i]++;
                medidor.registrar(cargas[i]->getPotencia(), precio);
                // Primera version de la funcion sobrecargada costo().
                costoHora += costo(cargas[i]->getPotencia(), precio);
            }
        }
        horasSimuladas++;
        return costoHora;
    }

public:
    // 4. CONSTRUCTOR Y AGREGACION
    // Recibe los nombres validados y la direccion del mercado externo.
    Negocio(string nombreNegocio, string nombreResponsable, Mercado* mercadoExterno)
        : nombre(nombreNegocio), responsable(nombreResponsable), cargas{},
          cantidadCargas(0), mercado(mercadoExterno), costos{}, horasPorDia{},
          costoSinGestor(0.0f), horasSimuladas(0), fallasLectura(0),
          emergencias(0), existeSimulacion(false) {}

    // Guarda la direccion de una carga creada en main().
    void agregarCarga(Carga* carga) {
        if (carga != nullptr && cantidadCargas < MAX_CARGAS) {
            cargas[cantidadCargas] = carga;
            cantidadCargas++;
        } else {
            cout << "No se pudo agregar la carga.\n";
        }
    }

    void mostrarCargas() const {
        cout << "\nNegocio: " << nombre << "\nResponsable: " << responsable << "\n";
        for (int i = 0; i < cantidadCargas; i++) {
            cout << " - " << cargas[i]->getNombre() << ": "
                 << cargas[i]->getPotencia() << " kW\n";
        }
    }

    // 5. LECTURA MANUAL (funcionalidad conservada de EA2)
    void guardarLecturaManual(int hora, float precio, float embalses) {
        mercado->guardarLectura(hora, precio, embalses);
    }

    // Solicita y valida los datos sin extender el codigo de main().
    void ingresarLecturaManual() {
        int hora;
        do {
            hora = leerEntero("Hora (0 a 23): ");
            if (hora < 0 || hora >= HORAS_DIA) {
                cout << "Hora invalida.\n";
            }
        } while (hora < 0 || hora >= HORAS_DIA);
        float precio = leerPrecio("Precio (COP/kWh): ");
        float embalses = leerEmbalses("Nivel de embalses (0 a 100 %): ");
        guardarLecturaManual(hora, precio, embalses);
        cout << "Lectura guardada correctamente.\n";
    }

    // Evalua las decisiones sin registrar consumo ni alterar el reporte semanal.
    void evaluarLecturaManual() {
        if (!mercado->tieneLecturaManual()) {
            cout << "Primero ingrese una lectura con la opcion 1.\n";
            return;
        }
        int hora = mercado->getHoraManual();
        float precio = mercado->getPrecioManual();
        float embalses = mercado->getEmbalsesManual();
        if (precio > PRECIO_EMERGENCIA && embalses < NIVEL_EMBALSE_ALERTA) {
            cout << "EMERGENCIA DE RACIONAMIENTO.\n";
        }
        if (aplicarReglas(hora, precio, embalses)) {
            cout << "ALERTA: se apaga la aplazable de mayor potencia.\n";
        }
        for (int i = 0; i < cantidadCargas; i++) {
            cout << cargas[i]->getNombre() << ": "
                 << (cargas[i]->estaEncendida() ? "ENCENDIDA" : "APAGADA") << "\n";
        }
    }

    // 6. SIMULACION SEMANAL
    void simularSemana(float nivelEmbalses) {
        reiniciarSimulacion();
        mercado->establecerNivelEmbalses(nivelEmbalses);
        float potenciaTotal = potenciaInstalada();

        cout << "\nSIMULACION DEL 21 AL 27 DE SEPTIEMBRE DE 2026\n";
        cout << "Nivel de embalses: " << mercado->getNivelEmbalses() << "%\n";

        // FOR EXTERNO: recorre los 7 dias (filas).
        for (int dia = 0; dia < DIAS_SEMANA; dia++) {
            int alertasPotencia = 0;
            int emergenciasDia = 0;
            int fallasDia = 0;

            // FOR INTERNO: recorre las 24 horas (columnas).
            for (int hora = 0; hora < HORAS_DIA; hora++) {
                float precio = mercado->precio(dia, hora);

                // Sin gestor: todas las cargas encendidas durante esa hora.
                costoSinGestor += costo(potenciaTotal, precio);

                // EA3 requiere completar las 168 horas. En emergencia se
                // registra la alerta y se mantienen solo las cargas criticas.
                if (precio > PRECIO_EMERGENCIA && nivelEmbalses < NIVEL_EMBALSE_ALERTA) {
                    emergencias++;
                    emergenciasDia++;
                }

                // Falla simulada cada 20 horas, de forma reproducible.
                // El precio real se conoce para contabilizar la energia,
                // pero el gestor no lo usa para decidir en esa hora.
                int numeroHora = dia * HORAS_DIA + hora + 1;
                if (numeroHora % FALLA_CADA == 0) {
                    fallasLectura++;
                    fallasDia++;
                    operarSoloCriticas();
                    costos[dia][hora] = registrarConsumo(dia, precio);
                    continue; // Pasa a la siguiente hora sin evaluar reglas normales.
                }

                // En una emergencia las reglas normales ya aplazan ambas cargas.
                if (aplicarReglas(hora, precio, nivelEmbalses)) {
                    alertasPotencia++;
                }
                costos[dia][hora] = registrarConsumo(dia, precio);
            }

            // Segunda version de costo(): suma las 24 columnas de una fila.
            cout << DIAS[dia] << ": $" << fixed << setprecision(2)
                 << costo(costos[dia], HORAS_DIA) << " COP\n";
            if (alertasPotencia > 0) {
                cout << "  ALERTA de potencia: " << alertasPotencia << " horas.\n";
            }
            if (emergenciasDia > 0) {
                cout << "  EMERGENCIA DE RACIONAMIENTO: " << emergenciasDia << " horas.\n";
            }
            if (fallasDia > 0) {
                cout << "  Fallas simuladas de lectura: " << fallasDia << "\n";
            }
            // Comprueba las horas minimas al terminar cada dia, como en EA2.
            for (int i = 0; i < cantidadCargas; i++) {
                CargaAplazable* aplazable = dynamic_cast<CargaAplazable*>(cargas[i]);
                if (aplazable != nullptr &&
                    horasPorDia[dia][i] < aplazable->getHorasMinimas()) {
                    cout << "  ALERTA: produccion incompleta - "
                         << cargas[i]->getNombre() << "\n";
                }
            }
        }
        existeSimulacion = true;
        cout << "\nSimulacion terminada. Consulte el reporte semanal (opcion 4).\n";
    }

    // 7. REPORTE SEMANAL
    void mostrarResumen() const {
        if (!existeSimulacion) {
            cout << "Primero realice la simulacion semanal (opcion 3).\n";
            return;
        }

        // Arreglo de 7 valores: uno por cada costo diario con gestor.
        float costosDias[DIAS_SEMANA];
        // Arreglo auxiliar para identificar el mayor precio de toda la semana.
        float preciosMaximos[DIAS_SEMANA];
        int horasMaximas[DIAS_SEMANA];

        cout << "\n=========== REPORTE SEMANAL WATTCONTROL ===========\n";
        cout << "Negocio: " << nombre << "\nResponsable: " << responsable << "\n";
        cout << "Horas simuladas: " << horasSimuladas << " de "
             << DIAS_SEMANA * HORAS_DIA << "\n";
        cout << "Fallas simuladas: " << fallasLectura
             << " | Horas de emergencia: " << emergencias << "\n\n";
        cout << left << setw(15) << "Dia" << right << setw(18) << "Costo con gestor" << "\n";
        cout << string(33, '-') << "\n";
        for (int dia = 0; dia < DIAS_SEMANA; dia++) {
            costosDias[dia] = costo(costos[dia], HORAS_DIA);
            cout << left << setw(15) << DIAS[dia] << right << setw(18)
                 << fixed << setprecision(2) << costosDias[dia] << "\n";

            // Copia los precios del dia a un arreglo para buscar su maximo.
            float preciosDia[HORAS_DIA];
            for (int hora = 0; hora < HORAS_DIA; hora++) {
                preciosDia[hora] = mercado->precio(dia, hora);
            }
            horasMaximas[dia] = posicionMaximo(preciosDia, HORAS_DIA);
            preciosMaximos[dia] = preciosDia[horasMaximas[dia]];
        }

        // Dia con mayor gasto real y hora con mayor tarifa de energia.
        int diaMasCaro = posicionMaximo(costosDias, DIAS_SEMANA);
        int diaPrecioMaximo = posicionMaximo(preciosMaximos, DIAS_SEMANA);
        cout << "\nDia mas caro con gestor: " << DIAS[diaMasCaro]
             << " ($" << costosDias[diaMasCaro] << " COP)\n";
        cout << "Hora de mayor precio de energia: " << DIAS[diaPrecioMaximo]
             << " a las " << horasMaximas[diaPrecioMaximo] << ":00 ($"
             << preciosMaximos[diaPrecioMaximo] << " COP/kWh)\n";
        // La mayor tarifa no siempre coincide con la hora de mayor gasto.
        // Buscamos tambien la posicion de mayor costo con gestor.
        int diaMayorGasto = 0;
        int horaMayorGasto = 0;
        for (int dia = 0; dia < DIAS_SEMANA; dia++) {
            int hora = posicionMaximo(costos[dia], HORAS_DIA);
            if (costos[dia][hora] > costos[diaMayorGasto][horaMayorGasto]) {
                diaMayorGasto = dia;
                horaMayorGasto = hora;
            }
        }
        cout << "Hora de mayor gasto con gestor: " << DIAS[diaMayorGasto]
             << " a las " << horaMayorGasto << ":00 ($"
             << costos[diaMayorGasto][horaMayorGasto] << " COP)\n";
        cout << "Costo diario promedio: $" << promedio(costosDias, DIAS_SEMANA) << " COP\n";

        // La matriz de costos se utiliza para calcular el total semanal.
        float costoConGestor = costo(costosDias, DIAS_SEMANA);
        float ahorroSemanal = costoSinGestor - costoConGestor;
        cout << "\nEnergia total: " << medidor.getEnergiaTotal() << " kWh\n";
        cout << "Costo con gestor: $" << costoConGestor << " COP\n";
        cout << "Costo sin gestor: $" << costoSinGestor << " COP\n";
        cout << "Ahorro semanal: $" << ahorroSemanal << " COP ("
             << porcentajeAhorro(costoSinGestor, costoConGestor) << "%)\n";
        cout << "Ahorro mensual proyectado: $" << ahorroSemanal * SEMANAS_MES << " COP\n";
        cout << "\nEl escenario sin gestor supone todas las cargas encendidas.\n";
        cout << "El ahorro no implica que se cumplan las horas minimas.\n";

        // 8. CUMPLIMIENTO DE HORAS MINIMAS
        cout << "\nUSO Y CUMPLIMIENTO DE LAS CARGAS\n";
        for (int i = 0; i < cantidadCargas; i++) {
            cout << cargas[i]->getNombre() << ": " << cargas[i]->getHorasUso()
                 << " h, " << cargas[i]->getEnergiaKWh() << " kWh\n";
            CargaAplazable* aplazable = dynamic_cast<CargaAplazable*>(cargas[i]);
            if (aplazable != nullptr) {
                int diasCumplidos = 0;
                for (int dia = 0; dia < DIAS_SEMANA; dia++) {
                    if (horasPorDia[dia][i] >= aplazable->getHorasMinimas()) {
                        diasCumplidos++;
                    }
                }
                cout << "  Minimo diario: " << aplazable->getHorasMinimas() << " h.\n";
                cout << "  Dias cumplidos: " << diasCumplidos << "/" << DIAS_SEMANA << "\n";
                if (diasCumplidos < DIAS_SEMANA) {
                    cout << "  ALERTA: produccion incompleta.\n";
                }
            }
        }
        cout << "===================================================\n";
    }
};

WattControl v3 – Sistema de gestión energética para minimercado
Información del estudiante
- Estudiante: Diego Fernando Daza Ijaji
- Asignatura: Programación Orientada a Objetos
- Institución: IU Digital de Antioquia
- Evidencia: EA3. WattControl: una semana real con funciones, sobrecarga y matrices
- Negocio asignado: Minimercado (dígito 9)
- Modalidad: Individual
Descripción del proyecto
WattControl es un gestor de energía desarrollado en C++ que analiza los precios horarios de la energía, el nivel de los embalses y la potencia contratada de un minimercado. Su finalidad es reducir el costo energético sin interrumpir la carga crítica y evaluar el cumplimiento de las horas mínimas de funcionamiento de las cargas aplazables.

La EA3 amplía la versión de la EA2 para simular una semana completa, incorporar funciones propias y sobrecarga, validar cadenas de texto y almacenar los precios y costos en matrices.
Especificaciones del negocio
Carga	Tipo	Potencia	Horas mínimas diarias
Refrigeradores	Crítica	2,5 kW	24
Aire acondicionado	Aplazable	3,5 kW	6
Calentador de agua	Aplazable	2,0 kW	2


- Potencia instalada: 8 kW.
- Potencia contratada: 7 kW.
- Precio caro: superior a 800 COP/kWh.
- Nivel de embalses de alerta: inferior al 40 %.
- Hora pico: horas 18, 19 y 20.
- Emergencia: precio superior a 1.500 COP/kWh y embalses inferiores al 40 %.
La potencia y el umbral de precio corresponden a la tabla del minimercado del proyecto de aula; las horas mínimas se conservan del código de la EA2.
Estructura del programa
wattcontrol-minimercado-individual/

├── configuracion.h
├── funciones.h
├── Carga.h
├── CargaCritica.h
├── CargaAplazable.h
├── Medidor.h
├── Mercado.h
├── Negocio.h
├── main.cpp
├── README.md
└── .gitignore

Programación orientada a objetos
Concepto	Implementación
Herencia	CargaCritica y CargaAplazable heredan de la clase abstracta Carga.
Polimorfismo	Cada tipo de carga implementa debeEncender() y Negocio utiliza punteros Carga*.
Composición	Negocio contiene un objeto Medidor.
Agregación	Negocio administra las cargas creadas en main.cpp mediante punteros.
Asociación	Negocio consulta un objeto Mercado externo mediante un puntero.


Funcionalidades de la EA3
- Matriz PRECIOS[7][24] en Mercado, con los precios del Anexo B del proyecto de aula (XM, 21 al 27 de septiembre de 2026).
- Método precio(int dia, int hora) para consultar un precio de la matriz.
- Matriz costos[7][24] en Negocio, recorrida mediante ciclos anidados para simular la semana y elaborar el reporte.
- Funciones propias como promedio(), posicionMaximo(), porcentajeAhorro() y problemaNombre().
- Sobrecarga de costo(float potenciaKW, float precio) y costo(const float costos[], int n) para calcular el costo de una hora o sumar un arreglo de costos.
- Validación de nombres con empty(), length(), size() y at().
- Validación de entradas numéricas completas mediante getline() e istringstream, con verificación de rangos.
- Reporte de costos diarios, día de mayor gasto, hora de mayor precio y de mayor gasto, energía consumida, ahorro semanal, proyección mensual y cumplimiento de horas mínimas.
Compilación y ejecución
Entorno: Visual Studio Code, C++11 y compilador g++ de MSYS2 (MinGW-w64).

El archivo principal es main.cpp. Los archivos de cabecera se incluyen desde el código; no deben compilarse como programas independientes. El ejecutable no se versiona en Git.
Menú principal
Opción	Función
1	Ingresar lectura manual.
2	Evaluar decisión de cada carga.
3	Simular la semana real (168 horas).
4	Ver reporte semanal.
0	Salir del programa.

En ambos escenarios, la hora de mayor precio de la energía fue el miércoles a las 18:00, con 1.612 COP/kWh.
Supuestos y limitaciones de la simulación
- Los precios horarios corresponden al Anexo B suministrado en el proyecto de aula. El nivel de embalses es un valor ingresado por el usuario y se mantiene constante durante la semana; no representa una serie histórica medida.
- Las fallas de lectura se simulan de forma determinista cada 20 horas. Durante ellas solo opera la carga crítica; se utiliza el precio de la matriz para calcular su costo.
- Para completar las 168 horas exigidas por la EA3, la emergencia de racionamiento se registra y mantiene encendida solo la carga crítica, en lugar de terminar anticipadamente la simulación como en la EA2.
- El escenario sin gestor supone las tres cargas encendidas durante toda la semana (8 kW). Es una referencia teórica que supera la potencia contratada, no un escenario operativo admisible bajo ese límite.
- La proyección mensual equivale a cuatro semanas iguales. Los costos se calculan con los precios de bolsa del ejercicio, no con la tarifa final de una factura comercial.
- El aire acondicionado no cumple sus horas mínimas: cuando ambas cargas aplazables pueden encenderse, la regla de potencia desconecta la de mayor potencia. Un posible cambio futuro sería alternar las cargas aplazables sin superar 7 kW.
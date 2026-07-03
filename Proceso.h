#ifndef PROCESO_H
#define PROCESO_H

#include <string>

/**
 * Representa un proceso del sistema con todos los atributos
 * que llegan desde el archivo de entrada, mas las metricas
 * que se calculan durante la simulacion (WT, CT, RT, TAT).
 */
class Proceso {
public:
    std::string etiqueta;   // Identificador del proceso (A, p1, proc1, ...)
    double bt;               // Burst Time original (tiempo total de CPU requerido)
    double at;                // Arrival Time (tiempo de llegada al sistema)
    int queue;                 // Cola a la que pertenece (1, 2 o 3)
    int priority;               // Prioridad dentro de su cola (5 = mas alta, 1 = mas baja)

    double remaining;      // Tiempo de CPU que le falta por ejecutar
    double waitTime;        // WT: tiempo total en espera
    double completionTime; // CT: instante en que termina
    double responseTime;   // RT: tiempo hasta la primera vez que recibe CPU
    double turnaroundTime; // TAT: CT - AT

    Proceso(std::string etiqueta, double bt, double at, int queue, int priority);
};

#endif // PROCESO_H

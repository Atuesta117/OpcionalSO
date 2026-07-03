#ifndef PLANIFICADORMLQ_H
#define PLANIFICADORMLQ_H

#include <string>
#include <vector>
#include "Proceso.h"
#include "Cola.h"

/**
 * Orquesta la simulacion completa de MLQ con el esquema:
 *   Cola 1 -> RR(3)
 *   Cola 2 -> RR(5)
 *   Cola 3 -> Priority
 *
 * Las colas tienen prioridad fija y expropiativa entre ellas: mientras
 * la cola 1 tenga procesos listos, la CPU es para la cola 1; si la 1
 * esta vacia se atiende la 2; si ambas estan vacias se atiende la 3.
 * La llegada de un proceso a una cola de mayor prioridad interrumpe
 * de inmediato lo que se este ejecutando en una cola de menor prioridad.
 */
class PlanificadorMLQ {
private:
    std::vector<Proceso*> procesos;           // Todos los procesos (orden del archivo)
    std::vector<Proceso*> procesosPorLlegada;  // Mismos procesos, ordenados por AT
    std::vector<Cola*> colas;                   // colas[0]=nivel1, colas[1]=nivel2, colas[2]=nivel3
    std::string nombreArchivoEntrada;

public:
    PlanificadorMLQ();
    ~PlanificadorMLQ();

    void cargarProcesos(const std::string& rutaArchivo);
    void ejecutar();
    void generarSalida(const std::string& rutaArchivo);
};

#endif // PLANIFICADORMLQ_H

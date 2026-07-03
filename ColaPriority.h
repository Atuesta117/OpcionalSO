#ifndef COLAPRIORITY_H
#define COLAPRIORITY_H

#include "Cola.h"

/**
 * Cola con politica de prioridad (no expropiativa dentro del propio
 * nivel: un proceso solo suelta la CPU si termina o si una cola de
 * mayor nivel lo interrumpe). Se elige siempre el proceso listo con
 * mayor valor de prioridad (5 = mas alta). En caso de empate gana el
 * que llego primero (FCFS), gracias a que la cola se recorre en el
 * mismo orden en que los procesos fueron admitidos.
 */
class ColaPriority : public Cola {
public:
    explicit ColaPriority(int nivel);

    Proceso* seleccionarProceso() override;
    void procesoEjecutado(Proceso* p, ResultadoEjecucion resultado) override;
};

#endif // COLAPRIORITY_H

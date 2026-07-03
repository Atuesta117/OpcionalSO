#ifndef COLARR_H
#define COLARR_H

#include "Cola.h"

/**
 * Cola con politica Round Robin. El proceso al frente del deque es
 * siempre el candidato a ejecutar. Cuando se le acaba el quantum sin
 * terminar, se manda al final de la cola (reencolado clasico de RR).
 */
class ColaRR : public Cola {
public:
    ColaRR(int nivel, int quantum);

    Proceso* seleccionarProceso() override;
    void procesoEjecutado(Proceso* p, ResultadoEjecucion resultado) override;
};

#endif // COLARR_H

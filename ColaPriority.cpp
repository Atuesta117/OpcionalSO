#include "ColaPriority.h"
#include <algorithm>

ColaPriority::ColaPriority(int nivel_)
    : Cola(nivel_, "Priority", 0) {}

Proceso* ColaPriority::seleccionarProceso() {
    if (listos.empty()) return nullptr;

    Proceso* mejor = listos.front();
    for (Proceso* p : listos) {
        // Mayor prioridad numerica gana; en empate se respeta el
        // orden de llegada porque 'listos' preserva el orden de admision.
        if (p->priority > mejor->priority) {
            mejor = p;
        }
    }
    return mejor;
}

void ColaPriority::procesoEjecutado(Proceso* p, ResultadoEjecucion resultado) {
    switch (resultado) {
        case ResultadoEjecucion::TERMINO:
            listos.erase(std::remove(listos.begin(), listos.end(), p), listos.end());
            break;

        case ResultadoEjecucion::QUANTUM_EXPIRADO:
            // No aplica: la cola de prioridad no usa quantum.
            break;

        case ResultadoEjecucion::PREEMPTADO:
            // Se queda en la lista con su 'remaining' actualizado;
            // volvera a competir por prioridad la proxima vez.
            break;
    }
}

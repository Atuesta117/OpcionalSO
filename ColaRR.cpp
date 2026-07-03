#include "ColaRR.h"

ColaRR::ColaRR(int nivel_, int quantum_)
    : Cola(nivel_, "RR(" + std::to_string(quantum_) + ")", quantum_) {}

Proceso* ColaRR::seleccionarProceso() {
    if (listos.empty()) return nullptr;
    return listos.front(); // en RR siempre se ejecuta el que esta al frente
}

void ColaRR::procesoEjecutado(Proceso* p, ResultadoEjecucion resultado) {
    switch (resultado) {
        case ResultadoEjecucion::TERMINO:
            // El proceso termino su BT: sale definitivamente de la cola
            if (!listos.empty() && listos.front() == p) listos.pop_front();
            break;

        case ResultadoEjecucion::QUANTUM_EXPIRADO:
            // Se le acabo el quantum sin terminar: va al final de la fila
            if (!listos.empty() && listos.front() == p) {
                listos.pop_front();
                listos.push_back(p);
            }
            break;

        case ResultadoEjecucion::PREEMPTADO:
            // Lo interrumpio una cola de mayor prioridad: se queda
            // exactamente donde estaba (al frente), para retomarlo
            // apenas la CPU vuelva a estar disponible para esta cola.
            break;
    }
}

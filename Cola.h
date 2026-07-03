#ifndef COLA_H
#define COLA_H

#include <deque>
#include <string>
#include "Proceso.h"

/**
 * Resultado posible al terminar de ejecutar una "rebanada" de CPU
 * sobre un proceso. Lo usa el planificador para avisarle a la cola
 * que decida que hacer con ese proceso (sacarlo, reencolarlo, dejarlo).
 */
enum class ResultadoEjecucion {
    TERMINO,           // El proceso finalizo su Burst Time completo
    QUANTUM_EXPIRADO,  // Se acabo el quantum (solo aplica a colas RR)
    PREEMPTADO         // Una cola de mayor prioridad lo interrumpio
};

/**
 * Clase base abstracta que representa una cola de listos dentro del
 * esquema MLQ. Cada cola tiene un nivel (1 = mayor prioridad) y una
 * politica de planificacion propia, definida por las subclases
 * (ColaRR, ColaPriority), aplicando polimorfismo.
 */
class Cola {
protected:
    int nivel;                    // 1, 2 o 3 (1 = mayor prioridad)
    std::string tipoPolitica;     // Nombre descriptivo: "RR(3)", "Priority", etc.
    int quantum;                  // 0 si la politica no usa quantum
    std::deque<Proceso*> listos;  // Procesos en espera dentro de esta cola

public:
    Cola(int nivel, std::string tipoPolitica, int quantum = 0);
    virtual ~Cola() = default;

    void agregarProceso(Proceso* p);
    bool estaVacia() const;
    int getNivel() const;
    std::string getTipoPolitica() const;
    int getQuantum() const;
    const std::deque<Proceso*>& getListos() const;

    // Elige (sin remover) el proximo proceso que deberia usar la CPU.
    virtual Proceso* seleccionarProceso() = 0;

    // Le informa a la cola que paso con el proceso que se ejecuto,
    // para que decida si lo saca, lo reencola o lo deja como esta.
    virtual void procesoEjecutado(Proceso* p, ResultadoEjecucion resultado) = 0;
};

#endif // COLA_H

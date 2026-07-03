#include "Cola.h"

Cola::Cola(int nivel_, std::string tipoPolitica_, int quantum_)
    : nivel(nivel_), tipoPolitica(tipoPolitica_), quantum(quantum_) {}

void Cola::agregarProceso(Proceso* p) {
    listos.push_back(p);
}

bool Cola::estaVacia() const {
    return listos.empty();
}

int Cola::getNivel() const {
    return nivel;
}

std::string Cola::getTipoPolitica() const {
    return tipoPolitica;
}

int Cola::getQuantum() const {
    return quantum;
}

const std::deque<Proceso*>& Cola::getListos() const {
    return listos;
}

#include "PlanificadorMLQ.h"
#include "ColaPriority.h"
#include "ColaRR.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

// Quita espacios en blanco al inicio/final de un string.
std::string trim(const std::string &s) {
  size_t inicio = s.find_first_not_of(" \t\r\n");
  if (inicio == std::string::npos)
    return "";
  size_t fin = s.find_last_not_of(" \t\r\n");
  return s.substr(inicio, fin - inicio + 1);
}

std::vector<std::string> split(const std::string &linea, char sep) {
  std::vector<std::string> partes;
  std::stringstream ss(linea);
  std::string parte;
  while (std::getline(ss, parte, sep)) {
    partes.push_back(trim(parte));
  }
  return partes;
}

PlanificadorMLQ::PlanificadorMLQ() {
  // Esquema fijo pedido: RR(3), RR(5), Priority
  colas.push_back(new ColaRR(1, 3));
  colas.push_back(new ColaRR(2, 5));
  colas.push_back(new ColaPriority(3));
}

PlanificadorMLQ::~PlanificadorMLQ() {
  for (Proceso *p : procesos)
    delete p;
  for (Cola *c : colas)
    delete c;
}

void PlanificadorMLQ::cargarProcesos(const std::string &rutaArchivo) {
  std::ifstream archivo(rutaArchivo);
  if (!archivo.is_open()) {
    throw std::runtime_error("No se pudo abrir el archivo de entrada: " +
                             rutaArchivo);
  }

  // Nos quedamos con el nombre del archivo (sin ruta) para usarlo en la salida
  size_t barra = rutaArchivo.find_last_of("/\\");
  nombreArchivoEntrada = (barra == std::string::npos)
                             ? rutaArchivo
                             : rutaArchivo.substr(barra + 1);

  std::string linea;
  while (std::getline(archivo, linea)) {
    std::string limpio = trim(linea);
    if (limpio.empty() || limpio[0] == '#')
      continue; // ignorar comentarios/lineas vacias

    std::vector<std::string> campos = split(limpio, ';');
    if (campos.size() < 5)
      continue; // linea mal formada, se ignora

    std::string etiqueta = campos[0];
    double bt = std::stod(campos[1]);
    double at = std::stod(campos[2]);
    int q = std::stoi(campos[3]);
    int pr = std::stoi(campos[4]);

    procesos.push_back(new Proceso(etiqueta, bt, at, q, pr));
  }

  procesosPorLlegada = procesos;

  std::sort(procesosPorLlegada.begin(), procesosPorLlegada.end(),
            [](Proceso *a, Proceso *b) {
              if (a->at != b->at) {
                return a->at < b->at;
              }
              return a->etiqueta < b->etiqueta;
            });
}

void PlanificadorMLQ::ejecutar() {
  if (procesos.empty())
    return;

  const size_t total = procesos.size();
  size_t completados = 0;
  size_t idxAdmision = 0;
  double t = procesosPorLlegada.front()->at; // arrancamos en la primera llegada

  Proceso *actual = nullptr;
  int nivelActual = -1;
  int tiempoEnQuantum = 0;

  // Admite en sus colas todos los procesos cuyo AT ya llego
  auto admitirLlegadas = [&]() {
    while (idxAdmision < procesosPorLlegada.size() &&
           procesosPorLlegada[idxAdmision]->at <= t) {
      Proceso *p = procesosPorLlegada[idxAdmision];
      colas[p->queue - 1]->agregarProceso(p);
      idxAdmision++;
    }
  };

  // Devuelve el indice (0,1,2) de la cola no vacia de mayor prioridad, o -1
  auto colaDeMayorPrioridadLista = [&]() -> int {
    for (size_t i = 0; i < colas.size(); ++i) {
      if (!colas[i]->estaVacia())
        return static_cast<int>(i);
    }
    return -1;
  };

  admitirLlegadas();

  while (completados < total) {
    admitirLlegadas();

    int nivelDisponible = colaDeMayorPrioridadLista();

    // CPU ociosa: nadie listo y nada ejecutando -> saltar al proximo arribo
    if (nivelDisponible == -1 && actual == nullptr) {
      if (idxAdmision < procesosPorLlegada.size()) {
        t = procesosPorLlegada[idxAdmision]->at;
        admitirLlegadas();
        nivelDisponible = colaDeMayorPrioridadLista();
      } else {
        break; // no deberia pasar si completados < total
      }
    }

    // Si hay un proceso corriendo y aparece una cola de mayor prioridad,
    // expropiar
    if (actual != nullptr && nivelDisponible != -1 &&
        nivelDisponible < nivelActual) {
      colas[nivelActual]->procesoEjecutado(actual,
                                           ResultadoEjecucion::PREEMPTADO);
      actual = nullptr;
      nivelActual = -1;
      tiempoEnQuantum = 0;
    }

    // Si no hay proceso corriendo, seleccionar uno nuevo
    if (actual == nullptr) {
      nivelActual = nivelDisponible;
      actual = colas[nivelActual]->seleccionarProceso();
      tiempoEnQuantum = 0;
      if (actual->responseTime < 0) {
        actual->responseTime = t - actual->at;
      }
    }

    // Ejecutar una unidad de tiempo de CPU
    actual->remaining -= 1.0;
    t += 1.0;
    tiempoEnQuantum += 1;

    if (actual->remaining <= 1e-9) {
      // El proceso termino
      actual->completionTime = t;
      actual->turnaroundTime = actual->completionTime - actual->at;
      actual->waitTime = actual->turnaroundTime - actual->bt;

      colas[nivelActual]->procesoEjecutado(actual, ResultadoEjecucion::TERMINO);
      completados++;
      actual = nullptr;
      nivelActual = -1;
      tiempoEnQuantum = 0;
      continue;
    }

    int quantum = colas[nivelActual]->getQuantum();
    if (quantum > 0 && tiempoEnQuantum >= quantum) {
      // Se acabo el quantum sin terminar: vuelve al final de su cola RR
      colas[nivelActual]->procesoEjecutado(
          actual, ResultadoEjecucion::QUANTUM_EXPIRADO);
      actual = nullptr;
      nivelActual = -1;
      tiempoEnQuantum = 0;
    }
    // Si es cola de prioridad (quantum == 0), sigue ejecutandose el mismo
    // proceso hasta terminar o hasta que lo expropie una cola mayor.
  }
}

void PlanificadorMLQ::generarSalida(const std::string &rutaArchivo) {
  std::ofstream out(rutaArchivo);
  if (!out.is_open()) {
    throw std::runtime_error("No se pudo crear el archivo de salida: " +
                             rutaArchivo);
  }

  out << "# archivo: " << nombreArchivoEntrada << "\n";
  out << "# etiqueta; BT; AT; Q; Pr; WT; CT; RT; TAT\n";

  double sumaWT = 0, sumaCT = 0, sumaRT = 0, sumaTAT = 0;

  // Se imprime en el mismo orden en que aparecen en el archivo de entrada
  for (Proceso *p : procesos) {
    out << p->etiqueta << "; " << p->bt << "; " << p->at << "; " << p->queue
        << "; " << p->priority << "; " << p->waitTime << "; "
        << p->completionTime << "; " << p->responseTime << "; "
        << p->turnaroundTime << "\n";

    sumaWT += p->waitTime;
    sumaCT += p->completionTime;
    sumaRT += p->responseTime;
    sumaTAT += p->turnaroundTime;
  }

  double n = static_cast<double>(procesos.size());
  out << "# WT=" << (sumaWT / n) << "; CT=" << (sumaCT / n)
      << "; RT=" << (sumaRT / n) << "; TAT=" << (sumaTAT / n) << ";\n";

  out.close();
  std::cout << "Archivo de salida generado: " << rutaArchivo << std::endl;
}

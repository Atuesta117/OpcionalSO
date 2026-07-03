#include "Proceso.h"

Proceso::Proceso(std::string etiqueta_, double bt_, double at_, int queue_, int priority_)
    : etiqueta(etiqueta_),
      bt(bt_),
      at(at_),
      queue(queue_),
      priority(priority_),
      remaining(bt_),
      waitTime(0.0),
      completionTime(0.0),
      responseTime(-1.0), // -1 indica que aun no ha recibido CPU
      turnaroundTime(0.0) {}

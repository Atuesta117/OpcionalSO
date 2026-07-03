#include <iostream>
#include <string>
#include <filesystem>
#include "PlanificadorMLQ.h"

namespace fs = std::filesystem;

// A partir de "entradas/mlq001.txt" genera "salidas/mlq001_salida.txt"
// (sin importar la extension ni si trae ruta con carpetas).
std::string generarRutaSalida(const std::string& rutaEntrada) {
    fs::path pEntrada(rutaEntrada);
    std::string nombreBase = pEntrada.stem().string(); // "mlq001" (sin extension)

    fs::path carpetaSalida = "salidas";
    fs::create_directories(carpetaSalida); // la crea si no existe, no falla si ya existe

    fs::path pSalida = carpetaSalida / (nombreBase + "_salida.txt");
    return pSalida.string();
}

// Uso: ./mlq_scheduler <archivo_entrada>
// El archivo de salida se genera solo, en salidas/<nombre>_salida.txt
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Uso: " << argv[0] << " <archivo_entrada>" << std::endl;
        return 1;
    }

    std::string archivoEntrada = argv[1];
    std::string archivoSalida = generarRutaSalida(archivoEntrada);

    try {
        PlanificadorMLQ planificador;
        planificador.cargarProcesos(archivoEntrada);
        planificador.ejecutar();
        planificador.generarSalida(archivoSalida);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

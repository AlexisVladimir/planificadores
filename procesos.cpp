#include <iostream>
#include "PLANEACIONES.h"
#include "JsonParser.h"

int main() {
    procesos* listaProcesos = nullptr;
    int n = JsonParser::cargarProcesosDesdeJSON("procesos.json", listaProcesos);
    
    if (n == 0) {
        std::cout << "Error al cargar los procesos desde el archivo JSON" << std::endl;
        return 1;
    }

    // Mostrar lista de procesos ingresados
    std::cout << "\n=== Lista de procesos cargados desde procesos.json ===" << std::endl;
    for (int i = 0; i < n; ++i) {
        std::cout << "Proceso ID: " << listaProcesos[i].id
                  << ", Tiempo de llegada: " << listaProcesos[i].tiempo_llegada
                  << ", Duración: " << listaProcesos[i].duracion
                  << ", Prioridad: " << listaProcesos[i].prioridad << std::endl;
    }

    std::cout << "\nSeleccione el algoritmo de planificación:" << std::endl;
    std::cout << "1 - FCFS (First Come First Served)" << std::endl;
    std::cout << "2 - PRIORIDAD (Priority Scheduling)" << std::endl;
    std::cout << "3 - SJF (Shortest Job First)" << std::endl;
    std::cout << "4 - ROUND ROBIN" << std::endl;
    std::cout << "5 - POLÍTICA (Prioridad + Duración)" << std::endl;
    std::cout << "Ingrese su opción (1-5): ";
    
    int opcion;
    std::cin >> opcion;
    
    switch (opcion) {
        case 1: {
            std::cout << "Ejecutando procesos en orden de llegada..." << std::endl;
            FCFS fcfs(listaProcesos, n);
            fcfs.ejecutar();
            break;
        }
        case 2: {
            std::cout << "Ejecutando proceso con prioridad más alta..." << std::endl;
            PRIORIDAD prioridad(listaProcesos, n);
            prioridad.ejecutar();
            break;
        }
        case 3: {
            std::cout << "Ejecutando proceso con duración más corta..." << std::endl;
            SJF sjf(listaProcesos, n);
            sjf.ejecutar();
            break;
        }
        case 4: {
            std::cout << "Ejecutando procesos con Round Robin..." << std::endl;
            RR rr(listaProcesos, n);
            rr.ejecutar();
            break;
        }
        case 5: {
            std::cout << "Ejecutando procesos con Política (Prioridad + Duración)..." << std::endl;
            POLITICA politica(listaProcesos, n);
            politica.ejecutar();
            break;
        }
        default:
            std::cout << "Opción inválida. Ejecutando procesos en orden de llegada..." << std::endl;
            break;
    }

    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "Los diagramas de Gantt han sido generados como archivos HTML." << std::endl;
    std::cout << "Busca el archivo correspondiente en tu directorio de trabajo:" << std::endl;
    std::cout << "  - FCFS_Gantt.html" << std::endl;
    std::cout << "  - PRIORIDAD_Gantt.html" << std::endl;
    std::cout << "  - SJF_Gantt.html" << std::endl;
    std::cout << "  - RR_Gantt.html (Round Robin)" << std::endl;
    std::cout << "  - POLITICA_Gantt.html" << std::endl;
    std::cout << "Abre cualquiera de estos archivos en tu navegador para ver el diagrama." << std::endl;
    std::cout << std::string(50, '=') << std::endl;

    delete[] listaProcesos; // Liberar la memoria asignada
    return 0;
}
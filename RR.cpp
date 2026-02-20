#include <iostream>
#include <queue>
#include <vector>
#include "PLANEACIONES.h"

RR::RR(procesos* lista, int n)
{
    procesos_list = lista;
    num_procesos = n;
}

RR::~RR()
{
}

int quantum = 2; 

void RR::ejecutar()
{
    std::cout << "\n=== Planificación ROUND ROBIN ===" << std::endl;
    std::cout << "Quantum: " << quantum << " unidades de tiempo\n" << std::endl;
    
    // Copiar duración restante
    for (int i = 0; i < num_procesos; ++i) {
        procesos_list[i].duracion_restante = procesos_list[i].duracion;
    }
    
    // Cola para los procesos
    std::queue<int> cola;
    
    // Agregar procesos a la cola ordenados por tiempo de llegada
    for (int i = 0; i < num_procesos; ++i) {
        for (int j = 0; j < num_procesos; ++j) {
            bool agregado = false;
            for (int k = 0; k < i; ++k) {
                if (procesos_list[k].id == j + 1) {
                    agregado = true;
                    break;
                }
            }
            if (!agregado) {
                cola.push(j);
                break;
            }
        }
    }
    
    std::vector<TareaGantt> tareas;
    int tiempo_actual = 0;
    
    while (!cola.empty()) {
        int indice = cola.front();
        cola.pop();
        
        // Esperar si el proceso aún no ha llegado
        if (procesos_list[indice].tiempo_llegada > tiempo_actual) {
            tiempo_actual = procesos_list[indice].tiempo_llegada;
        }
        
        int inicio = tiempo_actual;
        
        // Ejecutar el proceso por quantum o hasta que termine
        if (procesos_list[indice].duracion_restante <= quantum) {
            tiempo_actual += procesos_list[indice].duracion_restante;
            std::cout << "Proceso ID: " << procesos_list[indice].id
                      << " | Inicio: " << inicio
                      << " | Duración ejecutada: " << procesos_list[indice].duracion_restante
                      << " | Fin: " << tiempo_actual << " [COMPLETADO]" << std::endl;
            
            TareaGantt tarea;
            tarea.id = procesos_list[indice].id;
            tarea.inicio = inicio;
            tarea.duracion = procesos_list[indice].duracion_restante;
            tarea.fin = tiempo_actual;
            tarea.prioridad = procesos_list[indice].prioridad;
            tareas.push_back(tarea);
            
            procesos_list[indice].duracion_restante = 0;
        } else {
            tiempo_actual += quantum;
            procesos_list[indice].duracion_restante -= quantum;
            std::cout << "Proceso ID: " << procesos_list[indice].id
                      << " | Inicio: " << inicio
                      << " | Duración ejecutada: " << quantum
                      << " | Duración restante: " << procesos_list[indice].duracion_restante
                      << " | Fin slot: " << tiempo_actual << std::endl;
            
            TareaGantt tarea;
            tarea.id = procesos_list[indice].id;
            tarea.inicio = inicio;
            tarea.duracion = quantum;
            tarea.fin = tiempo_actual;
            tarea.prioridad = procesos_list[indice].prioridad;
            tareas.push_back(tarea);
            
            // Volver a agregar a la cola
            cola.push(indice);
        }
    }
    
    std::cout << "\nTiempo total: " << tiempo_actual << std::endl;
    
    // Generar diagrama de Gantt
    GanttGenerator::generarDiagramaGantt("RR_Gantt.html", "Diagrama de Gantt - Round Robin", tareas);
}

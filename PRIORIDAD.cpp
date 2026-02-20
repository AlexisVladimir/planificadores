#include <iostream>
#include <vector>
#include "PLANEACIONES.h"

PRIORIDAD::PRIORIDAD(procesos* lista, int n)
{
    procesos_list = lista;
    num_procesos = n;
}

PRIORIDAD::~PRIORIDAD()
{
}

void PRIORIDAD::ejecutar()
{
    std::cout << "\n=== Planificación prioridad (Priority Scheduling) ===" << std::endl;
    std::cout << "Los procesos se ejecutan en orden de prioridad:\n" << std::endl;
    
    // Ordenar los procesos por prioridad (de mayor a menor)
    for (int i = 0; i < num_procesos - 1; ++i) {
        for (int j = 0; j < num_procesos - i - 1; ++j) {
            if (procesos_list[j].prioridad < procesos_list[j + 1].prioridad) {
                std::swap(procesos_list[j], procesos_list[j + 1]);
            }
        }
    }
    
    std::vector<TareaGantt> tareas;
    int tiempo_actual = 0;
    
    for (int i = 0; i < num_procesos; ++i) {
        std::cout << "Proceso ID: " << procesos_list[i].id
                  << " | Inicio: " << tiempo_actual
                  << " | Llegada: " << procesos_list[i].tiempo_llegada  
                  << " | Duración: " << procesos_list[i].duracion
                  << " | Prioridad: " << procesos_list[i].prioridad
                  << " | Fin: " << (tiempo_actual + procesos_list[i].duracion) << std::endl;
        
        TareaGantt tarea;
        tarea.id = procesos_list[i].id;
        tarea.inicio = tiempo_actual;
        tarea.duracion = procesos_list[i].duracion;
        tarea.fin = tiempo_actual + procesos_list[i].duracion;
        tarea.prioridad = procesos_list[i].prioridad;
        tareas.push_back(tarea);
        
        tiempo_actual += procesos_list[i].duracion;
    }
    
    std::cout << "\nTiempo total: " << tiempo_actual << std::endl;
    
    // Generar diagrama de Gantt
    GanttGenerator::generarDiagramaGantt("PRIORIDAD_Gantt.html", "Diagrama de Gantt - Prioridad", tareas);
}

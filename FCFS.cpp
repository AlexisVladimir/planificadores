#include <iostream>
#include <vector>
#include "PLANEACIONES.h"

FCFS::FCFS(procesos* lista, int n)
{
    procesos_list = lista;
    num_procesos = n;
}

FCFS::~FCFS()
{
}

void FCFS::ejecutar()
{
    std::cout << "\n=== Planificación FCFS (First Come First Served) ===" << std::endl;
    std::cout << "Los procesos se ejecutan en el orden de llegada:\n" << std::endl;
    
    std::vector<TareaGantt> tareas;
    int tiempo_actual = 0;
    
    for (int i = 0; i < num_procesos; ++i) {
        std::cout << "Proceso ID: " << procesos_list[i].id
                  << " | Inicio: " << tiempo_actual
                  << " | Llegada: " << procesos_list[i].tiempo_llegada  
                  << " | Duración: " << procesos_list[i].duracion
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
    GanttGenerator::generarDiagramaGantt("FCFS_Gantt.html", "Diagrama de Gantt - FCFS", tareas);
}

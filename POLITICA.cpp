#include <iostream>
#include <algorithm>
#include <vector>
#include "PLANEACIONES.h"

POLITICA::POLITICA(procesos* lista, int n)
{
    procesos_list = lista;
    num_procesos = n;
}

POLITICA::~POLITICA()
{
}

void POLITICA::ejecutar()
{
    std::cout << "\n=== Planificación por Política ===" << std::endl;
    std::cout << "Los procesos se ejecutan según política: prioridad (mayor peso) y duración (menor peso)\n" << std::endl;
    
    // Crear una copia de los procesos para ordenar
    procesos* procesos_copia = new procesos[num_procesos];
    for (int i = 0; i < num_procesos; ++i) {
        procesos_copia[i] = procesos_list[i];
        procesos_copia[i].duracion_restante = procesos_copia[i].duracion;
    }
    
    // Ordenar por prioridad (descendente) y luego por duración (ascendente)
    std::sort(procesos_copia, procesos_copia + num_procesos, [](const procesos &a, const procesos &b) {
        if (a.prioridad != b.prioridad) {
            return a.prioridad > b.prioridad; // Mayor prioridad primero
        }
        return a.duracion < b.duracion; // Menor duración si prioridad es igual
    });
    
    std::vector<TareaGantt> tareas;
    int tiempo_actual = 0;
    
    for (int i = 0; i < num_procesos; ++i) {
        std::cout << "Proceso ID: " << procesos_copia[i].id
                  << " | Inicio: " << tiempo_actual
                  << " | Llegada: " << procesos_copia[i].tiempo_llegada  
                  << " | Duración: " << procesos_copia[i].duracion
                  << " | Prioridad: " << procesos_copia[i].prioridad
                  << " | Fin: " << (tiempo_actual + procesos_copia[i].duracion) << std::endl;
        
        TareaGantt tarea;
        tarea.id = procesos_copia[i].id;
        tarea.inicio = tiempo_actual;
        tarea.duracion = procesos_copia[i].duracion;
        tarea.fin = tiempo_actual + procesos_copia[i].duracion;
        tarea.prioridad = procesos_copia[i].prioridad;
        tareas.push_back(tarea);
        
        tiempo_actual += procesos_copia[i].duracion;
    }
    
    std::cout << "\nTiempo total: " << tiempo_actual << std::endl;
    
    // Generar diagrama de Gantt
    GanttGenerator::generarDiagramaGantt("POLITICA_Gantt.html", "Diagrama de Gantt - Política", tareas);
    
    delete[] procesos_copia;
}

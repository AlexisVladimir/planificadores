#include <iostream>
#include <vector>
#include "PLANEACIONES.h"

SJF::SJF(procesos* lista, int n)
{
    procesos_list = lista;
    num_procesos = n;
}

SJF::~SJF()
{
}

void SJF::ejecutar()
{
    std::cout << "\n=== Planificación SJF (Shortest Job First) ===" << std::endl;
    std::cout << "Los procesos se ejecutan en orden de duración más corta (considerando llegada):\n" << std::endl;
    
    bool* ejecutado = new bool[num_procesos];
    for (int i = 0; i < num_procesos; ++i) {
        ejecutado[i] = false;
    }
    
    std::vector<TareaGantt> tareas;
    int tiempo_actual = 0;
    
    for (int count = 0; count < num_procesos; ++count) {
        int siguiente = -1;
        int duracion_minima = 100;
        
        // Buscar el proceso más corto que ya ha llegado y no ha sido ejecutado
        for (int i = 0; i < num_procesos; ++i) {
            if (!ejecutado[i] && procesos_list[i].tiempo_llegada <= tiempo_actual) {
                if (procesos_list[i].duracion < duracion_minima) {
                    duracion_minima = procesos_list[i].duracion;
                    siguiente = i;
                }
            }
        }
        
        // Si no hay proceso disponible, esperar a que llegue el siguiente
        if (siguiente == -1) {
            int tiempo_minimo_llegada = 100;
            for (int i = 0; i < num_procesos; ++i) {
                if (!ejecutado[i] && procesos_list[i].tiempo_llegada < tiempo_minimo_llegada) {
                    tiempo_minimo_llegada = procesos_list[i].tiempo_llegada;
                    siguiente = i;
                }
            }
            tiempo_actual = procesos_list[siguiente].tiempo_llegada;
        }
        
        // Ejecutar el proceso seleccionado
        int fin = tiempo_actual + procesos_list[siguiente].duracion;
        std::cout << "Proceso ID: " << procesos_list[siguiente].id
                  << " | Inicio: " << tiempo_actual
                  << " | Llegada: " << procesos_list[siguiente].tiempo_llegada  
                  << " | Duración: " << procesos_list[siguiente].duracion
                  << " | Fin: " << fin << std::endl;
        
        TareaGantt tarea;
        tarea.id = procesos_list[siguiente].id;
        tarea.inicio = tiempo_actual;
        tarea.duracion = procesos_list[siguiente].duracion;
        tarea.fin = fin;
        tarea.prioridad = procesos_list[siguiente].prioridad;
        tareas.push_back(tarea);
        
        tiempo_actual = fin;
        ejecutado[siguiente] = true;
    }
    
    std::cout << "\nTiempo total: " << tiempo_actual << std::endl;
    
    // Generar diagrama de Gantt
    GanttGenerator::generarDiagramaGantt("SJF_Gantt.html", "Diagrama de Gantt - SJF", tareas);
    
    delete[] ejecutado;
}

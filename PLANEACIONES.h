#ifndef PLANEACIONES_H
#define PLANEACIONES_H

#include "GanttGenerator.h"

struct procesos {
    int tiempo_llegada;
    int duracion;
    int duracion_restante;
    int prioridad;
    int id;
};

class FCFS
{
private:
    procesos* procesos_list;
    int num_procesos;

public:
    FCFS(procesos* lista, int n);
    ~FCFS();
    void ejecutar();
};

class PRIORIDAD
{
private:
    procesos* procesos_list;
    int num_procesos;

public:
    PRIORIDAD(procesos* lista, int n);
    ~PRIORIDAD();
    void ejecutar();
};


class SJF
{
private:
    procesos* procesos_list;
    int num_procesos;

public:
    SJF(procesos* lista, int n);
    ~SJF();
    void ejecutar();
};

class RR
{
private:
    procesos* procesos_list;
    int num_procesos;

public:
    RR(procesos* lista, int n);
    ~RR();
    void ejecutar();
};

class POLITICA
{
private:
    procesos* procesos_list;
    int num_procesos;

public:
    POLITICA(procesos* lista, int n);
    ~POLITICA();
    void ejecutar();
};

#endif

#ifndef JSON_PARSER_H
#define JSON_PARSER_H

#include <fstream>
#include <string>
#include <vector>
#include "PLANEACIONES.h"

class JsonParser {
public:
    static int cargarProcesosDesdeJSON(const std::string& nombreArchivo, procesos*& listaProcesos) {
        std::ifstream archivo(nombreArchivo);
        if (!archivo.is_open()) {
            std::cerr << "Error: No se pudo abrir el archivo " << nombreArchivo << std::endl;
            return 0;
        }

        std::string contenido((std::istreambuf_iterator<char>(archivo)),
                              std::istreambuf_iterator<char>());
        archivo.close();

        // Contar procesos
        int numProcesos = 0;
        size_t pos = 0;
        while ((pos = contenido.find("\"id\":", pos)) != std::string::npos) {
            numProcesos++;
            pos += 5;
        }

        if (numProcesos == 0) {
            std::cerr << "Error: No se encontraron procesos en el JSON" << std::endl;
            return 0;
        }

        listaProcesos = new procesos[numProcesos];

        // Parsear cada proceso
        pos = 0;
        for (int i = 0; i < numProcesos; ++i) {
            // Encontrar id
            size_t idPos = contenido.find("\"id\":", pos);
            listaProcesos[i].id = std::stoi(contenido.substr(idPos + 5));

            // Encontrar tiempo_llegada
            size_t llegadaPos = contenido.find("\"tiempo_llegada\":", pos);
            listaProcesos[i].tiempo_llegada = std::stoi(contenido.substr(llegadaPos + 17));

            // Encontrar duracion
            size_t duracionPos = contenido.find("\"duracion\":", pos);
            listaProcesos[i].duracion = std::stoi(contenido.substr(duracionPos + 11));

            // Encontrar prioridad
            size_t prioridadPos = contenido.find("\"prioridad\":", pos);
            listaProcesos[i].prioridad = std::stoi(contenido.substr(prioridadPos + 12));

            listaProcesos[i].duracion_restante = listaProcesos[i].duracion;

            pos = idPos + 5;
        }

        return numProcesos;
    }
};

#endif

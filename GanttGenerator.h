#ifndef GANTT_GENERATOR_H
#define GANTT_GENERATOR_H

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>

struct TareaGantt {
    int id;
    int inicio;
    int duracion;
    int fin;
    int prioridad;
};

class GanttGenerator {
public:
    static void generarDiagramaGantt(const std::string& nombreArchivo, const std::string& titulo, 
                                     const std::vector<TareaGantt>& tareas) {
        std::ofstream archivo(nombreArchivo);
        
        if (!archivo.is_open()) {
            std::cerr << "Error: No se pudo crear el archivo " << nombreArchivo << std::endl;
            return;
        }

        // Calcular el tiempo total
        int tiempoTotal = 0;
        for (const auto& tarea : tareas) {
            if (tarea.fin > tiempoTotal) {
                tiempoTotal = tarea.fin;
            }
        }

        // Escribir HTML
        archivo << "<!DOCTYPE html>\n";
        archivo << "<html lang=\"es\">\n";
        archivo << "<head>\n";
        archivo << "    <meta charset=\"UTF-8\">\n";
        archivo << "    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n";
        archivo << "    <title>" << titulo << "</title>\n";
        archivo << "    <style>\n";
        archivo << "        body {\n";
        archivo << "            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;\n";
        archivo << "            margin: 20px;\n";
        archivo << "            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);\n";
        archivo << "            padding: 20px;\n";
        archivo << "        }\n";
        archivo << "        .container {\n";
        archivo << "            max-width: 1200px;\n";
        archivo << "            margin: 0 auto;\n";
        archivo << "            background: white;\n";
        archivo << "            padding: 30px;\n";
        archivo << "            border-radius: 10px;\n";
        archivo << "            box-shadow: 0 8px 32px rgba(0,0,0,0.1);\n";
        archivo << "        }\n";
        archivo << "        h1 {\n";
        archivo << "            color: #333;\n";
        archivo << "            text-align: center;\n";
        archivo << "            margin-bottom: 30px;\n";
        archivo << "            border-bottom: 3px solid #667eea;\n";
        archivo << "            padding-bottom: 15px;\n";
        archivo << "        }\n";
        archivo << "        .gantt-chart {\n";
        archivo << "            margin-top: 30px;\n";
        archivo << "            overflow-x: auto;\n";
        archivo << "        }\n";
        archivo << "        .gantt-row {\n";
        archivo << "            display: flex;\n";
        archivo << "            margin-bottom: 20px;\n";
        archivo << "            align-items: center;\n";
        archivo << "        }\n";
        archivo << "        .gantt-label {\n";
        archivo << "            width: 120px;\n";
        archivo << "            font-weight: bold;\n";
        archivo << "            color: #333;\n";
        archivo << "            font-size: 14px;\n";
        archivo << "        }\n";
        archivo << "        .gantt-bar-container {\n";
        archivo << "            flex: 1;\n";
        archivo << "            height: 40px;\n";
        archivo << "            background-color: #f0f0f0;\n";
        archivo << "            border-radius: 5px;\n";
        archivo << "            position: relative;\n";
        archivo << "            border: 1px solid #ddd;\n";
        archivo << "        }\n";
        archivo << "        .gantt-bar {\n";
        archivo << "            height: 100%;\n";
        archivo << "            border-radius: 5px;\n";
        archivo << "            display: flex;\n";
        archivo << "            align-items: center;\n";
        archivo << "            justify-content: center;\n";
        archivo << "            color: white;\n";
        archivo << "            font-weight: bold;\n";
        archivo << "            font-size: 12px;\n";
        archivo << "            transition: all 0.3s ease;\n";
        archivo << "            cursor: pointer;\n";
        archivo << "            box-shadow: 0 2px 8px rgba(0,0,0,0.15);\n";
        archivo << "        }\n";
        archivo << "        .gantt-bar:hover {\n";
        archivo << "            opacity: 0.8;\n";
        archivo << "            transform: translateY(-2px);\n";
        archivo << "            box-shadow: 0 4px 12px rgba(0,0,0,0.25);\n";
        archivo << "        }\n";
        archivo << "        .timeline {\n";
        archivo << "            display: flex;\n";
        archivo << "            margin-bottom: 15px;\n";
        archivo << "            margin-top: 20px;\n";
        archivo << "        }\n";
        archivo << "        .timeline-label {\n";
        archivo << "            width: 120px;\n";
        archivo << "        }\n";
        archivo << "        .timeline-marks {\n";
        archivo << "            flex: 1;\n";
        archivo << "            display: flex;\n";
        archivo << "            justify-content: space-between;\n";
        archivo << "            color: #666;\n";
        archivo << "            font-size: 12px;\n";
        archivo << "            border-bottom: 2px solid #667eea;\n";
        archivo << "            padding-bottom: 5px;\n";
        archivo << "        }\n";
        archivo << "        .info-box {\n";
        archivo << "            background-color: #f9f9f9;\n";
        archivo << "            border-left: 4px solid #667eea;\n";
        archivo << "            padding: 15px;\n";
        archivo << "            margin-top: 20px;\n";
        archivo << "            border-radius: 5px;\n";
        archivo << "        }\n";
        archivo << "        .info-box p {\n";
        archivo << "            margin: 8px 0;\n";
        archivo << "            color: #555;\n";
        archivo << "        }\n";
        archivo << "        .color-1 { background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); }\n";
        archivo << "        .color-2 { background: linear-gradient(135deg, #f093fb 0%, #f5576c 100%); }\n";
        archivo << "        .color-3 { background: linear-gradient(135deg, #4facfe 0%, #00f2fe 100%); }\n";
        archivo << "        .color-4 { background: linear-gradient(135deg, #43e97b 0%, #38f9d7 100%); }\n";
        archivo << "        .color-5 { background: linear-gradient(135deg, #fa709a 0%, #fee140 100%); }\n";
        archivo << "        .color-6 { background: linear-gradient(135deg, #30cfd0 0%, #330867 100%); }\n";
        archivo << "    </style>\n";
        archivo << "</head>\n";
        archivo << "<body>\n";
        archivo << "    <div class=\"container\">\n";
        archivo << "        <h1>" << titulo << "</h1>\n";
        archivo << "        <div class=\"gantt-chart\">\n";

        // Timeline
        archivo << "            <div class=\"timeline\">\n";
        archivo << "                <div class=\"timeline-label\"></div>\n";
        archivo << "                <div class=\"timeline-marks\">\n";
        
        // Generar marcas de tiempo
        for (int i = 0; i <= tiempoTotal; ++i) {
            archivo << "                    <span>" << i << "</span>\n";
        }
        
        archivo << "                </div>\n";
        archivo << "            </div>\n";

        // Procesos
        int colorIndex = 0;
        for (const auto& tarea : tareas) {
            colorIndex = (colorIndex % 6) + 1;
            double porcentajeInicio = (tiempoTotal > 0) ? (tarea.inicio * 100.0 / tiempoTotal) : 0;
            double porcentajeDuracion = (tiempoTotal > 0) ? (tarea.duracion * 100.0 / tiempoTotal) : 0;

            archivo << "            <div class=\"gantt-row\">\n";
            archivo << "                <div class=\"gantt-label\">Proceso " << tarea.id << "</div>\n";
            archivo << "                <div class=\"gantt-bar-container\">\n";
            archivo << "                    <div class=\"gantt-bar color-" << colorIndex 
                    << "\" style=\"margin-left: " << porcentajeInicio << "%; width: " 
                    << porcentajeDuracion << "%; min-width: 50px;\" title=\"P" << tarea.id 
                    << " [" << tarea.inicio << "-" << tarea.fin << "]\">\n";
            archivo << "                        P" << tarea.id << "\n";
            archivo << "                    </div>\n";
            archivo << "                </div>\n";
            archivo << "            </div>\n";
        }

        archivo << "        </div>\n";

        // Información adicional
        archivo << "        <div class=\"info-box\">\n";
        archivo << "            <p><strong>Tiempo Total de Ejecución:</strong> " << tiempoTotal << " unidades</p>\n";
        archivo << "            <p><strong>Número de Procesos:</strong> " << tareas.size() << "</p>\n";
        archivo << "            <p><strong>Tiempo Promedio de Finalización:</strong> " 
                << (tiempoTotal / static_cast<double>(tareas.size())) << " unidades</p>\n";
        archivo << "        </div>\n";

        archivo << "    </div>\n";
        archivo << "</body>\n";
        archivo << "</html>\n";

        archivo.close();
        
        std::cout << "✓ Diagrama de Gantt guardado en: " << nombreArchivo << std::endl;
    }
};

#endif

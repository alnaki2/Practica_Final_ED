#include <iostream>
#include <string>
#include "SistemaMatriculas.h"

using namespace std;

int main(int argc, char* argv[]) {
    SistemaMatriculas sistema;

    // 1. Carga de datos desde ficheros pasados por linea de comandos (o rutas por defecto)
    string rutaEstudiantes = "data/estudiantes.txt";
    string rutaAsignaturas = "data/asignaturas.txt";

    if (argc == 3) {
        rutaEstudiantes = argv[1];
        rutaAsignaturas = argv[2];
    } else if (argc != 1) {
        cerr << "Uso: " << argv[0] << " [<fichero_estudiantes.txt> <fichero_asignaturas.txt>]" << endl;
        return 1;
    }

    cout << "=== 1. CARGA DE DATOS DESDE FICHEROS ===" << endl;
    if (!sistema.cargarEstudiantes(rutaEstudiantes) || !sistema.cargarAsignaturas(rutaAsignaturas)) {
        cerr << "Aviso: No se pudieron cargar los ficheros iniciales. Se continuara con datos de prueba en memoria." << endl;
        sistema.altaEstudiante(101, "Carlos Perez");
        sistema.altaEstudiante(102, "Ana Lopez");
        sistema.altaEstudiante(103, "Lucia Gomez");
        sistema.crearAsignatura("Estructura de Datos");
        sistema.crearAsignatura("Calculo");
        sistema.crearAsignatura("Sistemas Operativos");
    }

    cout << "\n--- Listado inicial ---" << endl;
    sistema.listarEstudiantes();
    sistema.listarAsignaturas();

    // 2. Prueba de altas y control de duplicados / datos invalidos
    cout << "\n=== 2. ALTAS Y VALIDACION DE DUPLICADOS ===" << endl;
    sistema.altaEstudiante(106, "Javier Morales");
    sistema.altaEstudiante(101, "ID Duplicado");      // Debe mostrar error
    sistema.altaEstudiante(-1, "ID Invalido");        // Debe mostrar error

    sistema.crearAsignatura("Redes de Computadores");
    sistema.crearAsignatura("Calculo");               // Debe mostrar error
    sistema.crearAsignatura("");                      // Debe mostrar error

    // 3. Prueba de matriculaciones y casos borde
    cout << "\n=== 3. MATRICULACIONES Y CASOS BORDE ===" << endl;
    sistema.matricular(101, "Estructura de Datos");
    sistema.matricular(101, "Calculo");
    sistema.matricular(102, "Estructura de Datos");
    sistema.matricular(103, "Sistemas Operativos");
    sistema.matricular(103, "Calculo");

    sistema.matricular(101, "Calculo");               // Ya matriculado -> false
    sistema.matricular(999, "Calculo");               // Alumno inexistente -> false
    sistema.matricular(101, "Asignatura Inexistente");// Asignatura inexistente -> false

    // 4. Consultas
    cout << "\n=== 4. CONSULTAS DE MATRICULAS ===" << endl;
    sistema.estudiantesPorAsignatura("Calculo");
    sistema.asignaturasPorEstudiante(101);

    // 5. Desmatriculacion y borrados en cascada (integridad referencial)
    cout << "\n=== 5. DESMATRICULACION Y BORRADOS EN CASCADA ===" << endl;
    sistema.desmatricular(102, "Estructura de Datos");

    cout << "\n-> Dando de baja al estudiante 101 (debe desaparecer de ED y Calculo):" << endl;
    sistema.bajaEstudiante(101);
    sistema.estudiantesPorAsignatura("Calculo");
    sistema.estudiantesPorAsignatura("Estructura de Datos");

    cout << "\n-> Eliminando la asignatura 'Calculo' (debe limpiarse de las matriculas de 103):" << endl;
    sistema.eliminarAsignatura("Calculo");
    sistema.asignaturasPorEstudiante(103);

    cout << "\n=== ESTADO FINAL DEL SISTEMA ===" << endl;
    sistema.listarEstudiantes();
    sistema.listarAsignaturas();

    return 0;
}
//fa
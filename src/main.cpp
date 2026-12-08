#include <iostream>
#include <string>
#include "SistemaMatriculas.h"

using namespace std;

void limpiarBuffer() {
    cin.clear();
    cin.ignore(1000, '\n');
}

void mostrarMenu() {
    cout << "\n================ MENU SISTEMA MATRICULAS ================" << endl;
    cout << "1. Cargar estudiantes desde fichero" << endl;
    cout << "2. Cargar asignaturas desde fichero" << endl;
    cout << "3. Alta de estudiante" << endl;
    cout << "4. Baja de estudiante" << endl;
    cout << "5. Crear asignatura" << endl;
    cout << "6. Eliminar asignatura" << endl;
    cout << "7. Matricular estudiante en asignatura" << endl;
    cout << "8. Desmatricular estudiante de asignatura" << endl;
    cout << "9. Listar todos los estudiantes" << endl;
    cout << "10. Listar todas las asignaturas" << endl;
    cout << "11. Consultar estudiantes matriculados en una asignatura" << endl;
    cout << "12. Consultar asignaturas de un estudiante" << endl;
    cout << "13. Ejecutar bateria de pruebas"<<endl;
    cout << "14. Ranking de asignaturas mas populares" << endl;
    cout << "15. Búsqueda de estudiante por nombre" << endl;
    cout << "16. Mostrar estadisticas generales"<<endl;
    cout << "0. Salir" << endl;
    cout << "Seleccione una opcion: ";
}

void ejecutarPruebas(){
    SistemaMatriculas sistema;
    string rutaEstudiantes = "data/estudiantes.txt";
    string rutaAsignaturas = "data/asignaturas.txt";
    if (!sistema.cargarEstudiantes(rutaEstudiantes) || !sistema.cargarAsignaturas(rutaAsignaturas)) {
        cerr << "Aviso: No se pudieron cargar los ficheros iniciales. Se continuara con datos de prueba en memoria." << endl;
        sistema.altaEstudiante(101, "Carlos Perez");
        sistema.altaEstudiante(102, "Ana Lopez");
        sistema.altaEstudiante(103, "Lucia Gomez");
        sistema.crearAsignatura("Estructura de Datos");
        sistema.crearAsignatura("Calculo");
        sistema.crearAsignatura("Sistemas Operativos");
    }
   // Prueba de altas y control de duplicados / datos invalidos
    cout << "\n=== 2. ALTAS Y VALIDACION DE DUPLICADOS ===" << endl;
    sistema.altaEstudiante(106, "Javier Morales");
    sistema.altaEstudiante(101, "ID Duplicado");      
    sistema.altaEstudiante(-1, "ID Invalido");        

    sistema.crearAsignatura("Inteligencia Artificial");
    sistema.crearAsignatura("Calculo");               
    sistema.crearAsignatura("");                      

    // Prueba de matriculaciones y casos borde
    cout << "\n=== 3. MATRICULACIONES Y CASOS BORDE ===" << endl;
    sistema.matricular(101, "Estructura de Datos");
    sistema.matricular(101, "Calculo");
    sistema.matricular(102, "Estructura de Datos");
    sistema.matricular(103, "Sistemas Operativos");
    sistema.matricular(103, "Calculo");

    sistema.matricular(101, "Calculo");               // Ya matriculado -> false
    sistema.matricular(999, "Calculo");               // Alumno inexistente -> false
    sistema.matricular(101, "Asignatura Inexistente");// Asignatura inexistente -> false

    // Consultas
    cout << "\n=== 4. CONSULTAS DE MATRICULAS ===" << endl;
    sistema.estudiantesPorAsignatura("Calculo");
    sistema.asignaturasPorEstudiante(101);
    
    sistema.estudiantesPorAsignatura("Desconocida");    // No existe
    sistema.estudiantesPorAsignatura("Bases de Datos"); //No tiene alumnos
    sistema.asignaturasPorEstudiante(999);              //No existe...
    sistema.desmatricular(103,"Estructura de Datos");   //No matriculado

    cout << "\n=== 5. PRUEBAS OPCIONALES ===" << endl;
    sistema.rankingAsignaturas();
    sistema.altaEstudiante(133, "Carlos Perez");
    sistema.buscarPorNombre("Carlos Perez");
    sistema.mostrarEstadisticas();

    // Desmatriculacion y borrados en cascada (integridad referencial)
    cout << "\n=== 6. DESMATRICULACION Y BORRADOS EN CASCADA ===" << endl;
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

}
int main(int argc,char* argv[]) {
    SistemaMatriculas sistema;
    
    // Carga de datos desde ficheros pasados por linea de comandos (o rutas por defecto)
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

 
    // Menu interactivo para continuar probando manualmente
    int opcion = -1;
    while (opcion != 0) {
        mostrarMenu();
        if(cin.eof()){
            cout <<"Fin de la entrada. Saliendo..."<<endl;
            break;
        }
        if (!(cin >> opcion)) {
            cout << "Por favor, introduce un numero valido." << endl;
            limpiarBuffer();
            opcion = -1;
            continue;//salta el resto de contenido del bucle para que se introduzca un numero
        }
        limpiarBuffer();

        switch (opcion) {
            case 1: {
                string ruta;
                cout << "Ruta del fichero de estudiantes (ej. data/estudiantes.txt): ";
                getline(cin, ruta);
                sistema.cargarEstudiantes(ruta);
                break;
            }
            case 2: {
                string ruta;
                cout << "Ruta del fichero de asignaturas (ej. data/asignaturas.txt): ";
                getline(cin, ruta);
                sistema.cargarAsignaturas(ruta);
                break;
            }
            case 3: {
                int id;
                string nombre;
                cout << "ID del estudiante: ";
                if (!(cin >> id)) {
                    cout << "Error: El ID debe ser un numero entero." << endl;
                    limpiarBuffer();
                    break;
                }
                limpiarBuffer();
                cout << "Nombre completo: ";
                getline(cin, nombre);
                sistema.altaEstudiante(id, nombre);
                break;
            }
            case 4: {
                int id;
                cout << "ID del estudiante a dar de baja: ";
                if (!(cin >> id)) {
                    cout << "Error: El ID debe ser un numero entero." << endl;
                    limpiarBuffer();
                    break;
                }
                limpiarBuffer();
                sistema.bajaEstudiante(id);
                break;
            }
            case 5: {
                string nombre;
                cout << "Nombre de la asignatura: ";
                getline(cin, nombre);
                sistema.crearAsignatura(nombre);
                break;
            }
            case 6: {
                string nombre;
                cout << "Nombre de la asignatura a eliminar: ";
                getline(cin, nombre);
                sistema.eliminarAsignatura(nombre);
                break;
            }
            case 7: {
                int id;
                string asignatura;
                cout << "ID del estudiante: ";
                if (!(cin >> id)) {
                    cout << "Error: El ID debe ser un numero entero." << endl;
                    limpiarBuffer();
                    break;
                }
                limpiarBuffer();
                cout << "Nombre de la asignatura: ";
                getline(cin, asignatura);
                if (sistema.matricular(id, asignatura)) {
                    cout << "Matricula realizada correctamente." << endl;
                }
                break;
            }
            case 8: {
                int id;
                string asignatura;
                cout << "ID del estudiante: ";
                if (!(cin >> id)) {
                    cout << "Error: El ID debe ser un numero entero." << endl;
                    limpiarBuffer();
                    break;
                }
                limpiarBuffer();
                cout << "Nombre de la asignatura: ";
                getline(cin, asignatura);
                sistema.desmatricular(id, asignatura);
                break;
            }
            case 9:
                sistema.listarEstudiantes();
                break;
            case 10:
                sistema.listarAsignaturas();
                break;
            case 11: {
                string asignatura;
                cout << "Nombre de la asignatura: ";
                getline(cin, asignatura);
                sistema.estudiantesPorAsignatura(asignatura);
                break;
            }
            case 12: {
                int id;
                cout << "ID del estudiante: ";
                if (!(cin >> id)) {
                    cout << "Error: El ID debe ser un numero entero." << endl;
                    limpiarBuffer();
                    break;
                }
                limpiarBuffer();
                sistema.asignaturasPorEstudiante(id);
                break;
            }
            case 13: {
                cout << "Ejecutando bateria de pruebas"<<endl;
                ejecutarPruebas();
                break;
            }
            case 14: {
                sistema.rankingAsignaturas();
                break;
            }
            case 15: {
                string nombre;
                cout << "Nombre del estudiante a buscar: ";
                getline(cin, nombre);
                sistema.buscarPorNombre(nombre);
                break;
            }
            case 16: {
                sistema.mostrarEstadisticas();
                break;
            }
            case 0:
                cout << "Saliendo del sistema..." << endl;
                break;
            default:
                cout << "Opcion no valida." << endl;
                break;
        }
    }
    return 0;
}

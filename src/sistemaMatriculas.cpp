/**
 * @file SistemaMatriculas.cpp
 * @brief Implementación de los métodos de la clase SistemaMatriculas.
 */

#include "SistemaMatriculas.h"
#include <fstream>

using namespace std;

void SistemaMatriculas::altaEstudiante(int id, const string& nombre) {
    //revisar la validez de los datos
    if (id <= 0) {
        cout << "Error: El ID debe ser positivo" << endl;
        return;
    }else if(nombre.empty()){
        cout << "Error: El nombre no puede estar vacío." << endl;
        return;
    }

    //procede al intento de insercion si los datos son validos
    pair<map<int, Estudiante>::iterator, bool> res;
    res = estudiantes.insert(make_pair(id, Estudiante(id, nombre)));

    if (res.second) {
        cout << "Estudiante con el ID " << id << " ha sido registrado de forma exitosa." << endl;
    } else {
        cout << "Error: El ID " << id << " ya está registrado." << endl;
    }
}



void SistemaMatriculas::bajaEstudiante(int id) {
    int borrado = estudiantes.erase(id);
    if (borrado > 0) {
        cout << "Estudiante eliminado." << endl;
        //desmatricular al alumno de las asignaturas 
        //dentro del if para solo recorrer las asignaturas en el caso previamente comprobado de que exista el alumno
        for (map<Asignatura, set<int>>::iterator it = matriculas.begin(); it != matriculas.end(); ++it) {
            int res = it->second.erase(id);
            if(res>0){
                cout << "Estudiante Desmatriculado de: " << it->first.getNombre() << endl;
            }
        }
    } else {
        cout << "Error: No existe ningún estudiante con ese ID." << endl;
    }
}


void SistemaMatriculas::crearAsignatura(const string& nombre) {
    if (nombre.empty()) {
        cout << "Error: El nombre de la asignatura no puede estar vacío." << endl;
        return;
    }
    //tras revisar que no es cadena vacia
    pair<set<Asignatura>::iterator, bool> res = asignaturas.insert(Asignatura(nombre));
    if (res.second) {
        cout << "Asignatura creada correctamente." << endl;
    } else {
        cout << "Error: La asignatura ya existía." << endl;
    }
}



void SistemaMatriculas::eliminarAsignatura(const string& nombre) {
    if (nombre.empty()) {
        cout << "Error: El nombre de la asignatura no puede estar vacio" << endl;
        return;
    }

    Asignatura asig(nombre);
    int borrada = asignaturas.erase(asig);

    if (borrada > 0) {
        matriculas.erase(asig);
        cout << "Asignatura: " << nombre << " eliminada y matrículas asociadas." << endl;
    } else {
        cout << "Error: No existe ninguna asignatura con el nombre " << nombre << endl;
    }
}


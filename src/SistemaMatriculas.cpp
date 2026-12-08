/**
 * @file SistemaMatriculas.cpp
 * @brief Implementación de los métodos de la clase SistemaMatriculas.
 */

#include "SistemaMatriculas.h"
#include <fstream>
#include <sstream>

using namespace std;

SistemaMatriculas::SistemaMatriculas(){}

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

bool SistemaMatriculas::matricular(int id, const string& asignatura) {
    Asignatura asig(asignatura);

    if (asignaturas.find(asig) == asignaturas.end()) {
        cout << "Asignatura desconocida." << endl;
        return false;
    }
    if (estudiantes.find(id) == estudiantes.end()) {
        cout << "Estudiante no conocido." << endl;
        return false;
    }

    // Si la asignatura no existe
    if (matriculas.find(asig) == matriculas.end()) {
        pair<Asignatura, set<int>> anadir;
        anadir.first = asig;
        anadir.second.insert(id);
        matriculas.insert(anadir);
    } else {
        set<int>& alumnos = matriculas[asig];
        if (alumnos.find(id) != alumnos.end()) {
            cout << "El estudiante ya estaba matriculado." << endl;
            return false;
        } else {
            alumnos.insert(id);
        }
    }

    return true;
}

bool SistemaMatriculas::desmatricular(int id, const string& asignatura){
    if(asignaturas.find(asignatura) == asignaturas.end()){
        cout << "No existe esa asignatura"<<endl;
        return false;
    }
    if(matriculas.find(asignatura)== matriculas.end()){
        cout << "No hay nadie matriculado en esa asignatura"<<endl;
        return false;
    }
    set<int> & alumnos = matriculas[asignatura];
    if(!alumnos.erase(id)){
        cout << "El estudiante no estaba matriculado"<<endl;
        return false;
    } else {
        cout << "Estudiante desmatriculado"<<endl;
        return true;
    }
}
void SistemaMatriculas::listarEstudiantes()const{
    cout << "Los estudiantes son: "<<endl;
    for(const auto& estudiante : estudiantes){
        cout << "- "<< estudiante.second << endl; 
    }
}
void SistemaMatriculas::listarAsignaturas()const{
    cout << "Las asignaturas que hay son: "<<endl;
    for (const auto& asignatura : asignaturas){
        cout << "- "<<asignatura <<endl;
    }
}
void SistemaMatriculas::estudiantesPorAsignatura(const string& asignatura)const{
    if(asignaturas.find(asignatura)==asignaturas.end()){
        cout << "No existe la asignatura"<<endl;
    } else {
        auto it = matriculas.find(asignatura);
        if(it == matriculas.end() || it->second.empty()){
            cout << "No tiene alumnos matriculados la asignatura"<<endl;
        }else {
            cout << "Estudiantes de la asignatura "<<asignatura <<endl;
            const set<int>& alumnos = it->second;
            for ( int id : alumnos){
                const Estudiante& es = estudiantes.find(id)->second;
                cout << "- "<< es<<endl;
            }
        }
    }
}
void SistemaMatriculas::asignaturasPorEstudiante(const int id)const{
    
    if(estudiantes.find(id)!= estudiantes.end()){
        const Estudiante& es = estudiantes.find(id)->second;
        cout << "Asignaturas donde el estudiante " << es << " esta matriculado."<<endl;
        for(const auto& asignatura : matriculas){
            if(asignatura.second.find(id)!=asignatura.second.end()){
                cout << "- "<< asignatura.first<<endl;
            }
        }
    } else {
        cout << "El estudiante no existe"<<endl;
    }
}
bool SistemaMatriculas::cargarEstudiantes(const string& rutaFichero){
    ifstream f;
    f.open(rutaFichero);
    if(!f.is_open()){
        cout << "No se pudo abrir el fichero "<<rutaFichero<<endl;
        return false;
    }
    string linea;
    while(getline(f,linea)){
        istringstream flujo(linea);
        int id;
        string nombre;
        if((flujo >> id)){
            getline(flujo>>ws, nombre);
            altaEstudiante(id,nombre);
        }
    }
    return true;
}

bool SistemaMatriculas::cargarAsignaturas(const string& rutaFichero){
    ifstream f;
    f.open(rutaFichero);
    if(!f.is_open()){
        cout << "No se pudo abrir el fichero "<<rutaFichero<<endl;
        return false;
    }
    string linea;
    while(getline(f,linea)){
        crearAsignatura(linea);
    }
    return true;
}

void SistemaMatriculas::mostrarEstadisticas() const {
    size_t totalEstudiantes = estudiantes.size();
    size_t totalAsignaturas = asignaturas.size();
    size_t totalMatriculas = 0;

    for(const auto & entrada : matriculas) {
        totalMatriculas += entrada.second.size();
    }

    double media = 0.0;
    if(totalAsignaturas > 0) {
        media = static_cast<double>(totalMatriculas) / totalAsignaturas; // Uso de LLM para consultar como pasar totalMatriculas a decimal
    }

    cout << "\n===== ESTADISTICAS GENERALES =====\n";

    cout << "Total de estudiantes: " << totalEstudiantes << "\n";

    cout << "Total de asignaturas: " << totalAsignaturas << "\n";

    cout << "Total de matriculas: " << totalMatriculas << "\n";

    cout << "Media de alumnos por asignatura: " << fixed << setprecision(2) << media << "\n";

}
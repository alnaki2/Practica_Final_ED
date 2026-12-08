#include "Estudiante.h"
#include <iostream>
using namespace std;

// Uso de LLM para afianzar el uso de la lista de inicializacion y que el constructor sea un poco mas eficiente
Estudiante::Estudiante(int _id, const string & _nombre): id(_id), nombre(_nombre) {}    

int Estudiante::getId() const {
    return id;
}

string Estudiante::getNombre() const {
    return nombre;
}

void Estudiante::mostrar() const {
    cout << *this << endl;  //usamos *this para representar el Estudiante y hacer uso del operator<<
}

bool Estudiante::operator<(const Estudiante& otro) const {
    return this->id < otro.id;
}

ostream & operator<<(ostream & os, const Estudiante & e) {
    os << "[" << e.getId() << "] " << e.getNombre();
    return os;
}

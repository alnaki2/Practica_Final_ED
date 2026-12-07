#include "Asignatura.h"

Asignatura::Asignatura()
{

}

Asignatura::~Asignatura()
{

}


bool Asignatura::operator<(const Asignatura& otra) const{
    return this->nombre < otra.nombre;
}
#include "Estudiante.h"

Estudiante::Estudiante()
{

}

Estudiante::~Estudiante()
{

}

bool Estudiante::operator<(const Estudiante& otro) const {
    return this->id < otro.id;
}
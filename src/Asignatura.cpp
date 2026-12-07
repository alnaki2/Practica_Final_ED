#include "Asignatura.h"

Asignatura::Asignatura(){}
Asignatura::Asignatura(const std::string& nombre){this->nombre = nombre;}
string Asignatura::getNombre() const{return nombre;}
void Asignatura::setNombre(const string &nombre){this->nombre = nombre;}

bool Asignatura::operator<(const Asignatura& otra) const{
    return this->nombre < otra.nombre;
}
bool Asignatura::operator==(const Asignatura& otra) const{
    return(this->nombre == otra.nombre);
}
ostream& operator<<(std::ostream& os, const Asignatura& a){
    os << a.getNombre();
    return os;
}

istream& operator>>(std::istream& is, Asignatura& a){
    string texto;
    if(getline(is,texto))
        a.setNombre(texto);
    return is;
}

#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include <iostream>
#include <string>

class Estudiante
{
private:
    int id;
    std::string nombre;    
public:
    Estudiante();
    Estudiante(int id, std::string nombre);
    ~Estudiante();


    /**
     * @brief Sobrecarga del operador < para contenedores ordenados.
     * Ordena los estudiantes de forma ascendente según su id.
     * @param otro Objeto Estudiante con el que se compara.
     * @return true si el id del estudiante actual es menor que el de 'otro', false en caso contrario.
     */
    bool operator<(const Estudiante& otro) const;
};

#endif
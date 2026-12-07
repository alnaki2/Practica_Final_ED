#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include <string>
using namespace std;

class Estudiante {
private:
    int id;
    string nombre;


public:

    /**
     * @brief Constructor de Estudiante
     * @param _id id del estudiante
     * @param _nombre nombre del estudiante
     * @note pasamos el string por referencia para ahorrarnos el copiarlo 
     *       ademas es const para no modificarlo por error
     */
    Estudiante(int _id,const string & _nombre);

    /**
     * @brief getter de Id
     * @return Id del estudiante
     */
    int getId() const;

    /**
     * @brief getter de nombre
     * @return Nombre del estudiante
     */
    string getNombre() const;

    /**
     * @brief muestra los datos del estudiante
     */
    void mostrar() const;


    /**
     * @brief Sobrecarga del operador < para contenedores ordenados.
     * Ordena los estudiantes de forma ascendente según su id.
     * @param otro Objeto Estudiante con el que se compara.
     * @return true si el id del estudiante actual es menor que el de 'otro', false en caso contrario.
     */
    bool operator<(const Estudiante& otro) const;



};
ostream & operator<<(ostream & os , const Estudiante & e);

#endif
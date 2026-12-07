/**
 * @file Asignatura.h
 * @brief Especificación de la clase Asignatura para el sistema de gestión de matriculas.
 */

#ifndef ASIGNATURA_H
#define ASIGNATURA_H

#include <iostream>
#include <string>

/**
 * @class Asignatura
 * @brief Representa una asignatura identificada por su nombre unico.
 */
class Asignatura {
private:
    std::string nombre;  ///< Nombre unico de la asignatura

public:
    /**
     * @brief Constructor por defecto.
     * Inicializa el nombre de la asignatura a cadena vacia.
     */
    Asignatura();

    /**
     * @brief Constructor con parametros.
     * @param nombre Nombre unico de la asignatura.
     */
    Asignatura(const std::string& nombre);

    /**
     * @brief Obtiene el nombre de la asignatura.
     * @return Cadena con el nombre de la asignatura.
     */
    std::string getNombre() const;

    /**
     * @brief Modifica el nombre de la asignatura.
     * @param nombre Nuevo nombre a asignar.
     */
    void setNombre(const std::string& nombre);

    /**
     * @brief Muestra por consola la información de la asignatura.
     */
    void mostrar() const;

    /**
     * @brief Sobrecarga del operador < para contenedores ordenados (set/map).
     * Ordena las asignaturas alfabeticamente por su nombre.
     * @param otra Asignatura con la que comparar.
     * @return true si el nombre actual es alfabeticamente anterior al de otra.
     */
    bool operator<(const Asignatura& otra) const;

    /**
     * @brief Sobrecarga del operador de igualdad (==).
     * @param otra Asignatura con la que comparar.
     * @return true si ambas asignaturas tienen el mismo nombre.
     */
    bool operator==(const Asignatura& otra) const;
};

/**
 * @brief Sobrecarga del operador de salida (<<) para imprimir una Asignatura por flujo.
 * @param os Flujo de salida.
 * @param a Objeto Asignatura a imprimir.
 * @return Referencia al flujo de salida.
 */
std::ostream& operator<<(std::ostream& os, const Asignatura& a);

/**
 * @brief Sobrecarga del operador de entrada (>>) para leer una Asignatura desde fichero o consola.
 * @param is Flujo de entrada.
 * @param a Objeto Asignatura donde almacenar los datos leídos.
 * @return Referencia al flujo de entrada.
 */
std::istream& operator>>(std::istream& is, Asignatura& a);

#endif
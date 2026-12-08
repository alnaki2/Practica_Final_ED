/**
 * @file SistemaMatriculas.h
 * @brief Especificación de la clase SistemaMatriculas para la integral de alumnos, asignaturas y matriculas.
 */

#ifndef SISTEMAMATRICULAS_H
#define SISTEMAMATRICULAS_H

#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <utility>
#include <string>
#include <map>
#include <set>
#include "Estudiante.h"
#include "Asignatura.h"

/**
 * @class SistemaMatriculas
 * @brief Controlador principal del sistema.
 *
 * Gestiona las entidades Estudiantes y Asignaturas
 * garantizando la unicidad de claves, la consistencia entre referencias en borrados.
 */
class SistemaMatriculas {
private:
    std::map<int, Estudiante> estudiantes;               ///< Asocia ID unico a Objeto Estudiante
    std::set<Asignatura> asignaturas;                    ///< Catalogo único y ordenado de asignaturas
    std::map<Asignatura, std::set<int>> matriculas;      ///< Asocia cada Asignatura a un Conjunto ordenado de IDs matriculados


public:
    /**
     * @brief Constructor por defecto.
     * inicializa los contenedores vacíos de forma.
     */
    SistemaMatriculas();


    /**
     * @brief Da de alta un nuevo estudiante en el sistema.
     * @param id Identificador unico del estudiante.
     * @param nombre Nombre completo del estudiante (no vacio).
     */
    void altaEstudiante(int id, const std::string& nombre);

    /**
     * @brief Da de baja a un estudiante y lo elimina de todas sus matrículas activas.
     * @param id Identificador del estudiante a eliminar.
     */
    void bajaEstudiante(int id);


    /**
     * @brief Crea una nueva asignatura en el catalogo si no existe previamente.
     * @param nombre Nombre de la asignatura (no vacío).
     */
    void crearAsignatura(const std::string& nombre);

    /**
     * @brief Elimina una asignatura del catalogo y borra sus matrículas asociadas.
     * @param nombre Nombre de la asignatura a eliminar.
     */
    void eliminarAsignatura(const std::string& nombre);


    /**
     * @brief Matricula a un estudiante existente en una asignatura existente, evitando duplicados.
     * @param id Identificador del estudiante.
     * @param nombreAsignatura Nombre de la asignatura.
     * @return true si se pudo matricular al estudiante, false en cualquier otro caso
     */
    bool matricular(int id, const std::string& nombreAsignatura);

    /**
     * @brief Desmatricula a un estudiante de una asignatura concreta.
     * @param id Identificador del estudiante.
     * @param nombreAsignatura Nombre de la asignatura.
     * @return true si se pudo desmatricular al estudiante, false en cualquier otro caso.
     */
    bool desmatricular(int id, const std::string& nombreAsignatura);


    /**
     * @brief Muestra por consola todos los estudiantes ordenados por su ID.
     */
    void listarEstudiantes() const;

    /**
     * @brief Muestra por consola todas las asignaturas existentes ordenadas segun su criterio.
     */
    void listarAsignaturas() const;

    /**
     * @brief Lista los estudiantes matriculados en una asignatura especifica.
     * @param nombreAsignatura Nombre de la asignatura a consultar.
     */
    void estudiantesPorAsignatura(const std::string& nombreAsignatura) const;

    /**
     * @brief Lista todas las asignaturas en las que está matriculado un estudiante concreto.
     * @param id Identificador del estudiante a consultar.
     */
    void asignaturasPorEstudiante(int id) const;


    /**
     * @brief Carga estudiantes desde un fichero de texto.
     * @param rutaFichero Ruta al archivo de datos (ej. "data/students.txt").
     * @return true si el fichero se abrió y leyó correctamente, false en caso de error.
     */
    bool cargarEstudiantes(const std::string& rutaFichero);

    /**
     * @brief Carga asignaturas desde un fichero de texto.
     * @param rutaFichero Ruta al archivo de datos (ej. "data/subjects.txt").
     * @return true si el fichero se abrió y leyó correctamente, false en caso de error.
     */
    bool cargarAsignaturas(const std::string& rutaFichero);

    /**
     * @brief Calcula y muestra las estadisticas generales del sistema
     */
    void mostrarEstadisticas() const;
};

#endif
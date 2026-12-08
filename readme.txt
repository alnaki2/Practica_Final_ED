Práctica Final de Estructura de Datos

1º Qué se ha hecho y cómo
 - Se ha creado la clase Estudiante, que almacena el ID como identificador y el nombre del mismo.
 - Se ha creado la clase Asignatura, que solo posee el nombre.
 - Se ha creado la clase SistemaMatricula, eje central de la tarea, donde integra distintas partes de lo anterior.

La estructura seguida ha sido la siguiente:
 - map<int,Estudiante>: Debido a que ordena el ID y busca en O(log n)
 - set<Asignatura>: No permite duplicados y ordena.
 - map<Asignatura,set<int>>: Se ordena por Asignatura y el set nos permite agregar mas de un ID en este apartado.

Esta estructura es obligatoria.

Tras esto se ha hecho la parte opcional:
	1º Búsqueda por nombre: unordered_map<string,vector<int>>: Se ha seguido las pautas dadas en las últimas clases para crear un mapa hash y poder realizar busquedas de estudiante lo más eficiente posible.
	2º Ranking de asignaturas: vector + sort: Se ha hecho un vector ordenado con las asignaturas para poder saber cual es aquella en la que más matriculados hay.
	3º Estadísticas generales: Mediante metodos ya existentes, se ha hecho creado este metodo para sacar estadisticas generales.

2º Participantes y sus partes.

	Álvaro Pérez Sánchez: Se ha encargado del control de GitHub creando el repositorio y ayudando, además de desarrollar e implementar la clase Estudiante y la parte opcional Estadísticas generales.
	Pablo Sánchez Hidalgo: Se ha encargado plenamente de Asignatura, ha hecho los apartados de los metodos matricular y desmatricular, listar, estudiante/asignatura por asignatura/estudiante, la carga y la búsqueda por nombre todo dentro de SistemaMatriculas.
	Victor Sánchez Mula: Se ha encargado completamente del main y también de alta y baja de tanto estudiante como asignatura.

3º Limitaciones y cosas que no funcionan
No tenemos constancia de posibles fallos actuales

4º Uso de LLM
Se ha usado el LLM como tutor para ayudar a la hora de intentar afrontar algunos terminos con tal de que todo funcione lo mejor posible.

Se ha encargado:
	Indicarnos errores cuando se hace una serie de combinaciones en el main (Control + D, mediante cin.eof())
	Estructura del esquema de lectura istringstream
	Indicar texto mal puesto.
	Diseñar búsqueda por nombres, se uso su idea para empezar a implementar los metodos.
	Se uso como tester para intentar encontrar todos los errores posibles.
	Obtención de la media, como puede verse en mostartestadisticas()
	Asesoramiento a la hora del orden de prueba de archivos.
	Creación del archivo de Doxygen y Makefile.
	Indicaciones de falta de documentación en punto clave
	Revision del código
	Ayuda con Git (Para Pablo)
	Lista inicial de ideas en un LLM posteriormente cada uno implemento la suya a su manera, respecto a la parte opcional.

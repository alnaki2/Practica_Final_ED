# Makefile de la Practica Final de Estructuras de Datos
#   make        -> compila el programa (practica_final)
#   make run    -> compila y ejecuta con los ficheros de data/
#   make doc    -> genera la documentacion con Doxygen en doc/html
#   make clean  -> borra objetos, ejecutable y documentacion generada

CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -Iinclude

SRCS   = src/main.cpp src/SistemaMatriculas.cpp src/Estudiante.cpp src/Asignatura.cpp
OBJS   = $(SRCS:.cpp=.o)
TARGET = practica_final

.PHONY: all run doc clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET) data/estudiantes.txt data/asignaturas.txt

doc:
	doxygen Doxyfile

clean:
	rm -f src/*.o $(TARGET)
	rm -rf doc

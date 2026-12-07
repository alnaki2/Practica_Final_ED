CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -Iinclude

SRCS = src/main.cpp src/SistemaMatriculas.cpp src/Estudiante.cpp src/Asignatura.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = practica_final

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET) data/estudiantes.txt data/asignaturas.txt

clean:
	rm -f src/*.o $(TARGET)
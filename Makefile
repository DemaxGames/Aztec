TARGET = aztec

SRC = src/

CPPSRC = $(wildcard $(SRC)*.cpp)

OBJ = $(patsubst src/%.cpp, build/%.o, $(CPPSRC))
OBJ := $(filter-out build/Window.o, $(OBJ))

TARGET: build $(OBJ)
	g++ $(OBJ) -O9 -o $(TARGET)

build/%.o: src/%.cpp
	g++ -Iinclude -O9 -c $< -o $@

build:
	mkdir build
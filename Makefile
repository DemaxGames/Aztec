TARGET = aztec

SRC = src/

CPPSRC = $(wildcard $(SRC)*.cpp)

OBJ = $(patsubst src/%.cpp, build/%.o, $(CPPSRC))

TARGET: build $(OBJ)
	g++ $(OBJ) -luser32 -lgdi32 -o $(TARGET)

build/%.o: src/%.cpp
	g++ -Iinclude -O9 -c $< -o $@

build:
	mkdir build
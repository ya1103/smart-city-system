CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Iinc -MMD -MP
SRC = $(wildcard src/*.cpp)
OBJ = $(patsubst src/%.cpp, obj/%.o, $(SRC))
TARGET = smart_city

.PHONY: build run clean

build: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET)

obj/%.o: src/%.cpp
	@mkdir -p obj
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: build
	./$(TARGET)

clean:
	rm -rf obj $(TARGET)

-include $(OBJ:.o=.d)
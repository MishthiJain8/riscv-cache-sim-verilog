CXX := c++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2 -Iinclude
BUILD := build
TARGET := $(BUILD)/riscv-sim
SRC := src/main.cpp src/simulator.cpp src/parser.cpp src/cache.cpp

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(SRC) include/*.hpp
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

test: $(TARGET)
	./$(TARGET) programs/vector_sum.rvasm

clean:
	rm -rf $(BUILD)


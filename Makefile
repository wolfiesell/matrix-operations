# Simple Makefile for matrix operations
CXX = g++
CXXFLAGS = -Wall -std=c++17
TARGET = matrix
SRC = matrix.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

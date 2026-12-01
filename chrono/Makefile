.PHONY: all run

all: chrono

chrono: src/main.cpp src/chrono.hpp
	$(CXX) -std=c++17 src/main.cpp -o chrono

run: chrono
	@./chrono

CXX = g++

FLAGS = -std=c++23 -g -O0

OUTPUT = lisp

project:
	$(CXX) $(FLAGS) main.cpp -o build/$(OUTPUT)

# Assignment 1 — Computer Graphics (OpenGL)
# Author: Adel Temerkulova (SE-2308)

CXX      = g++
CXXFLAGS = -std=c++17 -O2
LIBS     = -lglfw -lGLEW -lGL -ldl -pthread

# Targets
all: red_triangle polygons

red_triangle: red_triangle.cpp
	$(CXX) $(CXXFLAGS) red_triangle.cpp -o red_triangle $(LIBS)

polygons: polygons.cpp
	$(CXX) $(CXXFLAGS) polygons.cpp -o polygons $(LIBS)

# Run commands
run_triangle: red_triangle
	./red_triangle

run_polygons: polygons
	./polygons

# Clean compiled files
clean:
	rm -f red_triangle polygons

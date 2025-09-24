Assignment 1 — Computer Graphics (OpenGL)

Author: Adel Temerkulova
Group: SE-2308
Date: September 2025

---------------------------------------------
Overview
---------------------------------------------
This assignment consists of two programming tasks
implemented in C++ using OpenGL, GLFW, and GLAD.

Task 1 (red_triangle.cpp):
 - Draws a red triangle in a 500x500 window.
 - By modifying the vertex data, the program can
   also display a blue square.
 - Demonstrates basic use of VAO/VBO and shaders.

Task 2 (polygons.cpp):
 - Draws multiple shapes in a 500x500 window:
     * Circle
     * Ellipse
     * Layered (nested) squares
     * Triangle
 - Each shape is drawn using modern OpenGL (VAO, VBO, shaders).
 - Colors vary depending on angle or radius, as required.

---------------------------------------------
Files
---------------------------------------------
 - red_triangle.cpp   : Source code for Task 1
 - polygons.cpp       : Source code for Task 2
 - Makefile           : Example build script for Linux
 - README.txt         : Project documentation

---------------------------------------------
Build and Run (Linux/MacOS)
---------------------------------------------
Requirements:
 - g++ (C++17 or newer)
 - OpenGL libraries
 - GLFW, GLEW

Commands:
  make
  ./red_triangle
  ./polygons

---------------------------------------------
Build and Run (Windows, Visual Studio)
---------------------------------------------
 - Open the project in Visual Studio.
 - Add the .cpp files to the project.
 - Build (Ctrl+Shift+B).
 - Run (Ctrl+F5).

---------------------------------------------
Notes
---------------------------------------------
This assignment was implemented and tested
on Windows using Visual Studio, GLFW, and GLAD.
The provided Makefile is included for completeness
for Linux/Mac environments.

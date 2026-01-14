#ifndef PROGRAM_H
#define PROGRAM_H

#include<GLFW/glfw3.h>

#pragma once

void init_program(GLFWwindow* window);
void renderFrame(GLFWwindow* window);
void updateValues(GLFWwindow* window);
void sendObjectsToShader(); 
void sendValuesToShader();
void cleanup();
void addObjects(); 
#endif

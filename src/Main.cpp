#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include"program.h"

const int WINDOW_WIDTH = 1920;
const int WINDOW_HEIGHT = 1080;


/**
* @brief Sets up an openGL window with the parameters width and height. 
* 
* @param width Width of the window.
* @param height Height of the window.
* @return GLFWwindow The created openGL window. 
*/
GLFWwindow* setupWindow(int width, int height)
{
	// Start glfw 
	glfwInit();

	// Need to tell glfw which version to use. (Hints)
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4); 
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); 

	
	// Create window 
	GLFWwindow* window = glfwCreateWindow(width, height, "Mandelbulb", NULL, NULL); 
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl; 
		glfwTerminate();
		return NULL; 
	}

	// In order to see the window, have to make it a part of the current context. 
	glfwMakeContextCurrent(window);

	gladLoadGL();

	return window; 
}


/*
	Much of the setup has been taken directly from a the YouTube video from 
	Free code camp: 
*/
int main()
{
	// Start up openGL and set up the window. 
	GLFWwindow* window = setupWindow(WINDOW_WIDTH, WINDOW_HEIGHT); 
	if (window == NULL)
	{
		return 1; 
	}
	
	// Setup the buffers and values that will be passed to the shader.
	init_program(window);

	// Main loop. 
	while (!glfwWindowShouldClose(window))
	{
		updateValues(window); 
		renderFrame(window); 
	}

	// Make sure everything closes as it should.
	cleanup(); 
	glfwDestroyWindow(window); 
	glfwTerminate(); 
	return 0;
}
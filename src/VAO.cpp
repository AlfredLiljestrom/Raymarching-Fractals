#include"VAO.h"
#include<iostream>

/*
	This file is by large fully taken from the tutorial on openGL in c++ by freeCodeCamp.org. 
	The YouTube video is: https://www.youtube.com/watch?v=45MIykWJ-C4&t=2597s&ab_channel=freeCodeCamp.org 
*/

/**
* @brief Makes it possible to create the VAO object without
* needing to do anything else. Very useful later on.
*/
VAO::VAO(){
	VAO_ID = 0; 
}

void VAO::Initialize()
{
	glGenVertexArrays(1, &VAO_ID);
	if (VAO_ID == 0) {
		std::cerr << "Failed to generate VAO!" << std::endl;
	}
}

/**
* @brief Links the VBO to the array of vertex buffers (VAO). 
* 
* Might need a bit more explanation. 
*/
void VAO::LinkVBO(VBO VBO, GLuint layout, GLuint numComponents, GLenum type, GLsizeiptr stride, void* offset)
{
	// Need to bind the VBO in order to change it. 
	VBO.Bind(); 

	if (glGetError() != GL_NO_ERROR) {
		std::cerr << "Error occurred while binding VBO" << std::endl;
	}

	glVertexAttribPointer(layout, numComponents, type, GL_FALSE, stride, offset);
	glEnableVertexAttribArray(layout);
	VBO.Unbind(); 
}

void VAO::Bind()
{
	glBindVertexArray(VAO_ID);
}

void VAO::Unbind()
{
	glBindVertexArray(0);
}

void VAO::Delete()
{
	glDeleteVertexArrays(1, &VAO_ID);
}
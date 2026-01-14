#include"VBO.h"

/*
	This file is by large fully taken from the tutorial on openGL in c++ by freeCodeCamp.org.
	The YouTube video is: https://www.youtube.com/watch?v=45MIykWJ-C4&t=2597s&ab_channel=freeCodeCamp.org
*/


/**
* @brief Makes it possible to create the VBO object without
* needing to do anything else. Very useful later on.
*/
VBO::VBO() {
	VBO_ID = 0; 
}

/**
* @brief Sets up the buffer with the given vertices. 
* 
* @param vertices The given vertices to be put into the buffer. 
* @param size The total size of the given vertices. 
*/
void VBO::Initialize(GLfloat* vertices, GLsizeiptr size)
{
	glGenBuffers(1, &VBO_ID);
	glBindBuffer(GL_ARRAY_BUFFER, VBO_ID);
	glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);

}

void VBO::Bind()
{
	glBindBuffer(GL_ARRAY_BUFFER, VBO_ID);
}

void VBO::Unbind()
{
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void VBO::Delete()
{
	glDeleteBuffers(1, &VBO_ID);
}
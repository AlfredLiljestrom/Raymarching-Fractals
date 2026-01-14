#ifndef VBO_CLASS_H
#define VBO_CLASS_H

#pragma once

#include<glad/glad.h>

class VBO
{
	public:
		GLuint VBO_ID;
		VBO(); 

		/**
		* @brief Sets up the buffer with the given vertices.
		*
		* @param vertices The given vertices to be put into the buffer.
		* @param size The total size of the given vertices.
		*/
		void Initialize(GLfloat* vertices, GLsizeiptr size);
		void Bind();
		void Unbind(); 
		void Delete();

};

#endif
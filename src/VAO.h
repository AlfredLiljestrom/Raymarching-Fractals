#ifndef VAO_CLASS_H
#define VAO_CLASS_H

#pragma once

#include<glad/glad.h>
#include"VBO.h"

class VAO
{
public:
	GLuint VAO_ID;
	VAO();

	void Initialize(); 
	void LinkVBO(VBO VBO, GLuint layout, GLuint numComponents, GLenum type, GLsizeiptr stride, void* offset); 

	void Bind();
	void Unbind();
	void Delete();

};

#endif

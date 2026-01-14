#include<fstream>
#include<sstream>
#include<string>
#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include"ShaderManager.h"

/*
	This file is by large fully taken from the tutorial on openGL in c++ by freeCodeCamp.org.
	The YouTube video is: https://www.youtube.com/watch?v=45MIykWJ-C4&t=2597s&ab_channel=freeCodeCamp.org
*/

/**
* @brief Makes it possible to create the ShaderManager object without 
* needing to do anything else. Very useful later on. 
*/
ShaderManager::ShaderManager(){
	shaderProgramID = 0; 
}

/**
* @brief Function to read shader source code from a file. 
* 
* @param filepath The directory path to the shader file
* @return std::string The code from the shader or "" if file couldn't be opened
* 
* @note If the file is in the same directory, the whole path is not needed. 
*/
std::string ShaderManager::loadShaderSource(const std::string& filepath) {
	std::ifstream file(filepath.c_str());
	if (!file.is_open()) {
		std::cerr << "Failed to open shader file: " << filepath << std::endl;
		return "";
	}

	std::stringstream buffer;
	buffer << file.rdbuf(); // Read file contents into buffer
	return buffer.str();
}

/**
* @brief Sets up the shaderprogram from the code that is in the vertex shader at vertexPath 
* and the fragment shader that is in fragmentPath. 
*
* @param vertexPath The path to where the vertex shader code is in the directory. 
*
* @note If the files are in the same directory, the whole path is not needed. 
*/
void ShaderManager::Initialize(const std::string& vertexPath, const std::string& fragmentPath)
{
	// Takes in the code as string from both of the shaders. 
	std::string vertexCode = loadShaderSource(vertexPath);
	std::string fragmentCode = loadShaderSource(fragmentPath);

	const char* vertexShaderSource = vertexCode.c_str();
	const char* fragmentShaderSource = fragmentCode.c_str();

	// Creates and compiles the vertex shader from the source code. 
	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);

	// Checks if there where any compilation errors for vertex shader, if so print them. 
	GLint success;
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success) {
		char infoLog[1024];
		glGetShaderInfoLog(vertexShader, 1024, NULL, infoLog);
		std::cerr << "Vertex Shader Compilation Error:\n" << infoLog << std::endl;
	}

	// Creates and compiles the fragment shader from the source code. 
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);

	// Checks if there where any compilation errors for fragment shader, if so print them. 
	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success) {
		char infoLog[1024];
		glGetShaderInfoLog(fragmentShader, 1024, NULL, infoLog);
		std::cerr << "Fragment Shader Compilation Error:\n" << infoLog << std::endl;
	}

	// Puts both the vertex- and fragment shader into one shader program. 
	shaderProgramID = glCreateProgram();
	glAttachShader(shaderProgramID, vertexShader);
	glAttachShader(shaderProgramID, fragmentShader);
	glLinkProgram(shaderProgramID);

	// Clean up. 
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

void ShaderManager::Activate()
{
	glUseProgram(shaderProgramID);
}

void ShaderManager::Delete()
{
	glDeleteProgram(shaderProgramID); 
}
#ifndef SHADER_MANAGER_H
#define SHADER_MANAGER_H
#pragma once

#include <string>
#include<GLFW/glfw3.h>




class ShaderManager
{
	public:
		GLuint shaderProgramID;
		ShaderManager(); 
		/**
		* @brief Sets up the shaderprogram from the code that is in the vertex shader at vertexPath
		* and the fragment shader that is in fragmentPath.
		*
		* @param vertexPath The path to where the vertex shader code is in the directory.
		*
		* @note If the files are in the same directory, the whole path is not needed.
		*/
		void Initialize(const std::string& vertexPath, const std::string& fragmentPath); 
		void Activate();
		void Delete(); 
	private:
		/**
		* @brief Function to read shader source code from a file.
		*
		* @param filepath The directory path to the shader file
		* @return std::string The code from the shader or "" if file couldn't be opened
		*
		* @note If the file is in the same directory, the whole path is not needed.
		*/
		std::string loadShaderSource(const std::string& filepath);

};

#endif
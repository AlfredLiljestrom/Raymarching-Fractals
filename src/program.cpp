
#include<glad/glad.h>
#include<glm/glm.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<GLFW/glfw3.h>
#include <vector> 
#include <iostream>

#include "program.h"
#include "ShaderManager.h"
#include "VBO.h"
#include "VAO.h"
#include "camera.hpp"

/*
	The super mega class of the project. The code skeleton for this is mostly taken from the openGL tutorial
	by freeCodeCamp.org: https://www.youtube.com/watch?v=45MIykWJ-C4&t=2597s&ab_channel=freeCodeCamp.org 

	Much inspiration has also been taken from the assignments in the course TDT4230 at NTNU. 
*/


/* 
	In order to make the fragment shader send rays all over the screen, 
	which is essential for making the raymarching algorithm be in charge 
	of whatever happens on the screen, it is simply to create a quad. The 
	uv coordinates is also sent with here and later used. 
	Source: https://michaelwalczyk.com/blog-ray-marching.html 
*/
float quadVertices[] = {
	// positions   // texCoords
	-1.0f, -1.0f,  0.0f, 0.0f,
	 1.0f, -1.0f,  1.0f, 0.0f,
	 1.0f,  1.0f,  1.0f, 1.0f,
	-1.0f,  1.0f,  0.0f, 1.0f
};


glm::vec3 camPos;
glm::vec3 camDir;
float changePower; 
float changePowerAcc;
float aspectRatio; 
int reflectionBounces; 

glm::vec3 center; 
float radius; 
bool focusOnCenter; 

int presentSlide = 0; 
int prevPs = presentSlide;

// Create the buffers and programs for the shader here 
// so that it can be used in multiple places. 
VAO VAO1;
ShaderManager shaderProgram; 
VBO VBO1;

#pragma region Structs and corresponding methods for the objects
/*-- Structs that holds the different objects being sent to the shader --*/
struct Sphere {
	glm::vec3 position; 
	glm::vec3 color; 
	float radius; 
	float reflective;
};

struct LightSource {
	glm::vec3 position; 
	glm::vec3 color; 
};

struct Plane {
	glm::vec3 position;
	glm::vec3 dir1;
	glm::vec3 dir2;
	float d1max;
	float d2max;
	glm::vec3 color;
	float reflective;
};

struct Fractal
{
	glm::vec3 position;
	float size; 
	glm::vec3 colorA;
	glm::vec3 colorB;
	float reflective;
	bool juliaSet; 
	glm::vec3 seed; 
};

std::vector<Sphere> spheres; 
std::vector<LightSource> ls;
std::vector<Plane> planes; 
std::vector<Fractal> fractals;


void addPlane(glm::vec3 pos, glm::vec3 dir1, glm::vec3 dir2, float d1max, float d2max, glm::vec3 color, float reflective)
{
	Plane p; 
	p.position = pos;
	p.dir1 = dir1; 
	p.dir2 = dir2; 
	p.d1max = d1max;
	p.d2max = d2max; 
	p.color = color;
	p.reflective = reflective; 

	planes.push_back(p);
}

void addSphere(glm::vec3 pos, glm::vec3 color, float radius, float reflective)
{
	Sphere s;
	s.position = pos;
	s.color = color;
	s.radius = radius;
	s.reflective = reflective;

	spheres.push_back(s);
}

void addLight(glm::vec3 pos, glm::vec3 color)
{
	LightSource lightSource;
	lightSource.position = pos;
	lightSource.color = color;

	ls.push_back(lightSource);
}

void addFractal(glm::vec3 pos, float size, glm::vec3 colorA, glm::vec3 colorB, float reflective, bool juliaSet, glm::vec3 seed)
{
	Fractal f;
	f.position = pos;
	f.size = size;
	f.colorA = colorA;
	f.colorB = colorB;
	f.reflective = reflective;
	f.juliaSet = juliaSet;
	f.seed = seed; 

	fractals.push_back(f);
}

void addBox(glm::vec3 pos, glm::vec3 color, float size, float reflective, bool frontPanel)
{
	glm::vec3 offsetColor = glm::vec3(0.1, 0.1, 0.3);
	addPlane(pos, glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f), size, size, color + offsetColor, reflective);
	addPlane(pos + glm::vec3(0.0f, 0.0f, size), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f), size, size, color + offsetColor / 4.0f, reflective);
	addPlane(pos + glm::vec3(0.0f, size, 0.0f),  glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), size, size, color, reflective);
	addPlane(pos, glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), size, size, color + offsetColor * 2.0f, reflective);
	addPlane(pos + glm::vec3(size, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f), size, size, color - offsetColor, reflective);

	if (frontPanel) addPlane(pos, glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), size, size, color - 2.0f * offsetColor, reflective);
}
/* ----------------------------------------------------------------------*/
#pragma endregion

void init_program(GLFWwindow* window)
{

	// Load the shaders into one shader program. 
	// This works as long as the shaders are in the same folder. 
	const std::string& vertexPath = "../shaders/vertex_shader.vert";
	const std::string& fragPath = "../shaders/frag_shader.frag";
	shaderProgram.Initialize(vertexPath, fragPath);

	VAO1.Initialize(); 
	VAO1.Bind();
	VBO1.Initialize(quadVertices, sizeof(quadVertices)); 


	// Send the positions of the vertices to the vertex shader. 
	VAO1.LinkVBO(VBO1, 0, 2, GL_FLOAT, 4 * sizeof(float), (void*)0);

	// Send the texture coordinates to the vertex shader. 
	VAO1.LinkVBO(VBO1, 1, 2, GL_FLOAT, 4 * sizeof(float), (void*)(2 * sizeof(float)));

	VAO1.Unbind();
	VBO1.Unbind();

	// Reads the the width and the height of the window. 
	int width, height;
	glfwGetFramebufferSize(window, &width, &height);
	aspectRatio = static_cast<float>(width) / static_cast<float>(height); 


	// Setup Camera
	focusOnCenter = true; 

	center = glm::vec3(0.0f, 0.0f, 5.0);
	radius = 5.0f;
	camDir = glm::vec3(0.0f, 0.0f, 1.0f);
	camPos = center - camDir * radius;

	addObjects(); 
}

/**
* @breif a function for sending all information from the objects to the struct uniforms in the 
* fragment shader. 
* 
* Basicly done the same way as it was done in the assignments in the course. 
*/
void sendObjectsToShader()
{
	// Send spheres to shader. 
	for (int i = 0; i < spheres.size(); ++i) {
		// Construct uniform names dynamically
		std::string posUniformName = "spheres[" + std::to_string(i) + "].position";
		std::string colUniformName = "spheres[" + std::to_string(i) + "].color";
		std::string radiusUniformName = "spheres[" + std::to_string(i) + "].radius";
		std::string reflectiveUniformName = "spheres[" + std::to_string(i) + "].reflective";

		// Get uniform locations for each property (position, color, radius)
		GLint posLoc = glGetUniformLocation(shaderProgram.shaderProgramID, posUniformName.c_str());
		GLint colLoc = glGetUniformLocation(shaderProgram.shaderProgramID, colUniformName.c_str());
		GLint radiusLoc = glGetUniformLocation(shaderProgram.shaderProgramID, radiusUniformName.c_str());
		GLint reflectiveLoc = glGetUniformLocation(shaderProgram.shaderProgramID, reflectiveUniformName.c_str());

		// Set the uniforms (example with position and color)
		if (posLoc != -1) {
			glUniform3fv(posLoc, 1, glm::value_ptr(spheres.at(i).position + glm::vec3(0.0f, sin(changePower), 0)));  // Setting position
		}
		if (colLoc != -1) {
			glUniform3fv(colLoc, 1, glm::value_ptr(spheres.at(i).color));     // Setting color
		}
		if (radiusLoc != -1) {
			glUniform1f(radiusLoc, spheres.at(i).radius);                      // Setting radius
		}
		if (reflectiveLoc != -1) {
			glUniform1f(reflectiveLoc, spheres.at(i).reflective);              // Setting reflective
		}
	}

	for (int i = 0; i < ls.size(); ++i) {
		// Construct uniform names dynamically
		std::string posUniformName = "ls[" + std::to_string(i) + "].position";
		std::string colUniformName = "ls[" + std::to_string(i) + "].color";

		GLint posLoc = glGetUniformLocation(shaderProgram.shaderProgramID, posUniformName.c_str());
		GLint colLoc = glGetUniformLocation(shaderProgram.shaderProgramID, colUniformName.c_str());

		if (posLoc != -1) {
			glUniform3fv(posLoc, 1, glm::value_ptr(ls.at(i).position));
		}
		if (colLoc != -1) {
			glUniform3fv(colLoc, 1, glm::value_ptr(ls.at(i).color));
		}

	}


	for (int i = 0; i < planes.size(); ++i) {
		// Construct uniform names dynamically
		std::string posUniformName = "planes[" + std::to_string(i) + "].position";
		std::string d1UniformName = "planes[" + std::to_string(i) + "].dir1";
		std::string d2UniformName = "planes[" + std::to_string(i) + "].dir2";
		std::string d1MaxUniformName = "planes[" + std::to_string(i) + "].d1max";
		std::string d2MaxUniformName = "planes[" + std::to_string(i) + "].d2max";
		std::string colUniformName = "planes[" + std::to_string(i) + "].color";
		std::string reflectiveUniformName = "planes[" + std::to_string(i) + "].reflective";

		GLint posLoc = glGetUniformLocation(shaderProgram.shaderProgramID, posUniformName.c_str());
		GLint d1Loc = glGetUniformLocation(shaderProgram.shaderProgramID, d1UniformName.c_str());
		GLint d2Loc = glGetUniformLocation(shaderProgram.shaderProgramID, d2UniformName.c_str());
		GLint d1MaxLoc = glGetUniformLocation(shaderProgram.shaderProgramID, d1MaxUniformName.c_str());
		GLint d2MaxLoc = glGetUniformLocation(shaderProgram.shaderProgramID, d2MaxUniformName.c_str());
		GLint colLoc = glGetUniformLocation(shaderProgram.shaderProgramID, colUniformName.c_str());
		GLint reflectiveLoc = glGetUniformLocation(shaderProgram.shaderProgramID, reflectiveUniformName.c_str());

		if (posLoc != -1) {
			glUniform3fv(posLoc, 1, glm::value_ptr(planes.at(i).position));
		}
		if (d1Loc != -1) {
			glUniform3fv(d1Loc, 1, glm::value_ptr(planes.at(i).dir1));
		}
		if (d2Loc != -1) {
			glUniform3fv(d2Loc, 1, glm::value_ptr(planes.at(i).dir2));
		}
		if (d1MaxLoc != -1) {
			glUniform1f(d1MaxLoc, planes.at(i).d1max);
		}
		if (d2MaxLoc != -1) {
			glUniform1f(d2MaxLoc, planes.at(i).d2max);
		}
		if (colLoc != -1) {
			glUniform3fv(colLoc, 1, glm::value_ptr(planes.at(i).color));
		}
		if (reflectiveLoc != -1) {
			glUniform1f(reflectiveLoc, planes.at(i).reflective);
		}
	}

	for (int i = 0; i < fractals.size(); ++i) {
		// Construct uniform names dynamically
		std::string posUniformName = "fractals[" + std::to_string(i) + "].position";
		std::string sizeUniformName = "fractals[" + std::to_string(i) + "].size";
		std::string colAUniformName = "fractals[" + std::to_string(i) + "].colorA";
		std::string colBUniformName = "fractals[" + std::to_string(i) + "].colorB";
		std::string reflectiveUniformName = "fractals[" + std::to_string(i) + "].reflective";
		std::string juliaUniformName = "fractals[" + std::to_string(i) + "].juliaSet";
		std::string seedUniformName = "fractals[" + std::to_string(i) + "].seed";

		GLint posLoc = glGetUniformLocation(shaderProgram.shaderProgramID, posUniformName.c_str());
		GLint sizeLoc = glGetUniformLocation(shaderProgram.shaderProgramID, sizeUniformName.c_str());
		GLint colALoc = glGetUniformLocation(shaderProgram.shaderProgramID, colAUniformName.c_str());
		GLint colBLoc = glGetUniformLocation(shaderProgram.shaderProgramID, colBUniformName.c_str());
		GLint reflectiveLoc = glGetUniformLocation(shaderProgram.shaderProgramID, reflectiveUniformName.c_str());
		GLint juliaLoc = glGetUniformLocation(shaderProgram.shaderProgramID, juliaUniformName.c_str());
		GLint seedLoc = glGetUniformLocation(shaderProgram.shaderProgramID, seedUniformName.c_str());

		if (posLoc != -1) {
			glUniform3fv(posLoc, 1, glm::value_ptr(fractals.at(i).position));
		}
		if (colALoc != -1) {
			glUniform3fv(colALoc, 1, glm::value_ptr(fractals.at(i).colorA));
		}
		if (colBLoc != -1) {
			glUniform3fv(colBLoc, 1, glm::value_ptr(fractals.at(i).colorB));
		}
		if (sizeLoc != -1) {
			glUniform1f(sizeLoc, fractals.at(i).size);
		}
		if (reflectiveLoc != -1) {
			glUniform1f(reflectiveLoc, fractals.at(i).reflective);
		}
		if (juliaLoc != -1) {
			glUniform1i(juliaLoc, fractals.at(i).juliaSet);
		}
		if (seedLoc != -1) {
			glUniform3fv(seedLoc, 1, glm::value_ptr(fractals.at(i).seed));
		}
	}
}

/**
* @breif a function for sending all other information to uniforms in the fragment shader. 
* 
* Basicly done the same way as it was done in the assignments in the course. 
*/
void sendValuesToShader()
{

	GLint camPosLoc = glGetUniformLocation(shaderProgram.shaderProgramID, "camPos");
	GLint camDirLoc = glGetUniformLocation(shaderProgram.shaderProgramID, "camDir");
	GLint cpLoc = glGetUniformLocation(shaderProgram.shaderProgramID, "changePower");
	GLint arLoc = glGetUniformLocation(shaderProgram.shaderProgramID, "aspectRatio");
	GLint rbLoc = glGetUniformLocation(shaderProgram.shaderProgramID, "reflectionBounces");

	GLint numSpheresLoc = glGetUniformLocation(shaderProgram.shaderProgramID, "NUM_SPHERES");
	GLint numPlanesLoc = glGetUniformLocation(shaderProgram.shaderProgramID, "NUM_PLANES");
	GLint numLightsLoc = glGetUniformLocation(shaderProgram.shaderProgramID, "NUM_LIGHTSOURCES");
	GLint numFractalLoc = glGetUniformLocation(shaderProgram.shaderProgramID, "NUM_FRACTALS");

	// Send uniforms to the shader
	glUniform3fv(camPosLoc, 1, glm::value_ptr(camPos));
	glUniform3fv(camDirLoc, 1, glm::value_ptr(camDir));
	glUniform1f(cpLoc, changePower);
	glUniform1f(arLoc, aspectRatio); 
	glUniform1i(rbLoc, reflectionBounces);

	glUniform1i(numSpheresLoc, spheres.size()); 
	glUniform1i(numPlanesLoc, planes.size());
	glUniform1i(numLightsLoc, ls.size());
	glUniform1i(numFractalLoc, fractals.size());
}

/**
* @breif Is called every frame to update the existing 
*/
void updateValues(GLFWwindow* window)
{
	// Send information to Shader. 
	shaderProgram.Activate();
	sendValuesToShader();
	sendObjectsToShader();
	if (presentSlide != prevPs)
	{
		ls.clear(); 
		fractals.clear();
		planes.clear();
		spheres.clear();

		addObjects();

		prevPs = presentSlide;
		changePower = 0.0f;
	}

	// Update camera. 
	if (focusOnCenter)
	{
		camPos = center - camDir * radius;
	}

	

	handleKeyboardInput(window, camDir, camPos, changePower, changePowerAcc, presentSlide, radius, focusOnCenter, center);
	changePower += changePowerAcc;
}

/**
* @breif Is called every frame to call the shaderProgram to render the frame. 
*/
void renderFrame(GLFWwindow* window)
{
	// Activate the shaders. 
	shaderProgram.Activate();

	// Dispatch shaders. 
	VAO1.Bind();
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

	// Swap the back and front buffers.
	glfwSwapBuffers(window);

	// Make sure that the program respondes to input.
	glfwPollEvents();
}

void cleanup()
{
	VAO1.Delete();
	VBO1.Delete();
	shaderProgram.Delete();
}


/* 
	Everything comes down to this function where it is as simple as possible to add different objects of chosen 
	position, size, colour etc. Can also set an attribute of how much they should be reflective. 
*/
void addObjects()
{
	// Lights duh. Color doesn't do much. 
	addLight(glm::vec3(0.0f, 4.0f, -3.0f), glm::vec3(1.0f));
	addLight(glm::vec3(-3.0f, 0.0f, -1.0f), glm::vec3(1.0f));
	//addLight(glm::vec3(0.0f, 30.0f, 7.0f), glm::vec3(1.0f));
	reflectionBounces = 0;

	switch (presentSlide)
	{
		case 0:
			break;
		case 1: 
			// Sphere
			center = glm::vec3(2.0f, 0.0f, 5.0f); 
			addSphere(center, glm::vec3(0.8f, 0.4f, 0.2f), 1.0f, 1.0f);
			break; 
		case 2:
			// Box
			center = glm::vec3(0.0f, 0.0f, 5.0f); 
			addSphere(glm::vec3(2.0f, 0.0f, 5.0f) , glm::vec3(0.8f, 0.4f, 0.2f), 1.0f, 1.0f);
			addSphere(glm::vec3(-2.0f, 0.0f, 5.0f), glm::vec3(0.4f, 0.4f, 0.8f), 1.0f, 1.0f);
			addBox(glm::vec3(-5.0f, -4.0f, 1.0f), glm::vec3(0.2f, 0.2f, 0.2f), 10.0f, 0.8f, false);
			break; 
		case 3: 
			// Reflections
			center = glm::vec3(0.0f, 0.0f, 5.0f);
			addSphere(glm::vec3(2.0f, 0.0f, 5.0f), glm::vec3(0.8f, 0.4f, 0.2f), 1.0f, 1.0f);
			addSphere(glm::vec3(-2.0f, 0.0f, 5.0f), glm::vec3(0.4f, 0.4f, 0.8f), 1.0f, 1.0f);
			addBox(glm::vec3(-5.0f, -4.0f, -0.1f), glm::vec3(0.2f, 0.2f, 0.2f), 10.0f, 0.8f, true);
			reflectionBounces = 3;
			break;
		case 4: 
			// Mandelbulb
			center = glm::vec3(0.0f, -1.0f, 8.0f); 
			addFractal(glm::vec3(0.0f, -1.0f, 8.0f), 2.0f, glm::vec3(0.4f, 0.3, 0.2f), glm::vec3(0.4f, 0.2f, 1.0f), 0.0f, false, glm::vec3(0.5, 0.2, 0.4));
			break; 
		case 5:
			// Julia bulb
			center = glm::vec3(0.0f, -1.0f, 8.0f); 
			addFractal(center, 2.0f, glm::vec3(0.4f, 0.3, 0.2f), glm::vec3(0.4f, 0.2f, 1.0f), 0.0f, true, glm::vec3(0.5, 0.2, 0.4));
			break;
	}
}
#ifndef CAMERA_CLASS_H
#define CAMERA_CLASS_H

#pragma once

#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include "Vectors.hpp"
#include <chrono>

static std::chrono::steady_clock::time_point _previousTimePoint = std::chrono::steady_clock::now();

// Calculates the elapsed time since the previous time this function was called.
float getTimeDeltaSeconds() {
	// Determine the current time
	std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();

	// Calculate the number of nanoseconds that elapsed since the previous call to this function
	long long timeDelta = std::chrono::duration_cast<std::chrono::nanoseconds>(currentTime - _previousTimePoint).count();
	// Convert the time delta in nanoseconds to seconds
	float timeDeltaSeconds = (float)timeDelta / 1000000000.0;

	if (timeDeltaSeconds > 0.01f)
		timeDeltaSeconds = 0.01f; 

	// Store the previously measured current time
	_previousTimePoint = currentTime;

	// Return the calculated time delta in seconds
	return timeDeltaSeconds; 
}

/*
	This file uses the Vectors class in order to nicely get the vector direction for Left, Right etc. 
	It is a very simple solution to an interesting problem revolving how to best make use of a camera. 
	I would like to try to implement quaternions, but felt it wasn't the purpose of this project. 

	The inputs used here is that WASD is used for rotating the camera and the mouse is used to go 
	forward and back in the direction that the camera is looking. 

	Q and E are special inputs to make some animations with the mandelbulbs and circles. R stops the 
	animation. 

	ESC closes the window. 

	Lastly, yes it would be nicer to use deltatime. But then it just made everything jump and stutter 
	when the frames dropped, which isn't so nice. 
*/

float camereRotateSpeed = 0.25f;
float cameraSpeed = 0.3f; 

void handleKeyboardInput(GLFWwindow* window, glm::vec3& camDir, glm::vec3& camPos, float& changePower, float& changePowerAcc, int& slide, float& radius, bool& focus, glm::vec3 center)
{	
	/* ----- Keyboard and mouse inputs to control the camera ------- */
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
	{
		camDir += Vectors::Left(camDir) * camereRotateSpeed * getTimeDeltaSeconds();
	}

	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
	{
		camDir += Vectors::Right(camDir) * camereRotateSpeed * getTimeDeltaSeconds();
	}

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
	{
		camDir += Vectors::Up(camDir) * camereRotateSpeed * getTimeDeltaSeconds();
	}

	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
	{
		camDir += Vectors::Down(camDir) * camereRotateSpeed * getTimeDeltaSeconds();
	}

	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
	{
		if (focus)
		{
			radius -= 1.0f * getTimeDeltaSeconds(); 
		}
		else
		{
			camPos += Vectors::normalize(camDir) * cameraSpeed * getTimeDeltaSeconds();
		}
		
	}

	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
	{
		if (focus)
		{
			radius += 1.0f * getTimeDeltaSeconds();
		}
		else
		{
			camPos += Vectors::normalize(camDir) * -cameraSpeed * getTimeDeltaSeconds();
		}
	}
	/* ------------------------------------------------------------ */

	/* --- Some inputs to control the various objects ------*/
	if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
	{
		changePowerAcc += 0.02 * getTimeDeltaSeconds();
	}

	if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
	{
		changePowerAcc -= 0.02f * getTimeDeltaSeconds();
	}

	if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
	{
		changePowerAcc = 0.0f; 
	}
	/* -----------------------------------------------------*/


	// Just to make it a bit faster to close the program everytime. 
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, true);
	}

	if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
	{
		slide = 1; 
	}
	if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
	{
		slide = 2;
	}
	if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
	{
		slide = 3;
	}
	if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS)
	{
		slide = 4;
	}
	if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS)
	{
		slide = 5;
	}
	if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
	{
		camPos = glm::vec3(0.0f, 0.0f, 0.0f);
		camDir = glm::vec3(0.0f, 0.0f, 1.0f);
		changePower = 0;
	}

	if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS)
	{
		if (focus)
		{
			focus = false;
		}
		else
		{
			focus = true;
			camDir = glm::normalize(center - camPos); 
		}
			
	}

		
	
}

#endif


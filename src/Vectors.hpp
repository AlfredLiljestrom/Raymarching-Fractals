#ifndef VECTORS_HPP
#define VECTORS_HPP

#include<glm/glm.hpp>

#pragma once

/** 
* @breif A class to get the different directions of a camera depending on where it is facing. 
* Not a necessary class, but one that makes it a bit more understandable and nicer to use. 
* Every method is public and static and no Vectors object must therefore be initialized. 
*/
class Vectors {
    public:
        static glm::vec3 Right(glm::vec3 camDir) { return normalize(glm::cross(camDir, glm::vec3(0.0f, 1.0f, 0.0f))); }
        static glm::vec3 Left(glm::vec3 camDir)  { return normalize(glm::cross(camDir, glm::vec3(0.0f, -1.0f, 0.0f))); }
        static glm::vec3 Up(glm::vec3 camDir)    { return normalize(glm::cross(glm::cross(camDir, glm::vec3(0.0f, 1.0f, 0.0f)), camDir)); }
        static glm::vec3 Down(glm::vec3 camDir)  { return normalize(glm::cross(glm::cross(camDir, glm::vec3(0.0f, -1.0f, 0.0f)), camDir)); }

        static glm::vec3 normalize(glm::vec3 vector) { return glm::normalize(vector); }
};

#endif
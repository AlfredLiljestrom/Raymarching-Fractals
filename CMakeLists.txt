# Set the minimum required version of CMake
cmake_minimum_required(VERSION 3.10)

# Set the project name
project(RaymarchingFractals)

# Specify the C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(OpenGL REQUIRED)

option (GLFW_INSTALL OFF)
option (GLFW_BUILD_DOCS OFF)
option (GLFW_BUILD_EXAMPLES OFF)
option (GLFW_BUILD_TESTS OFF)
add_subdirectory (lib/glfw)


# Include directories for your project
include_directories(
    ${PROJECT_SOURCE_DIR}               
    ${PROJECT_SOURCE_DIR}/lib/GLFW/include/
    ${PROJECT_SOURCE_DIR}/lib/glad/include/
    ${PROJECT_SOURCE_DIR}/lib/glm/  
)

# Add the files that will be included in the solution. 
file(GLOB SOURCES
    ${PROJECT_SOURCE_DIR}/src/*.cpp        
    ${PROJECT_SOURCE_DIR}/lib/glad/src/glad.c           
)
file(GLOB SHADERS
    ${PROJECT_SOURCE_DIR}/shaders/*.frag
    ${PROJECT_SOURCE_DIR}/shaders/*.vert
)
file(GLOB HEADERS
    ${PROJECT_SOURCE_DIR}/src/*.hpp
    ${PROJECT_SOURCE_DIR}/src/*.h
)
file(GLOB CONFIGS
    ${PROJECT_SOURCE_DIR}/CMakeLists.txt

)

# Devide up into folders. 
source_group ("headers" FILES ${HEADERS})
source_group ("shaders" FILES ${SHADERS})
source_group ("sources" FILES ${SOURCES})

# Add the executable target
add_executable(RaymarchingFractals ${SOURCES} ${HEADERS} ${SHADERS} ${CONFIGS})

# Link libraries
target_link_libraries(RaymarchingFractals glfw  ${GLFW_LIBRARIES} ${GLAD_LIBRARIES})

# Include directories for linking libraries
target_include_directories(RaymarchingFractals PRIVATE
    ${PROJECT_SOURCE_DIR}/src 
    ${PROJECT_SOURCE_DIR}/lib
    ${PROJECT_SOURCE_DIR}/lib/glm  
)

# Set the working directory for the executable (output directory)
set_target_properties(RaymarchingFractals PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)


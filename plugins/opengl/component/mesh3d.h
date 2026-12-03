#ifndef _MESH3D_H
#define _MESH3D_H

#define GLM_ENABLE_EXPERIMENTAL

#include "ecs.h"
#include "resources/opengl_window.h"
#include <iostream>
#include "SDL2/SDL.h"
#include "glad/glad.h"

#include "glm/glm.hpp"
#include "glm/gtx/rotate_vector.hpp"
#include "component/transform.h"

/// @brief contains an object mesh
struct Mesh3D {
    // array of vertices of the mesh
    const char* source = 0;

    GLuint vao = 0;
    GLuint vbo = 0;
    bool onGpu = false;

    GLint mode =  GL_TRIANGLES;
    GLint first = 0;
    GLsizei size = 0;

    std::vector<GLfloat> vertexData;
    GLuint vertexDataSize;

    static glm::mat4x4 get_model_matrix(Transform *transform) {
        glm::mat4x4 modelMatrix = glm::translate(glm::mat4(1.0f), transform->position);
        modelMatrix = glm::rotate(modelMatrix,glm::radians(transform->rotation.x),glm::vec3(1.0f,0.0f,0.0f));
        modelMatrix = glm::rotate(modelMatrix,glm::radians(transform->rotation.y),glm::vec3(0.0f,1.0f,0.0f));
        modelMatrix = glm::rotate(modelMatrix,glm::radians(transform->rotation.z),glm::vec3(0.0f,0.0f,1.0f));
        modelMatrix = glm::scale(modelMatrix,transform->scale);
        return modelMatrix;
    }
};

#endif
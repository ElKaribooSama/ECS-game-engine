#ifndef _MESH_RENDERER_H
#define _MESH_RENDERER_H

#define GLM_ENABLE_EXPERIMENTAL

#include "ecs.h"
#include "resources/opengl_window.h"
#include <iostream>
#include "SDL2/SDL.h"
#include "glad/glad.h"

#include "glm/glm.hpp"
#include "glm/gtx/rotate_vector.hpp"
#include "component/transform.h"
#include "component/mesh3d.h"

/// @brief contains an object mesh
struct MeshRenderer {
    // array of vertices of the mesh
    Mesh3D *mesh3d;

    glm::mat4x4 modelMatrix;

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
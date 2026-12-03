#include "systems/simple_rendering.h"

void simple_rendering::run() {
    if (entities.size() == 0) return;

    shaderPrograms->select_program("Simple Shader");

    shaderPrograms->set_matrix4x4("u_ViewMatrix",&camera->viewMatrix);
    shaderPrograms->set_matrix4x4("u_Perspective",&camera->projectionMatrix);
        
    for (auto const entity : entities) {
        MeshRenderer *meshRenderer = ecs_get_component<MeshRenderer>(entity);
        Material *material = ecs_get_component<Material>(entity);
        
        // set mesh modelmatrix
        shaderPrograms->set_matrix4x4("u_ModelMatrix",&meshRenderer->modelMatrix);

        // bind vao
        glBindVertexArray(meshRenderer->mesh3d->vao);

        // bind texture
        for (int index=0; index<material->textures.size(); index++) {
            glActiveTexture(GL_TEXTURE0 + index);
            glBindTexture(GL_TEXTURE_2D, material->textures[index]->storageID);
        }

        // bind mesh
        glBindVertexArray(meshRenderer->mesh3d->vao);
        glBindBuffer(GL_ARRAY_BUFFER,meshRenderer->mesh3d->vbo);
        glDrawArrays(meshRenderer->mesh3d->mode, meshRenderer->mesh3d->first, meshRenderer->mesh3d->size);
    }
    
}
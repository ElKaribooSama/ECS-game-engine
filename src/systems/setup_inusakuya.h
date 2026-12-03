#ifndef _SETUP_INUSAKUYA_H
#define _SETUP_INUSAKUYA_H

#include "ecs.h"
#include "component/mesh3d.h"
#include "component/meshrenderer.h"
#include "component/material.h"
#include "component/transform.h"
#include "component/simplerendering.h"
#include "component/batchedrendering.h"

#include "resources/asset_server.h"

struct setup_inusakuya : System {
    ASSETSERVER *assetServer = ecs_get_resource<ASSETSERVER>();

    void run() override {
        
        int fumosquareside = 15;

        for (int xOffset = -fumosquareside/2;xOffset <= fumosquareside/2;++xOffset) {
            for (int zOffset = -fumosquareside/2;zOffset <= fumosquareside/2;++zOffset) {

                setup_inusakuya::add_sakuya_batched(glm::vec3(30.0f*xOffset,0.0f,30.0f*zOffset),glm::vec3(rand(),rand(),rand()));
            }
        }

        // temporary forced batching to remove when new asset server is made
        ecs_run_systems<BATCH_MESHES>();
    }

    EntityID add_sakuya(glm::vec3 position,glm::vec3 rotation) {
        EntityID inusakuya = ecs_add_entity();
        Material *inusakuya_material = ecs_add_component<Material>(inusakuya);
        Transform *inusakuya_transform = ecs_add_component<Transform>(inusakuya);
        MeshRenderer *inusakuya_meshRenderer = ecs_add_component<MeshRenderer>(inusakuya);

        inusakuya_transform->position = position;
        inusakuya_transform->rotation = rotation;
        inusakuya_meshRenderer->modelMatrix = MeshRenderer::get_model_matrix(inusakuya_transform);

        inusakuya_meshRenderer->mesh3d = assetServer->load_mesh("assets/models/sakuya/InuSakuyaS.obj");
        inusakuya_material->textures.push_back(assetServer->load_texture_to_cpu("./assets/models/sakuya/textures/color.png"));
        inusakuya_material->textures.push_back(assetServer->load_texture_to_cpu("./assets/models/sakuya/textures/normal.png"));

        assetServer->load_texture_to_gpu("./assets/models/sakuya/textures/normal.png");
        assetServer->load_texture_to_gpu("./assets/models/sakuya/textures/color.png");

        return inusakuya;
    }

    void add_sakuya_batched(glm::vec3 position,glm::vec3 rotation) {
        EntityID inusakuya = add_sakuya(position,rotation);
        ecs_add_component<BatchedRenderingType>(inusakuya);
        ecs_entity_update_signature(inusakuya);
    }

    void add_sakuya_simple(glm::vec3 position,glm::vec3 rotation) {
        EntityID inusakuya = add_sakuya(position,rotation);
        ecs_add_component<SimpleRenderingType>(inusakuya);

        ecs_entity_update_signature(inusakuya);
        
        MeshRenderer *inusakuya_meshRenderer = ecs_get_component<MeshRenderer>(inusakuya);
        
        glGenVertexArrays( 1, &inusakuya_meshRenderer->mesh3d->vao );
        glGenBuffers( 1, &inusakuya_meshRenderer->mesh3d->vbo );

        // bind buffers
        glBindVertexArray( inusakuya_meshRenderer->mesh3d->vao );
        glBindBuffer( GL_ARRAY_BUFFER, inusakuya_meshRenderer->mesh3d->vbo );

        glBufferData( GL_ARRAY_BUFFER, inusakuya_meshRenderer->mesh3d->vertexDataSize * sizeof(GLfloat), inusakuya_meshRenderer->mesh3d->vertexData.data(), GL_STATIC_DRAW );

        // vertex positions
        glEnableVertexAttribArray( 0 );
        glVertexAttribPointer( 0, 3, GL_FLOAT, false, sizeof(GL_FLOAT) * 8, (void*)0 );

        // vertex uvs
        glEnableVertexAttribArray(1);
        glVertexAttribPointer( 1, 2, GL_FLOAT, false, sizeof(GL_FLOAT) * 8 , (void*)(sizeof(GLfloat) * 3));

        // vertex normals
        glEnableVertexAttribArray(2);
        glVertexAttribPointer( 2, 3, GL_FLOAT, false, sizeof(GL_FLOAT) * 8 , (void*)(sizeof(GLfloat) * 5));

        inusakuya_meshRenderer->mesh3d->size = inusakuya_meshRenderer->mesh3d->vertexDataSize/8;
        glBindVertexArray(0);

        inusakuya_meshRenderer->mesh3d->onGpu = true;
    }
};

#endif
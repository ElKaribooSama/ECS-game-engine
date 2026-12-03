#include "batch_objects.h"
#include <glm/gtx/string_cast.hpp>

struct MeshShare {
    GLuint count = 0;
    const char* modelPath;
    std::vector<EntityID> entities;
    std::vector<glm::mat4x4> modelMatrices;
    Mesh3D* mesh3d;
};

void batch_objects::run() {
    
    size_t totalEntityBatched = 0;
    for (auto const batch : renderBatches->batches) {
        totalEntityBatched += batch.entityCount;
    }

    if (totalEntityBatched == entities.size()) return;
    // all existing entities have already been batched
    
    std::array<std::vector<EntityID>,MAX_RENDER_BATCHES> entityBatches = std::array<std::vector<EntityID>,MAX_RENDER_BATCHES>();
    
    for (auto const entity : entities) {
        BatchedRenderingType *batchRenderingType = ecs_get_component<BatchedRenderingType>(entity);
        entityBatches[batchRenderingType->batchid].push_back(entity);
    }
    
    for (int batchId = 0;batchId < entityBatches.size();batchId++) {
        // continue if the current batch does not have new entities to add
        if (renderBatches->batches[batchId].entityCount == entityBatches[batchId].size()) continue;

        renderBatches->batches[batchId].entityCount = entityBatches[batchId].size();
        
        // delete the current buffers
        glDeleteBuffers(1,&renderBatches->batches[batchId].vertexDataBuffer);
        glDeleteBuffers(1,&renderBatches->batches[batchId].modelMatrixBuffer);
        glDeleteBuffers(1,&renderBatches->batches[batchId].drawCommandsSSBO);
        glDeleteVertexArrays(1,&renderBatches->batches[batchId].vao);
        
        // recreate the buffers
        glGenVertexArrays(1, &renderBatches->batches[batchId].vao);
        glBindVertexArray(renderBatches->batches[batchId].vao);
        
        glGenBuffers(1,&renderBatches->batches[batchId].vertexDataBuffer);
        glGenBuffers(1,&renderBatches->batches[batchId].modelMatrixBuffer);
        glGenBuffers(1,&renderBatches->batches[batchId].drawCommandsSSBO);
        
        size_t batchDataSize = 0;
        std::vector<GLfloat> vertexDataBuffer{};
        std::vector<glm::mat4x4> modelMatrixBuffer{};
        std::unordered_map<const char*,MeshShare> meshShareMap = std::unordered_map<const char*,MeshShare>();
        
        // find how many different models need to be batched together
        for (auto const entity : entityBatches[batchId]) {
            MeshRenderer *meshRenderer = ecs_get_component<MeshRenderer>(entity);
            
            // if model hasnt been added yet add its size to the shared buffer size
            if (meshShareMap.find(meshRenderer->mesh3d->source) == meshShareMap.end()) {
                batchDataSize += meshRenderer->mesh3d->vertexDataSize;
            }

            meshShareMap[meshRenderer->mesh3d->source].count++;
            meshShareMap[meshRenderer->mesh3d->source].entities.push_back(entity);
            meshShareMap[meshRenderer->mesh3d->source].modelPath = meshRenderer->mesh3d->source;
            meshShareMap[meshRenderer->mesh3d->source].modelMatrices.push_back(meshRenderer->modelMatrix);
            meshShareMap[meshRenderer->mesh3d->source].mesh3d = meshRenderer->mesh3d;
        }
        
        // reserve space for the model vertexes
        vertexDataBuffer.reserve(batchDataSize);
        modelMatrixBuffer.reserve(batchDataSize);
        
        // TODO: mix this part with the one above to not get the meshrenderer multiple times
        // alternatively get all the meshrenderers pointers first then work on them
        GLuint batchDataOffset = 0;
        GLuint batchTriangleOffset = 0;

        for (const auto& [_ , meshShare] : meshShareMap) {
            vertexDataBuffer.insert(
                std::next(vertexDataBuffer.begin(),batchDataOffset),
                meshShare.mesh3d->vertexData.begin(),
                meshShare.mesh3d->vertexData.end()
            );

            modelMatrixBuffer.insert(
                modelMatrixBuffer.end(),
                meshShare.modelMatrices.begin(),
                meshShare.modelMatrices.end()
            );

            DrawArraysIndirectCommand drawcommand = DrawArraysIndirectCommand {
                (GLuint)meshShare.mesh3d->size,
                meshShare.count,
                batchTriangleOffset,
                0
            };

            batchDataOffset += meshShare.mesh3d->vertexDataSize;
            batchTriangleOffset += meshShare.mesh3d->size;

            renderBatches->batches[batchId].drawCommands.push_back(drawcommand);
        }

        // debug printing
        // 
        // for (auto const cmd : renderBatches->batches[batchId].drawCommands) {
        //     std::cout << "\ndrawcommand : {\n  count:" << cmd.count
        //               << "\n  instanceCount:" << cmd.instanceCount
        //               << "\n  firstVertex:" << cmd.firstVertex
        //               << "\n  baseIndex:" << cmd.baseInstance << "\n}\n";
        // }
        // 
        // for (auto const mat : modelMatrixBuffer) {
        //     std::cout << "\nmodelmatrix = " << glm::to_string(mat) << "\n";
        // }
        
        glBindBuffer(GL_ARRAY_BUFFER, renderBatches->batches[batchId].vertexDataBuffer);
        glBufferData(GL_ARRAY_BUFFER, vertexDataBuffer.size() * sizeof(GLfloat), vertexDataBuffer.data(), GL_STATIC_DRAW );
        
        // vertex positions
        glEnableVertexAttribArray( 0 );
        glVertexAttribPointer( 0, 3, GL_FLOAT, false, sizeof(GL_FLOAT) * 8, (void*)0 );
        
        // vertex uvs
        glEnableVertexAttribArray(1);
        glVertexAttribPointer( 1, 2, GL_FLOAT, false, sizeof(GL_FLOAT) * 8 , (void*)(sizeof(GLfloat) * 3));
        
        // vertex normals
        glEnableVertexAttribArray(2);
        glVertexAttribPointer( 2, 3, GL_FLOAT, false, sizeof(GL_FLOAT) * 8 , (void*)(sizeof(GLfloat) * 5));
        
        renderBatches->batches[batchId].size = vertexDataBuffer.size();
        renderBatches->batches[batchId].vertexCount = renderBatches->batches[batchId].size/8;
        
        // fill and set model matrix
        glBindBuffer(GL_ARRAY_BUFFER, renderBatches->batches[batchId].modelMatrixBuffer);
        glBufferData(GL_ARRAY_BUFFER, modelMatrixBuffer.size() * sizeof(glm::mat4x4), modelMatrixBuffer.data(), GL_STATIC_DRAW);
        
        // add model matrixes to the shader input to forego using an ssbo
        glEnableVertexAttribArray(3);
        glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)0);
        glEnableVertexAttribArray(4);
        glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(sizeof(glm::vec4)));
        glEnableVertexAttribArray(5);
        glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(2 * sizeof(glm::vec4)));
        glEnableVertexAttribArray(6);
        glVertexAttribPointer(6, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(3 * sizeof(glm::vec4)));
        
        glVertexAttribDivisor(3, 1);
        glVertexAttribDivisor(4, 1);
        glVertexAttribDivisor(5, 1);
        glVertexAttribDivisor(6, 1);
        
        glBindBuffer(GL_DRAW_INDIRECT_BUFFER,renderBatches->batches[batchId].drawCommandsSSBO);
        glBufferData(
            GL_DRAW_INDIRECT_BUFFER,
            sizeof(DrawArraysIndirectCommand) * renderBatches->batches[batchId].drawCommands.size(),
            (const void *)renderBatches->batches[batchId].drawCommands.data(),
            GL_DYNAMIC_DRAW
        );

        
        // debug printing
        // std::cout << "BATCHED: " << entities.size() << " entities\n";
        // std::cout << "BATCHING INFO: \nBatch Id:" << batchId 
        //           << " // Entity count:" << entities.size() 
        //           << " // Vertexdatabuffer size:" << vertexDataBuffer.size()
        //           << " // Batchdata offset:" << batchDataOffset << "\n";
    }
}
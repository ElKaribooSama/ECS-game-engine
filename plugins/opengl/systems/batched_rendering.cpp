#include "systems/batched_rendering.h"

void batched_rendering::run() {
    
    for (int batchId = 0;batchId < renderBatches->batches.size(); batchId++) {
        if (renderBatches->batches[batchId].entityCount == 0) continue;
        
        shaderPrograms->select_program(renderBatches->shaderPrograms[batchId]);
        // TODO: only set camera matrixes when needed (if shader was changed)
        shaderPrograms->set_matrix4x4("u_ViewMatrix",&camera->viewMatrix);
        shaderPrograms->set_matrix4x4("u_Perspective",&camera->projectionMatrix);
        
        glBindVertexArray(renderBatches->batches[batchId].vao);

        glBindBuffer(GL_ARRAY_BUFFER , renderBatches->batches[batchId].modelMatrixBuffer);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER ,renderBatches->batches[batchId].vertexDataBuffer);
        glBindBuffer(GL_DRAW_INDIRECT_BUFFER,renderBatches->batches[batchId].drawCommandsSSBO);
        
        glMultiDrawArraysIndirect(
            GL_TRIANGLES,
            (const void *)0,
            renderBatches->batches[batchId].drawCommands.size(),
            0
        );
    }
}
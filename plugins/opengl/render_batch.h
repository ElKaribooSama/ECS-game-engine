#ifndef _RENDER_BATCH_H
#define _RENDER_BATCH_H

#include <vector>
#include <set>
#include "glad/glad.h"
#include "resources/draw_array_indirect_command.h"

struct GPU_renderbatch {
    size_t entityCount;

    GLuint vao;

    // combined buffer (mesh data)
    GLuint vertexDataBuffer;
    GLsizei vertexCount;
    // size of the vertexdatabuffer
    GLsizei size;

    /// @brief draw command ssbo
    GLuint drawCommandsSSBO;
    std::vector<DrawArraysIndirectCommand> drawCommands;
    
    // buffer with all model matrixes in order of drawcommands
    GLuint modelMatrixBuffer;
};

#endif
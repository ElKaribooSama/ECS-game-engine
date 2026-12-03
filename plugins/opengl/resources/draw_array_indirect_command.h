#ifndef _DRAW_ARRAY_INDIRECT_COMMAND_H
#define _DRAW_ARRAY_INDIRECT_COMMAND_H

#include "glad/glad.h"

struct DrawArraysIndirectCommand {
    /// @brief number of vertices to draw
    GLuint count;
    /// @brief number of times to draw the vertices
    GLuint instanceCount;
    /// @brief position of first vertex
    GLuint firstVertex;
    /// @brief ???
    GLuint baseInstance = 0;
} ;

#endif
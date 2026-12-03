#ifndef _RENDER_BATCHES_H
#define _RENDER_BATCHES_H

#include <vector>
#include "render_batch.h"
#include "draw_array_indirect_command.h"

#define MAX_RENDER_BATCHES 256

struct RENDERBATCHES {
    std::vector<GPU_renderbatch> batches;
    
    // the id of the shader programs to use with the given batch id
    std::vector<const char*> shaderPrograms;
};

#endif
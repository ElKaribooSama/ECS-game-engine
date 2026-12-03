#ifndef _BATCH_OBJECTS_H
#define _BATCH_OBJECTS_H

#include <unordered_map>
#include <iostream>

#include "ecs.h"
#include "SDL2/SDL.h"
#include "glad/glad.h"

#include "resources/render_batches.h"
#include "component/batchedrendering.h"
#include "component/meshrenderer.h"


struct batch_objects : System {
    RENDERBATCHES *renderBatches = ecs_get_resource<RENDERBATCHES>();

    void run() override;
};

#endif
#ifndef _BATCHED_DRAW_H
#define _BATCHED_DRAW_H

#include <iostream>

#include "glad/glad.h"
#include "SDL2/SDL.h"
#include "ecs.h"

#include "resources/shader_programs.h"
#include "resources/opengl_window.h"
#include "resources/camera.h"
#include "resources/render_batches.h"
#include "component/mesh3d.h"
#include "component/material.h"


struct batched_rendering : System {
    OPENGLWINDOW *openglWindow = ecs_get_resource<OPENGLWINDOW>();
    SHADERPROGRAMS *shaderPrograms = ecs_get_resource<SHADERPROGRAMS>();
    RENDERBATCHES *renderBatches = ecs_get_resource<RENDERBATCHES>();
    CAMERA *camera = ecs_get_resource<CAMERA>();
    
    void run() override;
};

#endif
#ifndef _DRAW_MESH_H
#define _DRAW_MESH_H

#define GLM_ENABLE_EXPERIMENTAL

#include <iostream>

#include "glad/glad.h"
#include "SDL2/SDL.h"
#include "ecs.h"
#include "glm/vec3.hpp"
#include "glm/gtx/rotate_vector.hpp"

#include "resources/shader_programs.h"
#include "resources/opengl_window.h"
#include "resources/camera.h"
#include "component/meshrenderer.h"
#include "component/material.h"


struct simple_rendering : System {
    OPENGLWINDOW *openglWindow = ecs_get_resource<OPENGLWINDOW>();
    SHADERPROGRAMS *shaderPrograms = ecs_get_resource<SHADERPROGRAMS>();
    CAMERA *camera = ecs_get_resource<CAMERA>();
    
    void run() override;
};

#endif
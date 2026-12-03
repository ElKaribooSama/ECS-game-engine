#ifndef _DRAW_EMPTY_H
#define _DRAW_EMPTY_H

#include "ecs.h"
#include "resources/opengl_window.h"
#include <iostream>
#include "SDL2/SDL.h"
#include "glad/glad.h"

struct draw_empty : System {
    OPENGLWINDOW *openglWindow = ecs_get_resource<OPENGLWINDOW>();
    
    void run() override {
        glClearColor(openglWindow->voidColor.r,openglWindow->voidColor.g,openglWindow->voidColor.b,0.0f);
        glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    };
};

#endif
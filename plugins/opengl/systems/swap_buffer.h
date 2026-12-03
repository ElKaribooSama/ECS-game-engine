#ifndef _SWAP_BUFFER_H
#define _SWAP_BUFFER_H

#include "glad/glad.h"
#include "SDL2/SDL.h"
#include "ecs.h"

#include "resources/opengl_window.h"

struct swap_buffer : System {
    OPENGLWINDOW *openglWindow = ecs_get_resource<OPENGLWINDOW>();

    void run() override {
        SDL_GL_SwapWindow(openglWindow->_gAppWindow);
    };
};

#endif
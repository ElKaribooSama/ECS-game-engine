#ifndef _OPENGL_WINDOW_H
#define _OPENGL_WINDOW_H

#include "SDL2/SDL.h"
#include "component/color.h"

struct OPENGLWINDOW {
    SDL_Window *_gAppWindow = nullptr;
    SDL_GLContext _openGLContext = nullptr;

    double aspect_ratio = 1.0;
    int screenWidth = 800;
    int screenHeight = 800;

    bool shouldExit = false;
    Color voidColor = Color{0.52f,0.80f,0.79f};
};

#endif
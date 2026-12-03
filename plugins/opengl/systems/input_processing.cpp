#include "systems/input_processing.h"

void input_processing::run() {
    SDL_Event windowEvent;

    userInput->keyboardState = SDL_GetKeyboardState(NULL);

    while (SDL_PollEvent(&windowEvent)) {
        if (SDL_MOUSEMOTION == windowEvent.type) {
            userInput->mouseX += windowEvent.motion.xrel;
            userInput->mouseY -= windowEvent.motion.yrel;
        }
        
        if (SDL_QUIT == windowEvent.type) {
            ecs_get_resource<OPENGLWINDOW>()->shouldExit = true;
        }

        if (SDL_WINDOWEVENT_RESIZED == windowEvent.type) {
            OPENGLWINDOW *openglWindow = ecs_get_resource<OPENGLWINDOW>();
            SDL_MaximizeWindow(openglWindow->_gAppWindow);
            SDL_GetWindowSize(openglWindow->_gAppWindow,&openglWindow->screenWidth,&openglWindow->screenHeight);
            glViewport(0,0,openglWindow->screenWidth,openglWindow->screenHeight);
        }
    }
}
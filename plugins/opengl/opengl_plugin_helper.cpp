#include "opengl_plugin_helper.h"

void OpenglPluginHelper::get_glinfo() {
    std::cout << "Vendor : " << glGetString(GL_VENDOR) << "\n";
    std::cout << "Renderer : " << glGetString(GL_RENDERER) << "\n";
    std::cout << "Version : " << glGetString(GL_VERSION) << "\n";
    std::cout << "Shading : " << glGetString(GL_SHADING_LANGUAGE_VERSION) << "\n";
}

void OpenglPluginHelper::setup_opengl() {
    SDL_Init( SDL_INIT_EVERYTHING );
    
    SDL_GL_SetAttribute( SDL_GL_CONTEXT_MAJOR_VERSION, 4 ); // set current version to 4.x
    SDL_GL_SetAttribute( SDL_GL_CONTEXT_MINOR_VERSION, 6 ); // set current version to x.6
    SDL_GL_SetAttribute( SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE ); // disable deprecated functions
    SDL_GL_SetAttribute( SDL_GL_DOUBLEBUFFER, 1); // enable double buffering
    SDL_GL_SetAttribute( SDL_GL_DEPTH_SIZE, 24); // set reder depth texture size to 24 bits
    
    
    OPENGLWINDOW *openglWindow = ecs_get_resource<OPENGLWINDOW>();
    
    openglWindow->_gAppWindow = SDL_CreateWindow( 
        "OpenGl window", 
        SDL_WINDOWPOS_UNDEFINED, 
        SDL_WINDOWPOS_UNDEFINED, 
        openglWindow->screenWidth, 
        openglWindow->screenHeight, 
        SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );

    if (nullptr == openglWindow->_gAppWindow) { // check if window was allocated
        std::cout << "could not create window" << SDL_GetError << std::endl;
        return;
    }    

    openglWindow->_openGLContext = SDL_GL_CreateContext( openglWindow->_gAppWindow );

    if (nullptr == openglWindow->_openGLContext) { // check if context was created
        std::cout << "could not create context" << SDL_GetError << std::endl;
        return;
    }

    // init glad
    if (!gladLoadGLLoader(SDL_GL_GetProcAddress)) {
        std::cout << "could not initialize glad" << std::endl;
    }

    glViewport(0,0,openglWindow->screenWidth,openglWindow->screenHeight);
    
    get_glinfo();
}
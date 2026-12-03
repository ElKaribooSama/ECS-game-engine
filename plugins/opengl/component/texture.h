#ifndef _TEXTURE_H
#define _TEXTURE_H

#include <iostream>

#include "ecs.h"
#include "SDL2/SDL.h"
#include "glad/glad.h"
#include "stb_image.h"

#include "resources/opengl_window.h"

struct Texture {
    const char* source = 0;
    GLuint storageID;
    int width, height, channels;
    int fileFormat = GL_RGB;
    int format = GL_RGB;
    int unit = 0;
    unsigned char* bytes = 0;
    bool onGpu = false;

    ~Texture() {
        std::cout << "texture deleted for some reason\n";
        stbi_image_free(bytes);
        glDeleteTextures(1, &storageID);
    }
};

#endif
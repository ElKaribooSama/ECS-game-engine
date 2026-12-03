#ifndef _MATERIAL_H
#define _MATERIAL_H

#include <iostream>
#include <vector>
#include "ecs.h"
#include "SDL2/SDL.h"
#include "glad/glad.h"

#include "resources/opengl_window.h"
#include "component/texture.h"

/// @brief contains an object mesh
struct Material {
    std::vector<Texture*> textures;
};

#endif
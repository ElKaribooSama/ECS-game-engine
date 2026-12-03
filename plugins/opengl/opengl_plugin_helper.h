#ifndef _OPENGL_PLUGIN_HELPER_H
#define _OPENGL_PLUGIN_HELPER_H

#include "ecs.h"
#include "glad/glad.h"
#include <iostream>
#include "resources/shader_programs.h"
#include "component/mesh3d.h"

struct OpenglPluginHelper {
private:
    static void get_glinfo();
public:
    static void setup_opengl();
};

#endif
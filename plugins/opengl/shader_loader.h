#ifndef _SHADER_LOADER_H
#define _SHADER_LOADER_H

#include "ecs.h"
#include "glad/glad.h"
#include "resources/shader_programs.h"

#include <iostream>
#include <fstream>
#include <stdarg.h>

struct ShaderLoader {
private:
    static GLuint read_and_compile_shader(GLuint shaderProgram,const char* shader_src,GLenum shader_type);
public:
    static void load_shader_program(const char* vertex_shader_src,const char* fragment_shader_src,const char* shader_name);
    static void load_shader_basic();
};

#endif
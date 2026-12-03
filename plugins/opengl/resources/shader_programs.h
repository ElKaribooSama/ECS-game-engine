#ifndef _SHADER_PROGRAMS_H
#define _SHADER_PROGRAMS_H

#include <unordered_map>
#include "glad/glad.h"
#include "glm/mat4x4.hpp"


struct SHADERPROGRAMS {
public:
    /// @brief maps the name of a shader program to its opengl id
    std::unordered_map<const char*,GLuint> shader_program_map;
    GLuint current;

    void select_program(const char* name) {
        current = shader_program_map[name];
        glUseProgram(current);
    }

    void set_bool(const char* name, bool value) {
        glUniform1i(glGetUniformLocation(current, name), (int)value);
    }
    
    void set_int(const char* name, int value) {
        glUniform1i(glGetUniformLocation(current, name), value);
    }
    
    void set_float(const char* name, float value) {
        glUniform1f(glGetUniformLocation(current, name), value);
    }

    void set_matrix4x4(const char* name, glm::mat4 *value) {
        glUniformMatrix4fv(glGetUniformLocation(current, name),1,false,&(*value)[0][0]);
    }

};

#endif
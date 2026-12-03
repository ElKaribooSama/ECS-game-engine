#ifndef _CLEANUP_H
#define _CLEANUP_H

#include "ecs.h"
#include "resources/opengl_window.h"
#include "resources/shader_programs.h"
#include "component/mesh3d.h"
#include <iostream>

struct clean_up : System {
    OPENGLWINDOW* openglWindow = ecs_get_resource<OPENGLWINDOW>();
    SHADERPROGRAMS *shaderPrograms = ecs_get_resource<SHADERPROGRAMS>();

    void run() override {
        std::cout << "Cleaning up Opengl\n";

        for (auto const entity : entities) {
            Mesh3D* mesh3d = ecs_get_component<Mesh3D>(entity);
            glDeleteVertexArrays(1, &mesh3d->vao);
            glDeleteBuffers(1, &mesh3d->vbo);
        }

        for (auto const& pair : shaderPrograms->shader_program_map) {
            glDeleteProgram(pair.second);
        }

        SDL_DestroyWindow(openglWindow->_gAppWindow);
        SDL_Quit();
    };
};

#endif
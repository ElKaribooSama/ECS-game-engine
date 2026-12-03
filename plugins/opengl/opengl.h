#ifndef _OPENGL_H
#define _OPENGL_H

#include "ecs.h"

#include "glad/glad.h"
#include <SDL2/SDL.h>

#include <iostream>

#include "systems/input_processing.cpp"
#include "systems/clean_up.h"
#include "systems/move_camera.cpp"
#include "systems/look_camera.cpp"
#include "systems/batch_objects.cpp"

#include "systems/draw_empty.h"
#include "systems/simple_rendering.cpp"
#include "systems/batched_rendering.cpp"
#include "systems/swap_buffer.h"

#include "component/meshrenderer.h"
#include "component/material.h"
#include "component/transform.h"
#include "component/simplerendering.h"
#include "component/batchedrendering.h"

#include "shader_loader.cpp"
#include "opengl_plugin_helper.cpp"

struct opengl_P : Plugin {
    void setup() override {
        OpenglPluginHelper::setup_opengl();

        glEnable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);

        ecs_add_system<clean_up,Mesh3D>();
        ecs_change_system_schedule<clean_up,ONEXIT>();

        
        // input processing
        ecs_add_system<input_processing>();
        ecs_add_system<move_camera>();
        ecs_add_system<look_camera>();
        
        
        ecs_add_system<draw_empty>();
        ecs_add_system<simple_rendering,MeshRenderer,Material,Transform,SimpleRenderingType>();

        ecs_add_system_schedule<BATCH_MESHES>();
        ecs_add_system<batch_objects,MeshRenderer,Material,Transform,BatchedRenderingType>();
        ecs_change_system_schedule<batch_objects,BATCH_MESHES>();

        ecs_add_system<batched_rendering,MeshRenderer,Material,Transform,BatchedRenderingType>();
        
        ecs_add_system<swap_buffer>();

        ShaderLoader::load_shader_basic();
        ShaderLoader::load_shader_program("plugins/opengl/b_vertex.glsl","plugins/opengl/b_fragment.glsl","Batched Shader");
        ShaderLoader::load_shader_program("plugins/opengl/s_vertex.glsl","plugins/opengl/s_fragment.glsl","Simple Shader");

        // initialize all renderbatches
        RENDERBATCHES *renderBatches = ecs_get_resource<RENDERBATCHES>();
        for(int i=0;i<MAX_RENDER_BATCHES;i++) {
            renderBatches->batches.push_back(GPU_renderbatch());
            renderBatches->shaderPrograms.push_back("Batched Shader");
        }
    }

    ~opengl_P() {
        SDL_DestroyWindow(ecs_get_resource<OPENGLWINDOW>()->_gAppWindow);
        SDL_Quit();
    }
};

#endif

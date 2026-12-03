
#include <iostream>
#include <chrono>
#include <thread>

#include "ecs.h"
#include "plugins/opengl/opengl.h"
#include "glm/vec3.hpp"
#include "resources/time.h"
#include "systems/print_fps.h"
#include "systems/setup_inusakuya.h"

int main(int argc, char *argv[]) {
    ecs_setup();

    ecs_add_plugin<opengl_P>();
    
    ecs_add_system<setup_inusakuya>();
    ecs_change_system_schedule<setup_inusakuya,SETUP>();
    
    ecs_run_systems<SETUP>();
    
    OPENGLWINDOW *openglWindow = ecs_get_resource<OPENGLWINDOW>();
    ecs_add_resource<TIME>()->reftime = std::chrono::steady_clock::now();;
    ecs_add_system<print_fps>()->time = ecs_get_resource<TIME>();

    CAMERA *camera = ecs_get_resource<CAMERA>();
    TIME *time = ecs_get_resource<TIME>();

    while (!openglWindow->shouldExit) {
        auto now = std::chrono::steady_clock::now();
        time->deltatime = std::chrono::duration_cast<std::chrono::microseconds>(now - time->reftime).count() * 0.000001;
        time->reftime = now;

        ecs_run_systems();
    }
    
    std::cout << "Application exited by user\n";

    ecs_run_systems<ONEXIT>();

    return 0;
}
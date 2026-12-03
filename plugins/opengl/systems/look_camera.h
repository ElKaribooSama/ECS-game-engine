#ifndef _LOOK_CAMERA_H
#define _LOOK_CAMERA_H

#define GLM_ENABLE_EXPERIMENTAL

#include "ecs.h"
#include "resources/user_input.h"
#include "resources/camera.h"
#include "resources/time.h"

#include "SDL2/SDL.h"
#include <iostream>

#include "glm/mat4x4.hpp"
#include "glm/gtx/rotate_vector.hpp"

struct look_camera : System {
private:

public:
    USERINPUT *userInput = ecs_get_resource<USERINPUT>();
    CAMERA *camera = ecs_get_resource<CAMERA>();
    TIME *time = ecs_get_resource<TIME>();
    
    void run() override;
};

#endif
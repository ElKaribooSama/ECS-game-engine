#ifndef _INPUT_PROCESSING_H
#define _INPUT_PROCESSING_H

#include "ecs.h"
#include "resources/user_input.h"
#include "resources/opengl_window.h"
#include "glad/glad.h"

struct input_processing : System {
    USERINPUT* userInput = ecs_get_resource<USERINPUT>();
    
    void run() override;
};

#endif
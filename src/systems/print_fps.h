#ifndef _PRINT_FPS_H
#define _PRINT_FPS_H

#include "resources/time.h"
#include <cstdint>
#include <iostream>
#include "ecs.h"

struct print_fps : System {
    TIME* time = ecs_get_resource<TIME>();

    void run() override {
        if ((time->frameCounter++) % 100 == 0) {
            std::clog << "\r" << 1/time->deltatime << "fps, deltaTime: " << time->deltatime << "s" << std::flush;
        }
    }
};

#endif
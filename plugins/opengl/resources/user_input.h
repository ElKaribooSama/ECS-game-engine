#ifndef _USER_INPUT_H
#define _USER_INPUT_H

#include <cstdint>

struct USERINPUT {
    const std::uint8_t *keyboardState;
    bool quit = false;
    int mouseX = 0;
    int mouseY = 0;
};

#endif
#include "systems/look_camera.h"

void look_camera::run() {
    static int oldMouseX = 0;
    static int oldMouseY = 0;

    float dmx = (float)(userInput->mouseX - oldMouseX) * camera->cameraSensitivity * time->deltatime;
    float dmy = (float)(userInput->mouseY - oldMouseY) * camera->cameraSensitivity * time->deltatime;
    oldMouseX = userInput->mouseX;
    oldMouseY = userInput->mouseY;

    camera->rotation = glm::rotate(camera->rotation,glm::radians(-dmx),camera->cameraUp); // rotate transform around and axis
    glm::vec3 vR = glm::cross(camera->cameraUp,camera->rotation); // get right vector for vertical rotation
    camera->rotation = glm::rotate(camera->rotation,glm::radians(-dmy),vR); // rotate transform around and axis
}
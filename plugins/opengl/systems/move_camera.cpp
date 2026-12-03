#include "systems/move_camera.h"

void move_camera::run() {
    camera->velocity = glm::vec3(
        (float)(userInput->keyboardState[SDL_SCANCODE_A] - userInput->keyboardState[SDL_SCANCODE_D]),
        (float)(userInput->keyboardState[SDL_SCANCODE_SPACE] - userInput->keyboardState[SDL_SCANCODE_LSHIFT]),
        (float)(userInput->keyboardState[SDL_SCANCODE_W] - userInput->keyboardState[SDL_SCANCODE_S])
    ) * camera->cameraSpeed * (float)time->deltatime;

    if (camera->movementType == CAMERA::MovementType::FREECAM) translate_local(camera,camera->velocity);
    if (camera->movementType == CAMERA::MovementType::ORBIT) translate_local(camera,camera->velocity);

    camera->projectionMatrix = glm::perspective(
        glm::radians((float)camera->verticalFOV),
        (float)openglWindow->screenWidth/(float)openglWindow->screenHeight,
        camera->nearPlane,
        camera->farPlane
    );

    camera->viewMatrix = glm::lookAt(camera->position,camera->position + camera->rotation,camera->cameraUp);
}

void move_camera::translate_local(CAMERA *camera,glm::vec3 translation) {
    glm::vec3 vR = glm::cross(camera->cameraUp,camera->rotation);
    glm::vec3 vU = glm::cross(camera->rotation,vR);
    vU = glm::normalize(vU);
    vR = glm::normalize(vR);
    camera->position += vR * translation.x;
    camera->position += vU * translation.y;
    camera->position += camera->rotation * translation.z;
}
#ifndef _CAMERA_H
#define _CAMERA_H

#include "glm/vec3.hpp"
#include "glm/vec2.hpp"

/// @brief stores the current camera
struct CAMERA {
    glm::vec3 position;
    glm::vec3 rotation = glm::vec3(0,0,-1);
    glm::vec3 velocity;

    float cameraSpeed = 200;
    float cameraSensitivity = 100;
    
    glm::vec3 cameraUp = glm::vec3(0,1,0);
    glm::vec2 resolution;

    enum MovementType {
        ORBIT,
        FREECAM,
    };

    MovementType movementType = MovementType::FREECAM;
    
    double verticalFOV = 90;  // Vertical view angle (field of view)
    // double horizontalFOV = 90;  // Vertical view angle (field of view)

    glm::mat4 projectionMatrix;
    glm::mat4 viewMatrix;

    float nearPlane = 0.1f;
    float farPlane = 1000.0f;
};

#endif
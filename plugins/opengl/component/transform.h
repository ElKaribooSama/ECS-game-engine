#ifndef _TRANSFORM_H
#define _TRANSFORM_H


#include <cstdint>
#include <string>
#include "glm/glm.hpp"

struct Transform {
    glm::vec3 position = glm::vec3(0.0f,0.0f,0.0f);
    glm::vec3 rotation = glm::vec3(0.0f,0.0f,-1.0f);
    // glm::vec4 quaternion_rotation = glm::vec4(0.0f, 0.0f, -0.4794255f, 0.8775826f);
    glm::vec3 scale = glm::vec3(1.0f,1.0f,1.0f);;
};

#endif
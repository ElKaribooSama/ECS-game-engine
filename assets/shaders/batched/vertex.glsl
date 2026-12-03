#version 460 core

layout(location=0) in vec3 position;
layout(location=1) in vec2 uvs;
layout(location=3) in vec3 normals;

layout(std430, binding = 1) buffer modelData {
    mat4 model_matrix[];
};

// uniform mat4 u_ModelMatrix;
uniform mat4 u_Perspective;
uniform mat4 u_ViewMatrix;

// out vec3 fragmentColor;
out vec2 fragmentTexCoord;

void main() {
    // fragmentColor = vec3(uvs.x,uvs.y,1);
    fragmentTexCoord = uvs;

    vec4 newPosition = u_Perspective * u_ViewMatrix * model_matrix[gl_DrawID] * vec4(position,1.0f);
    gl_Position = vec4(newPosition.x,newPosition.y,newPosition.z,newPosition.w);
}

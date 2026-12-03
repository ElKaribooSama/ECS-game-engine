#version 460 core

// in vec3 fragmentColor;
in vec2 fragmentTexCoord;

out vec4 outcolor;

uniform sampler2D u_colorTex;

void main() {
    vec4 color = texture(u_colorTex, fragmentTexCoord);

    // outcolor = vec4(fragmentColor.x,fragmentColor.y,fragmentColor.z,1.0);
    outcolor = vec4(color.x,color.y,color.z,1.0);
};

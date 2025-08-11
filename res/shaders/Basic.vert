#version 330 core

layout(location = 0) in vec4 position;

uniform vec3 u_Rot;

out vec4 pos;

void main() {
    pos = position;
    gl_Position = pos;
};

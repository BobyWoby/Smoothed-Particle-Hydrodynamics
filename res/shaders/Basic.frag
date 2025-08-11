#version 330 core

in vec4 pos;

out vec4 color;

void main() {
    // color = texture(u_Tex, v_TexCoord) + vec4(0.5, 0.5, 0.3, 1.0);
    color = vec4(1.0, 1.0, 1.0, 1.0);
    // color = texture(u_Tex, v_TexCoord) + polyShader;
};

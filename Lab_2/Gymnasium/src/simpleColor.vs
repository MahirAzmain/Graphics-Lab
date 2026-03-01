#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal; // unused, kept for VAO compatibility
layout (location = 2) in vec2 aTex;    // optional, used for belt UV scroll

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec2 TexCoord;

void main()
{
    TexCoord = aTex;
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}

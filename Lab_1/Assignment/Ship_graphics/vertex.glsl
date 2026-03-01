#version 330 core
layout (location = 0) in vec2 aPos;

uniform mat4 transform;

void main()
{
    // We set Z to 0.0 and W to 1.0 for 2D rendering
    gl_Position = transform * vec4(aPos, 0.0, 1.0);
}
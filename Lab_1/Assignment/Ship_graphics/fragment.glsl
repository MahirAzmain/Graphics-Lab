#version 330 core
out vec4 FragColor;

uniform vec3 color;

void main()
{
    // The alpha (last value) is set to 1.0 for solid colors
    FragColor = vec4(color, 1.0f);
}
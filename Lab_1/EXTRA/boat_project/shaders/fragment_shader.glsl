#version 330 core
out vec4 FragColor;
uniform vec4 colorInfo;

void main()
{
    FragColor = colorInfo;
}


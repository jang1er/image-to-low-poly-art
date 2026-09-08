#version 460 core
in vec3 Colour;
layout(location = 0) out vec3 FragColor;

void main() {
    FragColor = Colour;
}

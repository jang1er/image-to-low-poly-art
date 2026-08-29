#version 460 core
in vec2 TexCoords;
layout(location = 0) out vec4 FragColor;

uniform sampler2D texture1;

void main() {
    FragColor = texture(texture1, TexCoords); // Set the fragment color to red
}

#version 460 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec3 aColour;

uniform mat4 projection;
uniform mat4 view;

out vec3 Colour;

void main()
{
    gl_Position = projection * view * vec4(aPos, 0.0, 1.0); // padded with z -> 0.0
    Colour = aColour;
}

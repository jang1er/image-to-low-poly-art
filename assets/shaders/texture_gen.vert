#version 460 core
layout(location = 0) in vec2 aPos;
layout(binding = 1, std430) readonly buffer ssbo1 {
    float colorData[];
};
flat out vec3 Colour;

void main()
{
    gl_Position = vec4(aPos, 0.0, 1.0);
    int offset = gl_VertexID / 3;
    float red = colorData[offset * 3];
    float green = colorData[offset * 3 + 1];
    float blue = colorData[offset * 3 + 2];
    vec3 color = vec3(red, green, blue);
    Colour = color;
}

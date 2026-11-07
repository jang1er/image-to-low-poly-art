#version 460 core
layout(location = 0) out uint triangleID;

void main()
{
    triangleID = uint(gl_PrimitiveID) + 1u;
}

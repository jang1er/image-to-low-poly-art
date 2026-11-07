#version 430
layout(local_size_x = 64) in;

layout(std430, binding = 0) readonly buffer Accum { uvec4 accum[]; };
// Match the packed RGB float layout consumed by texture_gen.vert.
layout(std430, binding = 1) writeonly buffer Colors { float colors[]; };
uniform uint numTriangles;

void main() {
    uint t = gl_GlobalInvocationID.x;
    if (t >= numTriangles) return;

    uvec4 a = accum[t];
    vec3 color = a.w > 0u ? vec3(a.xyz) / (1023.0 * float(a.w))
                          : vec3(0.0);
    colors[t * 3u] = color.r;
    colors[t * 3u + 1u] = color.g;
    colors[t * 3u + 2u] = color.b;
}

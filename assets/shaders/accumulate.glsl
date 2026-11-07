#version 430
layout(local_size_x = 16, local_size_y = 16) in;

layout(binding = 0) uniform usampler2D idTex;
layout(binding = 1) uniform sampler2D  srcImage;

layout(std430, binding = 0) buffer Accum { uvec4 accum[]; }; // r,g,b,count

const float SCALE = 1023.0;

void main() {
    ivec2 p = ivec2(gl_GlobalInvocationID.xy);
    ivec2 outputSize = textureSize(idTex, 0);
    if (any(greaterThanEqual(p, outputSize))) return;

    uint id = texelFetch(idTex, p, 0).r;
    if (id == 0u) return;

    vec2 uv = (vec2(p) + 0.5) / vec2(outputSize);
    vec2 halfTexel = 0.5 / vec2(textureSize(srcImage, 0));
    uv = clamp(uv, halfTexel, vec2(1.0) - halfTexel);
    uvec3 c = uvec3(textureLod(srcImage, uv, 0.0).rgb * SCALE + 0.5);
    uint t = id - 1u;
    atomicAdd(accum[t].x, c.r);
    atomicAdd(accum[t].y, c.g);
    atomicAdd(accum[t].z, c.b);
    atomicAdd(accum[t].w, 1u);
}

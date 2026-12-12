#version 450
#extension GL_GOOGLE_include_directive : require
#include "common.glsl"

layout(location = 0) in vec2 fragOffset;
layout(location = 0) out vec4 outColor;

layout(push_constant) uniform Push
{
  vec4 position;
  vec4 color;
  float radius;
} push;

const float M_PI = 3.14159265359;

void main()
{
    float dist = sqrt(dot(fragOffset, fragOffset));
    if (dist > 1.0)
    {
        discard;
    }
    outColor = vec4(push.color.xyz, 0.5 * (cos(dist * M_PI) + 1.0));
}
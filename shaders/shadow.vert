#version 450
#extension GL_GOOGLE_include_directive : require
#include "common.glsl"

// Depth-only pass from the sun: only the position is needed.
// The other Mesh::Vertex attributes (color, normal, uv) are still in the vertex buffer
// but this shader does not read them.
layout(location = 0) in vec3 position;

layout(push_constant) uniform Push
{
  mat4 modelMatrix;
} push;

void main()
{
  // World -> sun clip space. lighting.frag uses the same ubo.sunViewProj for the lookup.
  gl_Position = ubo.sunViewProj * push.modelMatrix * vec4(position, 1.0);
}

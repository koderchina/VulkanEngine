// Declarations shared by every shader. Included with #include (GL_GOOGLE_include_directive);
// it has no #version line, so the including shader must declare it first.

// One point light; mirrors PointLight in core/FrameInfo.hpp.
struct PointLight
{
  vec4 position;
  vec4 color;
};

// Per-frame global data (descriptor set 0). Layout is std140 and must match
// GlobalUniformBufferObject in core/FrameInfo.hpp field for field.
layout(set = 0, binding = 0) uniform GlobalUniformBufferObject
{
  mat4 projectionMatrix;
  mat4 viewMatrix;
  mat4 inverseViewMatrix;
  vec4 ambientLightColor; // w is intensity
  vec4 sunDirection;      // xyz: direction the light travels, w = 0
  vec4 sunColor;          // w is intensity
  mat4 sunViewProj;       // world -> sun clip space (orthographic), used for shadow-map writes and lookups
  PointLight pointLights[10];
  int numLights;
} ubo;
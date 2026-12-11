#version 450

// Tonemapping: compresses the linear HDR image into [0, 1].
// Input:  "hdr" (R16G16B16A16_SFLOAT, linear light, values can be > 1.0)
// Output: backbuffer (_SRGB), so the hardware gamma-encodes on store: write LINEAR color here.

layout(location = 0) in vec2 uv;

layout(location = 0) out vec4 outColor;

layout(set = 1, binding = 0) uniform sampler2D hdrImage;

layout(push_constant) uniform Push
{
  float exposure;
} push;

// Krzysztof Narkowicz's fit of the ACES filmic curve.
// x = linear HDR colour * exposure; the result is still linear.
vec3 acesFitted(vec3 x)
{
  const float a = 2.51;
  const float b = 0.03;
  const float c = 2.43;
  const float d = 0.59;
  const float e = 0.14;
  return clamp((x * (a * x + b)) / (x * (c * x + d) + e), 0.0, 1.0);
}

void main()
{
  vec3 hdr = texture(hdrImage, uv).rgb;
  outColor = vec4(acesFitted(hdr * push.exposure), 1.0);
}

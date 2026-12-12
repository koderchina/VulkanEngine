#version 450
#extension GL_GOOGLE_include_directive : require
#include "common.glsl"

layout(location = 0) in vec2 uv;

layout(location = 0) out vec4 outColor;

// G-buffer written by gbuffer.frag
layout(set = 1, binding = 0) uniform sampler2D gAlbedo;
layout(set = 1, binding = 1) uniform sampler2D gNormal;
layout(set = 1, binding = 2) uniform sampler2D gPosition;
// Sun shadow map (depth) read through a comparison sampler.
layout(set = 1, binding = 3) uniform sampler2DShadow shadowSun;

// World units the lookup point is pushed along the normal (~1 shadow-map texel).
const float SHADOW_NORMAL_OFFSET = 0.02;

// Linear HDR radiance of the sky behind the scene (pixels where the G-buffer has no geometry).
const vec3 SKY_COLOR = vec3(0.27, 0.60, 0.99); // sRGB (142, 204, 254) converted to linear
// HDR brightness of the sky; exposure and tonemapping apply to it like to any other light.
const float SKY_INTENSITY = 3.0;

// Fraction of the sun's light reaching positionWorld: 0 = fully shadowed, 1 = fully lit.
float sunShadow(vec3 positionWorld, vec3 surfaceNormal)
{
  vec4 lightClip = ubo.sunViewProj * vec4(positionWorld + surfaceNormal * SHADOW_NORMAL_OFFSET, 1.0);
  vec3 p = lightClip.xyz / lightClip.w; // NDC; w = 1 for an orthographic projection
  vec2 shadowUV = p.xy * 0.5 + 0.5;     // [-1,1] -> [0,1], the same mapping the rasterizer used when writing the map
  if (p.z > 1.0)
  {
    return 1.0;                         // beyond the shadow camera's far plane
  }
  // 3x3 grid of lookups one texel apart; each is a hardware compare (p.z <= stored depth -> 1)
  // with 2x2 PCF, so the result is a ~4x4 texel filter.
  vec2 texelSize = 1.0 / vec2(textureSize(shadowSun, 0));
  float lit = 0.0;
  for (int y = -1; y <= 1; ++y)
  {
    for (int x = -1; x <= 1; ++x)
    {
      lit += texture(shadowSun, vec3(shadowUV + vec2(x, y) * texelSize, p.z));
    }
  }
  return lit / 9.0;
}

void main()
{
  vec4 albedoSample = texture(gAlbedo, uv);
  vec4 normalSample = texture(gNormal, uv);

  // Normal alpha is 0 where no geometry was drawn: show the sky.
  if (normalSample.a == 0.0)
  {
    outColor = vec4(SKY_COLOR * SKY_INTENSITY, 1.0);
    return;
  }

  vec3 albedo = albedoSample.rgb;
  vec3 surfaceNormal = normalize(normalSample.xyz);
  vec3 positionWorld = texture(gPosition, uv).xyz;

  vec3 diffuseLight = ubo.ambientLightColor.xyz * ubo.ambientLightColor.w;
  vec3 specularLight = vec3(0.0);

  vec3 cameraPosWorld = ubo.inverseViewMatrix[3].xyz;
  vec3 viewDirection = normalize(cameraPosWorld - positionWorld);

  vec3 directionToSun = -ubo.sunDirection.xyz;
  float sunNdotL = max(dot(surfaceNormal, directionToSun), 0.0);
  vec3 sunIntensity = ubo.sunColor.xyz * ubo.sunColor.w;
  // Surfaces facing away from the sun are unlit regardless of shadowing, so skip the lookup there.
  float lit = sunNdotL > 0.0 ? sunShadow(positionWorld, surfaceNormal) : 0.0;
  diffuseLight += sunIntensity * sunNdotL * lit;

  for (int i = 0; i < ubo.numLights; i++)
  {
    PointLight pointLight = ubo.pointLights[i];
    vec3 directionToLight = pointLight.position.xyz - positionWorld;
    float attenuation = 1.0 / dot(directionToLight, directionToLight); // distance squared
    directionToLight = normalize(directionToLight);

    float cosAngIncidence = max(dot(surfaceNormal, directionToLight), 0.0);
    vec3 intensity = pointLight.color.xyz * pointLight.color.w * attenuation;
    diffuseLight += intensity * cosAngIncidence;

    vec3 halfAngle = normalize(directionToLight + viewDirection);
    float blinnTerm = clamp(dot(surfaceNormal, halfAngle), 0.0, 1.0);
    blinnTerm = pow(blinnTerm, 32.0);
    specularLight += intensity * blinnTerm;
  }

  // Vertex color and texture are already folded into albedo.
  outColor = vec4(albedo * (diffuseLight + specularLight), 1.0);
}
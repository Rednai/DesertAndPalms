#version 450 core

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;

layout (location = 0) out vec4 outColor;

uniform vec4 ambientColor;
uniform vec4 diffuseColor;
uniform vec4 specularColor;
uniform float shininess;
uniform float irradiPerp;

layout (std140, binding = 0) uniform uniformLayout
{
    mat4 viewProjectionMatrix;
    vec4 lightDirection;
    vec4 lightColor;
};

vec3 phongBRDF(vec3 lightDir, vec3 viewDir, vec3 normal, vec3 phongDiffuseCol, vec3 phongSpecularCol, float phongShininess) {
  vec3 color      = phongDiffuseCol;
  vec3 reflectDir = reflect(-lightDir, normal);
  float specDot   = max(dot(reflectDir, viewDir), 0.0);
  color           += pow(specDot, phongShininess) * phongSpecularCol;
  return color;
}

void main() {
  vec3 lightDir = normalize(-lightDirection.xyz);
  vec3 viewDir  = normalize(-inPosition);
  vec3 n        = normalize(inNormal);

  vec3 radiance = ambientColor.rgb;
  
  float irradiance = max(dot(lightDir, n), 0.0) * irradiPerp;
  if(irradiance > 0.0) {
    vec3 brdf = phongBRDF(lightDir, viewDir, n, diffuseColor.rgb, specularColor.rgb, shininess);
    radiance  += brdf * irradiance * lightColor.rgb;
  }

  radiance     = pow(radiance, vec3(1.0 / 2.2) );
  outColor.rgb = radiance;
  outColor.a   = 1.0;
}
#version 450 core

layout(location = 0) out vec4 outColor;

layout(location = 0) in vec3 inPosition;

layout (std140, binding = 0) uniform Matrix
{
	mat4 modelViewProjection;
};

const vec4 ambientColor = vec4(0.96, 0.63, 0.11, 1.0);
const vec4 diffuseColor = vec4(0.96, 0.63, 0.11, 1.0);
const vec4 specularColor = vec4(1.0, 1.0, 1.0, 1.0);
const float shininess = 20.0;
const float irradiPerp = 1.0;
const vec3 lightDirection = vec3(0.3, -1., 0.3);
const vec4 lightColor = vec4(1.0, 1.0, 1.0, 1.0);

vec3 phongBRDF(vec3 lightDir, vec3 viewDir, vec3 normal, vec3 phongDiffuseCol, vec3 phongSpecularCol, float phongShininess) {
  vec3 color = phongDiffuseCol;
  vec3 reflectDir = reflect(-lightDir, normal);
  float specDot = max(dot(reflectDir, viewDir), 0.0);
  color += pow(specDot, phongShininess) * phongSpecularCol;
  return color;
}

void main() {
  vec3 lightDir = normalize(-lightDirection);
  vec3 viewDir = normalize(-inPosition);
  vec3 n = normalize(vec3(0, 1, 0));

  vec3 radiance = ambientColor.rgb;
  
  float irradiance = max(dot(lightDir, n), 0.0) * irradiPerp;
  if(irradiance > 0.0) {
    vec3 brdf = phongBRDF(lightDir, viewDir, n, diffuseColor.rgb, specularColor.rgb, shininess);
    radiance += brdf * irradiance * lightColor.rgb;
  }

  radiance = pow(radiance, vec3(1.0 / 2.2) );
  outColor.rgb = radiance;
  outColor.a = 1.0;
}
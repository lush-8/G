#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;

out vec4 vfrontColor;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;
uniform float lambda; // The floor ratio calculated in C++

void main()
{
    vec3 red = vec3(1.0, 0.0, 0.0);
    vec3 green = vec3(0.0, 1.0, 0.0);
    vec3 baseColor = mix(red, green, lambda);

    vec3 N = normalize(normalMatrix*normal) ;
    vfrontColor = vec4(baseColor*N.z, 1) ;
    gl_Position = modelViewProjectionMatrix*vec4(vertex, 1) ;
}
#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform mat4 modelViewMatrix ;

out vec3 vNormal ;
out vec3 vPosition ;

void main()
{
    vNormal = normalize(normalMatrix * normal) ;
    vPosition = (modelViewMatrix*vec4(vertex, 1)).xyz ;
    vtexCoord = fract(texCoord) ;
    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);
}
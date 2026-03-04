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
uniform vec4 lightPosition ;
uniform bool world ;
uniform mat4 viewMatrixInverse ;

out vec3 N ;
out vec3 V ;
out vec3 L ;

void main()
{
    if (world) {
        N = normal ;
        V = (viewMatrixInverse*vec4(0, 0, 0, 1)).xyz - vec4(vertex, 1).xyz ;
        L = (viewMatrixInverse*lightPosition).xyz - vec4(vertex, 1).xyz ;
    }
    else {
        N = normalize(normalMatrix * normal);
        vec3 eyeVertex = vec3(modelViewMatrix*vec4(vertex, 1)) ;
        L = lightPosition.xyz - eyeVertex ;
        V = -eyeVertex ;
    }
    frontColor = vec4(color,1.0) * N.z;
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);
}
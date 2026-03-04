#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform float time ;

void main()
{
    vec3 N = normalize(normalMatrix * normal);

    vec4 clipPos = modelViewProjectionMatrix*vec4(vertex, 1) ;
    float w = clipPos.w ;
    vec3 ndcPos = clipPos.xyz/w ;
    float scale = 0.5 + abs(sin(time)) ;
    vec2 vectorNDC_scale = vec2(ndcPos)*scale ;

    frontColor = vec4(color,1.0) * N.z;
    vtexCoord = texCoord;
    gl_Position = vec4(vectorNDC_scale*w, clipPos.z, w) ;
}
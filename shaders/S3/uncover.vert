#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

out float ndc_x ;

float OS_to_NDC(vec3 x) {

    vec4 clipPos = modelViewProjectionMatrix*vec4(x, 1) ;
    vec3 ndcPos = clipPos.xyz/clipPos.w ;
    return ndcPos.x ;
}

void main()
{
    ndc_x = OS_to_NDC(vertex) ;
    vec3 N = normalize(normalMatrix * normal);
    frontColor = vec4(color,1.0) * N.z;
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);
}
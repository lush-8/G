#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform vec3 boundingBoxMin ;
uniform vec3 boundingBoxMax ;

vec3 gradient() {

    vec3 red = vec3(1, 0, 0) ;
    vec3 yellow = vec3(1, 1, 0) ;
    vec3 green = vec3(0, 1, 0) ;
    vec3 cyan = vec3(0, 1, 1) ;
    vec3 blue = vec3(0, 0, 1) ;

    float minY = boundingBoxMin.y ;
    float maxY = boundingBoxMax.y ;
    float t = (vertex.y - minY)/(maxY - minY) ;
    float generalT = 4*t ;
    float localT = fract(generalT) ;

    vec3 colour ;

    if (generalT == 0) colour = red ;
    else if (0 < generalT && generalT < 1) colour = mix(red, yellow, localT) ;
    else if (1 <= generalT && generalT < 2) colour = mix(yellow, green, localT) ;
    else if (2 <= generalT && generalT < 3) colour = mix(green, cyan, localT) ;
    else if (3 <= generalT && generalT < 4) colour = mix(cyan, blue, localT) ;
    else return blue ;
    return colour ;
}

void main()
{
    vec3 N = normalize(normalMatrix * normal);
    frontColor = vec4(gradient(), 1.0) ;
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);
}

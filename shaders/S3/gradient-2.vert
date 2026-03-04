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

vec2 OS_to_NDC(vec3 x) {

    vec4 clipPos = modelViewProjectionMatrix*vec4(x, 1) ;
    vec3 ndcPos = clipPos.xyz/clipPos.w ;
    return ndcPos.xy ;
}

vec3 gradient() {

    vec3 red = vec3(1, 0, 0) ;
    vec3 yellow = vec3(1, 1, 0) ;
    vec3 green = vec3(0, 1, 0) ;
    vec3 cyan = vec3(0, 1, 1) ;
    vec3 blue = vec3(0, 0, 1) ;

    float minY = OS_to_NDC(boundingBoxMin).y ;
    float maxY = OS_to_NDC(boundingBoxMax).y ;
    float t = (OS_to_NDC(vertex).y + 1)*2 ;
    float localT = fract(t) ;

    vec3 colour ;

    if (t <= 0) colour = red ;
    else if (0 < t && t < 1) colour = mix(red, yellow, localT) ;
    else if (1 <= t && t < 2) colour = mix(yellow, green, localT) ;
    else if (2 <= t && t < 3) colour = mix(green, cyan, localT) ;
    else if (3 <= t && t < 4) colour = mix(cyan, blue, localT) ;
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

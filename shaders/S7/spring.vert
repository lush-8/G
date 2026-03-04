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

uniform float time ;

void main()
{
    const float PERIOD = 3.5 ;
    const float EXPANSION = 0.5 ;
    const float COMPRESSION = 3.0 ;

    float t = mod(time, PERIOD) ;
    
    float interpolation ;

    if (t < EXPANSION) {
        float factor = t/EXPANSION ;
        interpolation = pow(factor, 3) ;
    }
    else {
        float t_compression = t - EXPANSION ;
        interpolation = 1 - (t_compression/COMPRESSION) ;
    }

    vec3 origin = vec3(0) ;
    vec3 pos = vertex ;
    vec3 newPos = mix(origin, pos, interpolation) ;

    vec3 N = normalize(normalMatrix * normal);
    frontColor = vec4(vec3(N.z), 1) ;
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(newPos, 1.0);
}
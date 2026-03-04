#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

uniform float angle = 0.5 ;

void main()
{
    vec3 N = normalize(normalMatrix * normal);

    float t = smoothstep(1.45, 1.55, vertex.y) ;
    
    float s = sin(angle*t) ;
    float c = cos(angle*t) ;

    mat4 R = mat4(vec4(c, 0, -s, 0), vec4(0, 1, 0, 0), vec4(s, 0, c, 0), vec4(0, 0, 0, 1)) ;
    
    vec3 vertexP = vec3(R*vec4(vertex, 1)) ;
    vec3 newPos = mix(vertex, vertexP, t) ;

    vec3 Np = normalize(mat3(R)*N) ;
    vec3 NPos = normalize(mix(N, Np, t)) ;
    
    frontColor = vec4(vec3(NPos.z), 1) ;
    
    vtexCoord = texCoord;

    gl_Position = modelViewProjectionMatrix * vec4(newPos, 1.0); 
}
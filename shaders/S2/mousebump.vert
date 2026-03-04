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
uniform int test = 0 ;
uniform vec3 boundingBoxMin ;
uniform vec3 boundingBoxMax ;
uniform vec2 mousePosition ;
uniform float radius = 300 ;
uniform vec2 viewport ;

vec2 getMousePositionWindowSpace() {
    if(test == 0) return mousePosition;
    if(test == 1) return vec2(400,520);
    if(test == 2) return vec2(600,225);
    if(test == 3) return vec2(200,375);
    return vec2(400,300);
}

void main()
{
    vec3 N = normalize(normalMatrix*normal);
    vec4 eyePosition = modelViewMatrix*vec4(vertex, 1) ;

    float diagonal = length(boundingBoxMax - boundingBoxMin) ;
    vec3 displacement = eyePosition.xyz + 0.03*diagonal*N ;

    vec4 clipPos = modelViewProjectionMatrix*vec4(vertex, 1) ;
    vec3 ndcPos = clipPos.xyz/clipPos.w ;
    vec2 windowPos = (ndcPos.xy + 1)*0.5*viewport ;
    vec2 mousePos = getMousePositionWindowSpace() ;

    float d = length(mousePos - windowPos) ;
    float t = 1 - smoothstep(0.05*radius, 0.8*radius, d) ;

    vec3 white = vec3(1) ;
    vec3 red  = vec3(1, 0, 0) ;
    vec3 col = mix(white, red, t) ;
    frontColor = vec4(col, 1)*N.z ;

    vtexCoord = texCoord;

    vec3 displacedModelVertex = mix(vertex, vertex + 0.03*diagonal*normal, t) ;
    gl_Position = modelViewProjectionMatrix*vec4(displacedModelVertex, 1) ;
}
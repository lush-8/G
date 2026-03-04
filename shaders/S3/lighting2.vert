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
uniform vec4 matAmbient ;
uniform vec4 matDiffuse ;
uniform vec4 matSpecular ;
uniform float matShininess ;
uniform vec4 lightAmbient ;
uniform vec4 lightDiffuse ;
uniform vec4 lightSpecular ;
uniform vec4 lightPosition ;

vec4 Phong(vec3 N) {

    vec4 Ambient = lightAmbient*matAmbient ;

    vec3 eyeVertex = vec3(modelViewMatrix*vec4(vertex, 1)) ;
    vec3 L = normalize(vec3(lightPosition - vec4(eyeVertex, 1))) ;
    float aux = max(0, dot(N, L)) ;
    vec4 Diffuse = lightDiffuse*matDiffuse*aux ;

    vec4 Specular = vec4(0) ;
    vec3 R = 2*aux*N - L ;
    vec3 V = normalize(-eyeVertex) ;
    
    if (dot(N, L) >= 0) Specular = lightSpecular*matSpecular*pow(max(0, dot(R, V)), matShininess) ;
    return Ambient + Diffuse + Specular ;
}

void main()
{
    vec3 N = normalize(normalMatrix * normal);
    frontColor = Phong(N) ;
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);
}
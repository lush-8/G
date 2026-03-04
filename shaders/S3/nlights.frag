#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec3 norm ;
in vec3 vert ;

uniform mat3 normalMatrix ;
uniform mat4 modelViewMatrix ;

uniform vec4 lightDiffuse ;
uniform vec4 lightSpecular ;
uniform vec4 matDiffuse ;
uniform vec4 matSpecular ;
uniform float matShininess ;

uniform int n = 4 ;
const float pi = 3.141592 ;
const float R = 10 ;

vec4 Nlights(vec3 norm, vec3 vert) {

    vec3 N = normalize(normalMatrix*norm) ;
    vec3 eyeVertex = vec3(modelViewMatrix*vec4(vert, 1)) ;
    vec3 V = normalize(-eyeVertex) ;
    vec4 KdId = lightDiffuse*matDiffuse ;
    vec4 KsIs = lightSpecular*matSpecular ;
    vec4 llum = vec4(0) ;

    for (int i = 0 ; i < n ; ++i) {
        float x = R*cos(i*2*pi/n) ;
        float y = R*sin(i*2*pi/n) ; 
        vec3 L = normalize(vec3(x, y, 0) - eyeVertex) ;
        float aux = max(0, dot(N, L)) ;
        llum += KdId*aux/sqrt(n) ;

        if (aux >= 0) {
            vec3 R = 2*aux*N - L ;
            llum += KsIs*pow(max(0, dot(R, V)), matShininess) ;
        }
    }
    return llum ;
}

void main()
{
    fragColor = Nlights(norm, vert) ;
}
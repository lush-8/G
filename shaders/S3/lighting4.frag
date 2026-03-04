#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec3 N ;
in vec3 L ;
in vec3 V ;

uniform vec4 matAmbient ;
uniform vec4 matDiffuse ;
uniform vec4 matSpecular ;
uniform float matShininess ;
uniform vec4 lightAmbient ;
uniform vec4 lightDiffuse ;
uniform vec4 lightSpecular ;

vec4 Phong() {

    vec3 Nn = normalize(N) ;
    vec3 Ln = normalize(L) ;
    vec3 Vn = normalize(V) ;

    vec4 Ambient = matAmbient*lightAmbient ;
    
    float aux = max(0, dot(Nn, Ln)) ;
    vec4 Diffuse = matDiffuse*lightDiffuse*aux ;

    vec4 Specular = vec4(0) ;
    vec3 R = 2*aux*Nn - Ln ;

    if (dot(Nn, Ln) >= 0) Specular = matSpecular*lightSpecular*pow(max(0, dot(R, Vn)), matShininess) ;
    return Ambient + Diffuse + Specular ;
}

void main()
{
    fragColor = Phong() ;
}

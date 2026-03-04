#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec3 vNormal ;
in vec3 vPosition ;
in vec2 vtexCoord ;

uniform vec4 lightPosition ;
uniform vec4 lightSpecular ;
uniform vec4 matSpecular ;
uniform float matShininess ;

uniform float time ;

uniform sampler2D text ;

vec4 Phong(vec4 lightDiffuse, vec4 matDiffuse) {

    vec3 N = normalize(vNormal) ;
    vec3 L = normalize(lightPosition.xyz - vPosition) ;
    vec3 V = normalize(-vPosition) ;
    float aux = max(0, dot(N, L)) ;
    vec3 R = normalize(reflect(-L, N)) ;

    vec4 Diffuse = lightDiffuse*matDiffuse*aux ;
    vec4 Specular = vec4(0) ;
    
    if (dot(N, L) >= 0) Specular = lightSpecular*matSpecular*pow(max(0, dot(R, V)), matShininess) ;
    return Diffuse + Specular ;
}

void main()
{
    float ciclo = mod(time, 2.0) ;
    float intensity ;

    if (ciclo <= 1.0) intensity = mix(0, 0.8, ciclo) ;   
    else intensity = mix(0.8, 0, ciclo - 1) ; 

    vec4 lightDiffuse = vec4(intensity) ;

    int index = int(time/2)%12 ;
    int col = index/3 ;
    int row = 2 - index%3 ;
    
    float width = 1/4.0 ;
    float height = 1/3.0 ;
    
    vec2 coord ;
    coord.x = (float(col) + vtexCoord.x)*width ;
    coord.y = (float(row) + vtexCoord.y)*height ;

    vec4 matDiffuse = texture(text, coord) ;

    fragColor = Phong(lightDiffuse, matDiffuse) ;
}
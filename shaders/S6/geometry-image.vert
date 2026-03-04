#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat4 modelViewMatrix;
uniform mat3 normalMatrix;

uniform sampler2D positionMap ;  
uniform sampler2D normalMap1 ;    

uniform int mode ;

uniform vec4 matAmbient ;
uniform vec4 matDiffuse ;
uniform vec4 matSpecular ;
uniform float matShininess ;

uniform vec4 lightAmbient ;
uniform vec4 lightDiffuse ;
uniform vec4 lightSpecular ;
uniform vec4 lightPosition ;

vec4 Phong(vec3 P, vec3 N) {

    vec3 P_eye = (modelViewMatrix*vec4(P, 1)).xyz ;
    vec3 L = normalize(lightPosition.xyz - P_eye) ;
    vec3 V = normalize(-P_eye) ;
    vec3 R = normalize(reflect(-L, N)) ;
    float NdotL = max(0, dot(N, L)) ;
    
    vec4 Ambient = matAmbient*lightAmbient ;
    
    vec4 Diffuse = matDiffuse*lightDiffuse*NdotL ;

    if (mode == 2) Diffuse = matDiffuse*lightDiffuse*NdotL ;
    else Diffuse = vec4(P, 1)*lightDiffuse*NdotL ;

    float RdotV = max(dot(R, V), 0) ;
    vec4 Specular = matSpecular*lightSpecular*pow(RdotV, matShininess) ;

    return Ambient + Diffuse + Specular ;
}

void main()
{
    vec2 st = (vertex.xy + vec2(1))*0.5 ;  
    st = st*0.992 + 0.004 ;  
    
    vec3 P = texture(positionMap, st).rgb ;   
    vec3 N_obj = texture(normalMap1, st).rgb ; 
    
    N_obj = N_obj*2 - 1 ;
    
    vec3 N = normalize(normalMatrix*N_obj) ;
    
    if (mode == 0) {
        frontColor = vec4(P, 1) ;
    }
    else if (mode == 1) {
        frontColor = vec4(P, 1)*N.z ;
    }
    else if (mode == 2 || mode == 3) {
        frontColor = Phong(P, N) ;
    }

    gl_Position = modelViewProjectionMatrix*vec4(P, 1) ;
}
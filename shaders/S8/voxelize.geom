#version 330 core

layout(triangles) in;
layout(triangle_strip, max_vertices = 24) out;

out vec4 gfrontColor ;    
out vec3 gNormal ;        

uniform mat4 modelViewProjectionMatrix ;
uniform mat3 normalMatrix ;
uniform float step = 0.2 ;

void Face(vec3 a, vec3 b, vec3 c, vec3 d, vec3 normal) {

    gfrontColor = vec4(1)*normalize(normalMatrix*normal).z ;

    gl_Position = modelViewProjectionMatrix*vec4(a, 1.0) ; 
    EmitVertex() ;
    gl_Position = modelViewProjectionMatrix*vec4(b, 1.0) ; 
    EmitVertex() ;
    gl_Position = modelViewProjectionMatrix*vec4(c, 1.0) ; 
    EmitVertex() ;
    gl_Position = modelViewProjectionMatrix*vec4(d, 1.0) ; 
    EmitVertex() ;

    EndPrimitive() ;
}

void main(void)
{
    vec3 baricentre = (gl_in[0].gl_Position.xyz + gl_in[1].gl_Position.xyz + gl_in[2].gl_Position.xyz)/3.0 ;
    baricentre = floor(baricentre/step + vec3(0.5))*step ;
    float r = step*0.5 ;

    vec3 p000 = baricentre + vec3(-r, -r, -r) ;
    vec3 p001 = baricentre + vec3(-r, -r, r) ;
    vec3 p010 = baricentre + vec3(-r, r, -r) ;
    vec3 p011 = baricentre + vec3(-r, r, r) ;
    vec3 p100 = baricentre + vec3(r, -r, -r) ;
    vec3 p101 = baricentre + vec3(r, -r, r) ;
    vec3 p110 = baricentre + vec3(r, r, -r) ;
    vec3 p111 = baricentre + vec3(r, r, r) ;

    // R (+X)
    Face(p101, p100, p111, p110, vec3(1, 0, 0)) ;

    // L (-X)
    Face(p000, p001, p010, p011, vec3(-1, 0, 0)) ;

    // U (+Y)
    Face(p011, p111, p010, p110, vec3(0, 1, 0)) ;

    // D (-Y)
    Face(p000, p100, p001, p101, vec3(0, -1, 0)) ;

    // F (+Z)
    Face(p001, p101, p011, p111, vec3(0, 0, 1)) ;

    // B (-Z) 
    Face(p100, p000, p110, p010, vec3(0, 0, -1)) ;
}
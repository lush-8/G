#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec4 vfrontColor[] ;

out vec4 gfrontColor ;
out vec3 gNormal ;      
out vec2 gTexCoord ;   

uniform mat4 modelViewProjectionMatrix ;
uniform mat3 normalMatrix ;
uniform float step = 0.3 ; 

const vec3 RED = vec3(1, 0, 0) ;
const vec3 GREEN = vec3(0, 1, 0) ;
const vec3 BLUE = vec3(0, 0, 1) ;
const vec3 CYAN = vec3(0, 1, 1) ;
const vec3 YELLOW = vec3(1, 1, 0) ;

vec3 findClosestLegoColor(vec3 sourceColor) {

    vec3 colors[5] = vec3[](RED, GREEN, BLUE, CYAN, YELLOW) ;
    float minDist = 1000.0 ;
    vec3 bestColor = sourceColor ; 
    
    for (int i = 0 ; i < 5 ; ++i) {
        float d = distance(sourceColor, colors[i]) ;

        if (d < minDist) {
            minDist = d ;
            bestColor = colors[i] ;
        }
    }
    return bestColor ;
}

void emitV(vec3 v, vec3 n, vec2 uv, vec3 color) {

    gfrontColor = vec4(color, 1.0) ;
    gNormal = normalize(normalMatrix*n) ;
    gTexCoord = uv ;
    gl_Position = modelViewProjectionMatrix*vec4(v, 1.0) ;
    EmitVertex() ;
}

void main( void )
{
    vec3 BT = (gl_in[0].gl_Position.xyz + gl_in[1].gl_Position.xyz + gl_in[2].gl_Position.xyz)/3.0 ;
    vec3 center = round(BT/step)*step + vec3(step/2) ;
    vec3 avgColor = (vfrontColor[0].rgb + vfrontColor[1].rgb + vfrontColor[2].rgb)/3.0 ;
    vec3 legoColor = findClosestLegoColor(avgColor) ;

    float r = step/2.0 ;

    vec3 v0 = vec3(-r, -r,  r) ; 
    vec3 v1 = vec3( r, -r,  r) ;
    vec3 v2 = vec3(-r,  r,  r) ; 
    vec3 v3 = vec3( r,  r,  r) ;
    vec3 v4 = vec3(-r, -r, -r) ;
    vec3 v5 = vec3( r, -r, -r) ;
    vec3 v6 = vec3(-r,  r, -r) ; 
    vec3 v7 = vec3( r,  r, -r) ;

    vec2 noUV = vec2(-1.0, -1.0) ;
    vec2 uv00 = vec2(0.0, 0.0) ; 
    vec2 uv10 = vec2(1.0, 0.0) ;
    vec2 uv01 = vec2(0.0, 1.0) ; 
    vec2 uv11 = vec2(1.0, 1.0) ;

    // Up 
    vec3 nTop = vec3(0, 1, 0) ;
    emitV(center + v2, nTop, uv00, legoColor) ; 
    emitV(center + v3, nTop, uv10, legoColor) ; 
    emitV(center + v6, nTop, uv01, legoColor) ; 
    emitV(center + v7, nTop, uv11, legoColor) ; 
    EndPrimitive() ;

    // Down
    emitV(center + v4, vec3(0, -1, 0), noUV, legoColor) ;
    emitV(center + v5, vec3(0, -1, 0), noUV, legoColor) ;
    emitV(center + v0, vec3(0, -1, 0), noUV, legoColor) ;
    emitV(center + v1, vec3(0, -1, 0), noUV, legoColor) ;
    EndPrimitive() ;

    // Front
    emitV(center + v0, vec3(0, 0, 1), noUV, legoColor) ;
    emitV(center + v1, vec3(0, 0, 1), noUV, legoColor) ;
    emitV(center + v2, vec3(0, 0, 1), noUV, legoColor) ;
    emitV(center + v3, vec3(0, 0, 1), noUV, legoColor) ;
    EndPrimitive() ;

    // Back
    emitV(center + v5, vec3(0, 0, -1), noUV, legoColor) ;
    emitV(center + v4, vec3(0, 0, -1), noUV, legoColor) ;
    emitV(center + v7, vec3(0, 0, -1), noUV, legoColor) ;
    emitV(center + v6, vec3(0, 0, -1), noUV, legoColor) ;
    EndPrimitive() ;

    // Left
    emitV(center + v4, vec3(-1, 0, 0), noUV, legoColor) ;
    emitV(center + v0, vec3(-1, 0, 0), noUV, legoColor) ;
    emitV(center + v6, vec3(-1, 0, 0), noUV, legoColor) ;
    emitV(center + v2, vec3(-1, 0, 0), noUV, legoColor) ;
    EndPrimitive() ;

    // Right
    emitV(center + v1, vec3(1, 0, 0), noUV, legoColor) ;
    emitV(center + v5, vec3(1, 0, 0), noUV, legoColor) ;
    emitV(center + v3, vec3(1, 0, 0), noUV, legoColor) ;
    emitV(center + v7, vec3(1, 0, 0), noUV, legoColor) ;
    EndPrimitive() ;
}
#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec4 vfrontColor[];
out vec4 gfrontColor;
out vec2 gtexCoord ;

uniform mat4 modelViewProjectionMatrix ;
uniform int mode ;
uniform float cut = -0.25 ;

vec3 C ;

void emitVertex(vec3 v) {

	gl_Position = modelViewProjectionMatrix*vec4(C + v, 1) ;
	EmitVertex() ;
}

void Face(vec3 v0, vec3 v1, vec3 v2, vec3 v3) {

	gtexCoord = vec2(0, 0) ;
    emitVertex(v0) ;

    gtexCoord = vec2(1, 0) ;
    emitVertex(v1) ;

    gtexCoord = vec2(0, 1) ;
    emitVertex(v2) ;
    
    gtexCoord = vec2(1, 0) ;
    emitVertex(v1) ;

    gtexCoord = vec2(1, 1) ;
    emitVertex(v3) ;

    gtexCoord = vec2(0, 1) ;
    emitVertex(v2) ;

    EndPrimitive() ;
}

void Cub(vec3 center, vec3 color) {

	C = center ;
	gfrontColor = vec4(color, 1) ;
	float size = 0.16/2.0 ; 

	vec3 v0 = vec3(-size, -size, -size) ;
    vec3 v1 = vec3(-size, -size, size) ;
    vec3 v2 = vec3(-size, size, -size) ;
    vec3 v3 = vec3(-size, size, size) ;
    vec3 v4 = vec3(size, -size, -size) ;
    vec3 v5 = vec3(size, -size, size) ;
    vec3 v6 = vec3(size, size, -size) ;
    vec3 v7 = vec3(size, size, size) ;

    Face(v5, v4, v7, v6) ;

    Face(v0, v1, v2, v3) ;

    Face(v3, v7, v2, v6) ;

    Face(v0, v4, v1, v5) ;

    Face(v1, v5, v3, v7) ;

    Face(v4, v0, v6, v2) ;
}

void main( void )
{
	vec3 center = (gl_in[0].gl_Position + gl_in[1].gl_Position + gl_in[2].gl_Position).xyz/3.0 ;
	vec3 color = (center + 1)/2 ;

	if (mode <= 2) {
		Cub(center, color) ;
	}
	else {
		if (center.x < cut || center.y < cut || center.z < cut) {
			Cub(center, color) ;
		}
	}
}
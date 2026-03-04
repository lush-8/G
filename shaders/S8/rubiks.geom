#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec4 vfrontColor[];
out vec4 gfrontColor;

out vec2 gtexCoord ;

uniform mat4 modelViewProjectionMatrix ;

vec3 centres[8] = vec3[](vec3(-1, -1, -1), vec3(1, -1, -1), vec3(-1, 1, -1), vec3(1, 1, -1), vec3(-1, -1, 1), vec3(1, -1, 1), vec3(-1, 1, 1), vec3(1, 1, 1)) ;
uniform float time ;

mat3 rotateZ(float angle) {

	float s = sin(angle) ;
	float c = cos(angle) ;
	return mat3(c, s, 0, -s, c, 0, 0, 0, 1) ;
}

void Face(vec3 C, mat3 R, int v0, int v1, int v2, int v3) {

    gtexCoord = vec2(0.0, 0.0) ;
    gl_Position = modelViewProjectionMatrix*vec4(C + R*centres[v0], 1.0) ;
    EmitVertex() ;

    gtexCoord = vec2(1.0, 0.0) ;
    gl_Position = modelViewProjectionMatrix*vec4(C + R*centres[v1], 1.0) ;
    EmitVertex() ;

    gtexCoord = vec2(0.0, 1.0) ;
    gl_Position = modelViewProjectionMatrix*vec4(C + R*centres[v2], 1.0) ;
    EmitVertex() ;

    gtexCoord = vec2(1.0, 1.0) ;
    gl_Position = modelViewProjectionMatrix*vec4(C + R*centres[v3], 1.0) ;
    EmitVertex() ;

    EndPrimitive() ;
}

void main( void )
{
	if (gl_PrimitiveIDIn < 8) {
		vec3 C ;
		mat3 R ;

		if (gl_PrimitiveIDIn < 4) {
			R = rotateZ(time) ;
			C = R*centres[gl_PrimitiveIDIn] ;
		}
		else {
            R = mat3(1) ;
            C = centres[gl_PrimitiveIDIn] ;
        }

		gfrontColor = vec4(1, 1, 1, 1) ; 
        Face(C, R, 1, 3, 0, 2) ;
    
        gfrontColor = vec4(1, 1, 0, 1) ;
        Face(C, R, 4, 6, 5, 7) ;

        gfrontColor = vec4(0, 1, 0, 1) ;
        Face(C, R, 0, 2, 4, 6) ;
        
        gfrontColor = vec4(0, 0, 1, 1) ;
        Face(C, R, 5, 7, 1, 3) ;
        
        gfrontColor = vec4(1, 0.6, 0, 1) ;
        Face(C, R, 0, 4, 1, 5) ;
        
        gfrontColor = vec4(1, 0, 0, 1) ; 
        Face(C, R, 2, 3, 6, 7) ;
	}
}